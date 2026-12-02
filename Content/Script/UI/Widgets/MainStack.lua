--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CUW_MainStack_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

function M:Construct()
    self:HandleStackList("YCN.WidgetStack.HUD", self.Stack_HUD)
    self:HandleStackList("YCN.WidgetStack.Menu", self.Stack_Menu)
    self:HandleStackList("YCN.WidgetStack.Modal", self.Stack_Modal)
end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:HandleStackList(InTag, InStack)
    local Tag = UE.FGameplayTag()
    Tag.TagName = InTag

    self:AddStackList(Tag, InStack)
end
return M
