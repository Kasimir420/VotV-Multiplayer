local script = assert(arg[1], "pass the generated main.lua")
local version = assert(arg[2], "pass the version from generated/version.txt")
local stages = { dev = "Development Build", alpha = "Alpha Build", beta = "Beta Build", rc = "Release Candidate" }
local status = stages[version:match("^[^-]+%-(%a+)%.")] or "Stable"
local nativeAccepted = false
local callbacks = 0
local pending
local messages = {}

print = function(message) messages[#messages + 1] = message end
package.loadlib = function(path, entry)
    assert(path:match("VoidRelay/dlls/main%.dll$"))
    assert(entry:match("^voidrelay_menu_[0-9a-f]+$"))
    return function(value) if nativeAccepted then return value end end
end
ExecuteInGameThread = function(callback) callback() end
ExecuteInGameThreadWithDelay = function(_, callback) pending = callback end
local newMenu
NotifyOnNewObject = function(class, callback)
    assert(class == "/Game/umg/interfaces/ui_menu.ui_menu_C")
    callbacks = callbacks + 1
    newMenu = callback
end

local function valid() return true end
local function unrealName(name)
    return { ToString = function() return name end }
end
FName = unrealName
FText = function(text) return text end
StaticFindObject = function(path)
    if path == "/Script/UMG.TextBlock" then return path end
    assert(path == "/Script/Engine.Default__GameplayStatics")
    return { GetCurrentLevelName = function(_, menu, strip)
        assert(strip)
        return unrealName(menu.level)
    end }
end

local function createMenu(level)
    local children = {}
    local canvas = {
        children = children,
        IsValid = valid,
        GetFName = function() return unrealName("screen") end,
        GetChildrenCount = function() return #children end,
        GetChildAt = function(_, index) return children[index + 1] end,
        AddChildToCanvas = function(_, child)
            children[#children + 1] = child
            return {
                IsValid = valid,
                SetPosition = function(_, pos) assert(pos.X == 20 and pos.Y == 20) end,
                SetAutoSize = function(_, auto) assert(auto) end,
                SetZOrder = function(_, order) assert(order == 0, "keep the intro overlay above the label") end,
            }
        end,
    }
    local switcher = {
        IsValid = valid,
        GetWidgetAtIndex = function(_, index)
            assert(index == 1, "attach to the title panel, never the intro panel")
            return canvas
        end,
    }
    return { screenSwi = switcher, children = children, IsValid = valid, level = level,
        GetFName = function() return unrealName("ui_menu_C_0") end }
end
StaticConstructObject = function(class, _, name)
    assert(class == "/Script/UMG.TextBlock")
    return {
        IsValid = valid,
        GetFName = function() return name end,
        SetText = function(self, text) self.text = text end,
        SetVisibility = function(_, visibility) assert(visibility == 3) end,
        SetShadowOffset = function() end,
    }
end

local title, pause = createMenu("menu"), createMenu("world")
FindAllOf = function(class)
    assert(class == "ui_menu_C")
    return { title, pause }
end

dofile(script)
assert(callbacks == 0 and #title.children == 0)
assert(messages[#messages]:find("has not accepted", 1, true))
nativeAccepted = true
dofile(script)
assert(callbacks == 1)
assert(title.children[1].text == "VoidRelay v" .. version .. " | " .. status)
newMenu(title)
newMenu(pause)
assert(#title.children == 1 and #pause.children == 0)

local recreatedTitle = createMenu("menu")
local switcher = recreatedTitle.screenSwi
recreatedTitle.screenSwi = nil
newMenu(recreatedTitle)
assert(pending)
recreatedTitle.screenSwi = switcher
pending()
assert(#recreatedTitle.children == 1)
assert(messages[#messages]:find("attached VoidRelay", 1, true))
