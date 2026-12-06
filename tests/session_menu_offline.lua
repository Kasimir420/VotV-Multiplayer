local script = assert(arg[1])
local callbacks = {}
local written, renamed
local loaded, ready, inViewport = true, true, true
local activePanel, introOpacity, level = 1, 0, "menu"
local nonce = string.rep("a", 32)
local function valid() return true end
local menu = {
    IsValid = valid,
    IsInViewport = function() return inViewport end,
    screenSwi = { IsValid = valid, GetActiveWidgetIndex = function() return activePanel end },
    canvas_begin = { IsValid = valid, GetRenderOpacity = function() return introOpacity end },
}
local gameplay = { IsValid = valid, GetCurrentLevelName = function() return level end }
StaticFindObject = function(path)
    assert(path == "/Script/Engine.Default__GameplayStatics")
    return gameplay
end
FindAllOf = function(name)
    assert(name == "ui_menu_C")
    return { menu }
end
package.loadlib = function(_, entry)
    assert(entry:match("^voidrelay_menu_[a-f0-9]+$"))
    return function(value) return loaded and value end
end
Key = { F9 = 9, F10 = 10, F11 = 11, F12 = 12 }
ModifierKey = { CONTROL = 1, SHIFT = 2 }
RegisterKeyBind = function(key, modifiers, action)
    assert(modifiers[1] == 1 and modifiers[2] == 2)
    callbacks[key] = action
end
ExecuteInGameThread = function(action) action() end
print = function() end
io.open = function(path, mode)
    if mode == "rb" then
        assert(path:match("/runtime/ready$"))
        if not ready then return nil end
        return { read = function() return nonce end, close = valid }
    end
    assert(path:match("/runtime/draft%-" .. nonce .. "$"))
    return { write = function(_, value) written = value return true end, close = valid }
end
os.rename = function(_, destination)
    assert(destination:match("/runtime/request$"))
    renamed = true
    return true
end
loaded = false
dofile(script)
assert(next(callbacks) == nil)
loaded = true
dofile(script)
for key, command in pairs({ [9] = "host", [10] = "direct", [11] = "lobby", [12] = "stop" }) do
    written, renamed = nil, false
    callbacks[key]()
    assert(renamed and written == nonce .. "\n" .. command)
end
local function ignored()
    written, renamed = nil, false
    callbacks[9]()
    assert(not written and not renamed)
end
level = "world"
ignored()
level = "menu"
activePanel = 0
ignored()
activePanel = 1
introOpacity = 0.1
ignored()
introOpacity = 0
inViewport = false
ignored()
inViewport = true
ready = false
ignored()
ready = true
loaded = false
ignored()
