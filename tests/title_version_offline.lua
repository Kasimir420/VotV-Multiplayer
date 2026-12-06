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
    local font, color = {}, {}
    local row = {
        children = children,
        IsValid = valid,
        GetFName = function() return unrealName("HorizontalBox_122") end,
        GetChildrenCount = function() return #children end,
        GetChildAt = function(_, index) return children[index + 1] end,
        AddChildToHorizontalBox = function(_, child)
            assert(child.font == font and child.color == color, "reuse the vanilla style")
            children[#children + 1] = child
            return { IsValid = valid }
        end,
    }
    local vanilla = {
        IsValid = valid, GetFName = function() return unrealName("txt_version") end,
        GetText = function() return unrealName("Alpha 0.10.0") end,
        GetParent = function() return row end,
        Font = font, ColorAndOpacity = color,
    }
    children[1] = vanilla
    local menu = { children = children, IsValid = valid, level = level, txt_version = vanilla,
        opacity = 0, activePanel = 1, GetFName = function() return unrealName("ui_menu_C_0") end }
    menu.canvas_begin = { IsValid = valid, GetRenderOpacity = function() return menu.opacity end }
    menu.screenSwi = { IsValid = valid, GetActiveWidgetIndex = function() return menu.activePanel end }
    return menu
end
StaticConstructObject = function(class, _, name)
    assert(class == "/Script/UMG.TextBlock")
    return {
        IsValid = valid,
        GetFName = function() return name end,
        SetText = function(self, text) self.text = text end,
        SetVisibility = function(_, visibility) assert(visibility == 3) end,
        SetFont = function(self, font) self.font = font end,
        SetColorAndOpacity = function(self, color) self.color = color end,
    }
end

local title, pause = createMenu("menu"), createMenu("world")
FindAllOf = function(class)
    assert(class == "ui_menu_C")
    return { title, pause }
end

dofile(script)
assert(callbacks == 0 and #title.children == 1)
assert(messages[#messages]:find("has not accepted", 1, true))
nativeAccepted = true
dofile(script)
assert(callbacks == 1)
assert(title.children[1]:GetText():ToString() == "Alpha 0.10.0")
assert(title.children[2].text == " | VoidRelay v" .. version .. " | " .. status)
newMenu(title)
newMenu(pause)
assert(#title.children == 2 and #pause.children == 1)

local recreatedTitle = createMenu("menu")
recreatedTitle.activePanel = 0
recreatedTitle.opacity = 0.5
newMenu(recreatedTitle)
assert(pending and #recreatedTitle.children == 1)
recreatedTitle.activePanel = 1
pending()
assert(#recreatedTitle.children == 1)
recreatedTitle.opacity = 0
pending()
assert(#recreatedTitle.children == 2)
assert(messages[#messages]:find("attached VoidRelay", 1, true))
