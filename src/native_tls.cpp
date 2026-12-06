#include "native_tls.h"

#include <algorithm>
#include <array>
#include <memory>

namespace voidrelay::session {
namespace {

constexpr ULONGLONG handshakeBudgetMs = 8000;
constexpr std::size_t maximumBuffered = 64 * 1024;
constexpr std::size_t receiveChunk = 4096;

struct CertificateDeleter {
    void operator()(PCCERT_CONTEXT cert) const noexcept { CertFreeCertificateContext(cert); }
};

bool TrustedLeaf(PCCERT_CONTEXT leaf, PCCERT_CONTEXT root, const SessionId& expected,
    bool host, const wchar_t* name) noexcept {
    SessionId hash{};
    DWORD length = static_cast<DWORD>(hash.size());
    if (!CertGetCertificateContextProperty(leaf, CERT_SHA256_HASH_PROP_ID, hash.data(), &length)
        || length != hash.size() || hash != expected) return false;

    const HCERTSTORE anchors = CertOpenStore(CERT_STORE_PROV_MEMORY, 0, 0, 0, nullptr);
    if (!anchors) return false;
    CERT_CHAIN_ENGINE_CONFIG engineConfig{};
    engineConfig.cbSize = sizeof(engineConfig);
    engineConfig.hExclusiveRoot = anchors;
    HCERTCHAINENGINE engine = nullptr;
    bool valid = false;
    if (CertAddCertificateContextToStore(anchors, root, CERT_STORE_ADD_NEW, nullptr)
        && CertCreateCertificateChainEngine(&engineConfig, &engine)) {
        CERT_CHAIN_PARA parameters{};
        parameters.cbSize = sizeof(parameters);
        LPSTR usage = const_cast<LPSTR>(host ? szOID_PKIX_KP_CLIENT_AUTH : szOID_PKIX_KP_SERVER_AUTH);
        parameters.RequestedUsage.dwType = USAGE_MATCH_TYPE_AND;
        parameters.RequestedUsage.Usage.cUsageIdentifier = 1;
        parameters.RequestedUsage.Usage.rgpszUsageIdentifier = &usage;
        PCCERT_CHAIN_CONTEXT chain = nullptr;
        constexpr DWORD flags = CERT_CHAIN_CACHE_ONLY_URL_RETRIEVAL | CERT_CHAIN_DISABLE_AIA;
        if (CertGetCertificateChain(engine, leaf, nullptr, leaf->hCertStore, &parameters, flags, nullptr, &chain)) {
            SSL_EXTRA_CERT_CHAIN_POLICY_PARA ssl{};
            ssl.cbSize = sizeof(ssl);
            ssl.dwAuthType = host ? AUTHTYPE_CLIENT : AUTHTYPE_SERVER;
            ssl.pwszServerName = const_cast<LPWSTR>(name);
            CERT_CHAIN_POLICY_PARA policy{};
            policy.cbSize = sizeof(policy);
            policy.pvExtraPolicyPara = &ssl;
            CERT_CHAIN_POLICY_STATUS result{};
            result.cbSize = sizeof(result);
            valid = chain->TrustStatus.dwErrorStatus == CERT_TRUST_NO_ERROR
                && CertVerifyCertificateChainPolicy(CERT_CHAIN_POLICY_SSL, chain, &policy, &result)
                && result.dwError == 0;
            CertFreeCertificateChain(chain);
        }
        CertFreeCertificateChainEngine(engine);
    }
    CertCloseStore(anchors, 0);
    return valid;
}

void KeepExtra(std::vector<std::uint8_t>& bytes, const SecBuffer& extra) {
    if (extra.BufferType != SECBUFFER_EXTRA || extra.cbBuffer == 0) {
        bytes.clear();
    } else {
        bytes.erase(bytes.begin(), bytes.end() - extra.cbBuffer);
    }
}

}  // namespace

NativeTls::NativeTls(SOCKET socket) noexcept : socket_(socket) {
    SecInvalidateHandle(&credentials_);
    SecInvalidateHandle(&context_);
}

NativeTls::~NativeTls() {
    if (SecIsValidHandle(&context_)) DeleteSecurityContext(&context_);
    if (SecIsValidHandle(&credentials_)) FreeCredentialsHandle(&credentials_);
    if (!plaintext_.empty()) SecureZeroMemory(plaintext_.data(), plaintext_.size());
}

bool NativeTls::SetDeadline(int option) const noexcept {
    const auto now = GetTickCount64();
    if (now >= deadline_) return false;
    const auto remaining = static_cast<DWORD>(deadline_ - now);
    return setsockopt(socket_, SOL_SOCKET, option, reinterpret_cast<const char*>(&remaining),
        sizeof(remaining)) == 0;
}

bool NativeTls::Receive() {
    if (incoming_.size() > maximumBuffered - receiveChunk || !SetDeadline(SO_RCVTIMEO)) return false;
    std::array<std::uint8_t, receiveChunk> buffer{};
    const int count = recv(socket_, reinterpret_cast<char*>(buffer.data()), static_cast<int>(buffer.size()), 0);
    if (count <= 0) return false;
    incoming_.insert(incoming_.end(), buffer.begin(), buffer.begin() + count);
    return true;
}

bool NativeTls::Send(std::span<const std::uint8_t> bytes) {
    while (!bytes.empty()) {
        if (!SetDeadline(SO_SNDTIMEO)) return false;
        const int count = send(socket_, reinterpret_cast<const char*>(bytes.data()),
            static_cast<int>(bytes.size()), 0);
        if (count <= 0) return false;
        bytes = bytes.subspan(static_cast<std::size_t>(count));
    }
    return true;
}

bool NativeTls::Authenticate(bool host, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const SessionId& expected, const wchar_t* expectedName) {
    if (!local || !root || expected == SessionId{} || (!host && (!expectedName || !*expectedName))) return false;
    deadline_ = GetTickCount64() + handshakeBudgetMs;
    SCHANNEL_CRED config{};
    config.dwVersion = SCHANNEL_CRED_VERSION;
    config.cCreds = 1;
    config.paCred = &local;
    config.grbitEnabledProtocols = host ? SP_PROT_TLS1_2_SERVER : SP_PROT_TLS1_2_CLIENT;
    config.dwFlags = SCH_USE_STRONG_CRYPTO | SCH_CRED_CACHE_ONLY_URL_RETRIEVAL_ON_CREATE
        | (host ? SCH_CRED_NO_SYSTEM_MAPPER | SCH_CRED_DISABLE_RECONNECTS
                : SCH_CRED_MANUAL_CRED_VALIDATION | SCH_CRED_NO_DEFAULT_CREDS);
    if (AcquireCredentialsHandleW(nullptr, const_cast<LPWSTR>(UNISP_NAME_W),
        host ? SECPKG_CRED_INBOUND : SECPKG_CRED_OUTBOUND, nullptr, &config, nullptr, nullptr,
        &credentials_, nullptr) != SEC_E_OK) return false;

    if (host && !Receive()) return false;
    for (unsigned step = 0; step < 48 && GetTickCount64() < deadline_; ++step) {
        SecBuffer input[]{{static_cast<unsigned long>(incoming_.size()), SECBUFFER_TOKEN, incoming_.data()},
                          {0, SECBUFFER_EMPTY, nullptr}};
        SecBufferDesc in{SECBUFFER_VERSION, 2, input};
        SecBuffer output{0, SECBUFFER_TOKEN, nullptr};
        SecBufferDesc out{SECBUFFER_VERSION, 1, &output};
        ULONG attributes = 0;
        auto* current = SecIsValidHandle(&context_) ? &context_ : nullptr;
        const auto status = host
            ? AcceptSecurityContext(&credentials_, current, &in,
                ASC_REQ_STREAM | ASC_REQ_CONFIDENTIALITY | ASC_REQ_ALLOCATE_MEMORY | ASC_REQ_MUTUAL_AUTH,
                SECURITY_NATIVE_DREP, &context_, &out, &attributes, nullptr)
            : InitializeSecurityContextW(&credentials_, current, const_cast<LPWSTR>(expectedName),
                ISC_REQ_STREAM | ISC_REQ_CONFIDENTIALITY | ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_MANUAL_CRED_VALIDATION
                    | ISC_REQ_USE_SUPPLIED_CREDS,
                0, SECURITY_NATIVE_DREP, current ? &in : nullptr, 0, &context_, &out, &attributes, nullptr);
        if (output.pvBuffer) {
            const bool sent = Send({static_cast<const std::uint8_t*>(output.pvBuffer), output.cbBuffer});
            FreeContextBuffer(output.pvBuffer);
            if (!sent) return false;
        }
        if (status == SEC_E_INCOMPLETE_MESSAGE) {
            if (!Receive()) return false;
            continue;
        }
        if (status != SEC_E_OK && status != SEC_I_CONTINUE_NEEDED) return false;
        KeepExtra(incoming_, input[1]);
        if (status == SEC_I_CONTINUE_NEEDED) {
            if (incoming_.empty() && !Receive()) return false;
            continue;
        }

        const ULONG confidential = host ? ASC_RET_CONFIDENTIALITY : ISC_RET_CONFIDENTIALITY;
        SecPkgContext_CipherInfo cipher{};
        cipher.dwVersion = SECPKGCONTEXT_CIPHERINFO_V1;
        if ((attributes & confidential) == 0
            || QueryContextAttributesW(&context_, SECPKG_ATTR_CIPHER_INFO, &cipher) != SEC_E_OK
            || !std::wstring_view(cipher.szCipherSuite).starts_with(L"TLS_ECDHE_")
            || std::wstring_view(cipher.szCipherSuite).find(L"_GCM_") == std::wstring_view::npos
            || QueryContextAttributesW(&context_, SECPKG_ATTR_STREAM_SIZES, &sizes_) != SEC_E_OK) return false;
        PCCERT_CONTEXT remote = nullptr;
        if (QueryContextAttributesW(&context_, SECPKG_ATTR_REMOTE_CERT_CONTEXT, &remote) != SEC_E_OK
            || !remote) return false;
        const std::unique_ptr<const CERT_CONTEXT, CertificateDeleter> certificate(remote);
        if (!TrustedLeaf(certificate.get(), root, expected, host, expectedName)) return false;
        peer_ = expected;
        return true;
    }
    return false;
}

bool NativeTls::Write(std::span<const std::uint8_t> bytes) {
    if (peer_ == SessionId{} || bytes.empty() || bytes.size() > sizes_.cbMaximumMessage) return false;
    std::vector<std::uint8_t> record(sizes_.cbHeader + bytes.size() + sizes_.cbTrailer);
    std::ranges::copy(bytes, record.begin() + sizes_.cbHeader);
    SecBuffer buffers[]{{sizes_.cbHeader, SECBUFFER_STREAM_HEADER, record.data()},
                        {static_cast<ULONG>(bytes.size()), SECBUFFER_DATA, record.data() + sizes_.cbHeader},
                        {sizes_.cbTrailer, SECBUFFER_STREAM_TRAILER, record.data() + sizes_.cbHeader + bytes.size()},
                        {0, SECBUFFER_EMPTY, nullptr}};
    SecBufferDesc descriptor{SECBUFFER_VERSION, 4, buffers};
    if (EncryptMessage(&context_, 0, &descriptor, 0) != SEC_E_OK) {
        SecureZeroMemory(record.data(), record.size());
        return false;
    }
    for (unsigned i = 0; i < 3; ++i) {
        if (!Send({static_cast<const std::uint8_t*>(buffers[i].pvBuffer), buffers[i].cbBuffer})) return false;
    }
    return true;
}

bool NativeTls::Read(std::span<std::uint8_t> bytes) {
    if (peer_ == SessionId{} || bytes.size() > maximumBuffered) return false;
    while (plaintext_.size() < bytes.size()) {
        if (incoming_.empty() && !Receive()) return false;
        SecBuffer buffers[]{{static_cast<ULONG>(incoming_.size()), SECBUFFER_DATA, incoming_.data()},
                            {0, SECBUFFER_EMPTY, nullptr}, {0, SECBUFFER_EMPTY, nullptr}, {0, SECBUFFER_EMPTY, nullptr}};
        SecBufferDesc descriptor{SECBUFFER_VERSION, 4, buffers};
        const auto result = DecryptMessage(&context_, &descriptor, 0, nullptr);
        if (result == SEC_E_INCOMPLETE_MESSAGE) {
            if (!Receive()) return false;
            continue;
        }
        if (result != SEC_E_OK) return false;
        SecBuffer extra{};
        for (const auto& buffer : buffers) {
            if (buffer.BufferType == SECBUFFER_EXTRA) extra = buffer;
            if (buffer.BufferType == SECBUFFER_DATA && buffer.cbBuffer != 0) {
                if (buffer.cbBuffer > maximumBuffered - plaintext_.size()) return false;
                const auto* data = static_cast<const std::uint8_t*>(buffer.pvBuffer);
                plaintext_.insert(plaintext_.end(), data, data + buffer.cbBuffer);
            }
        }
        KeepExtra(incoming_, extra);
    }
    std::copy_n(plaintext_.begin(), bytes.size(), bytes.begin());
    plaintext_.erase(plaintext_.begin(), plaintext_.begin() + static_cast<std::ptrdiff_t>(bytes.size()));
    return true;
}

}  // namespace voidrelay::session
