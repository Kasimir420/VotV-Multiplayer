# Architecture — design goals

Provisional until P0 verifies upstream and target-game behavior. Avoid claims about actual classes, functions, protocols or loader compatibility before inspection.

## Boundaries
- Multivoid upstream is the starting point; pin a reviewed revision, keep compatible components, adapt version-specific integrations. Prefer small, evidence-based changes.
- The host owns authoritative shared world state, game progression, transactions and permissions. Clients submit intentions and render authoritative updates; prediction/interpolation may improve presentation without changing game rules.
- Separate transport/session lifecycle, player identity and state, world/object lifecycle, equipment and economy, event/time coordination, persistence, presentation/admin, optional compatibility and communication.
- Keep game-version adapters isolated when practical. Fail clearly on unsupported builds. Do not package original game assets.
- Validate identity, authorization, action applicability and bounds on the host. Use stable IDs and ordered/idempotent operations where appropriate. Prevent duplicate application and reject stale session state.
- Late join needs a consistent initial snapshot plus subsequent updates; disconnect cleans transient ownership without destroying persistent player records.
- Use original game behavior as truth. Record observed semantics, not inferred names. Competitive changes or balance changes require owner approval.

## Save design
World identities namespace persistent player IDs. Store personal state at host; do not trust a display name as identity. Use consistent checkpoints and recovery metadata; avoid modifying original save format unless evidence establishes necessity. Preserve backups and verify recovery on disposable copies.

## Performance
Measure before and after. Limit unnecessary work and bandwidth, keep frequent updates scoped to relevant changes, avoid unbounded queues and permanent expensive polling. Document trade-offs and measured results.

## Dedicated server
Do not promise a standalone/headless build until feasibility is verified. Isolate UI from authoritative session services where possible; avoid overengineering a replacement for working hosting.

## Public project hygiene
No secrets, raw private logs or copyrighted game assets. Record dependency versions, licenses and provenance. Any architectural deviation from approved requirements triggers AGENTS.md.
