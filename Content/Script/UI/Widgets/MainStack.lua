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
    self:HandleStackList("HUD", self.Stack_HUD)
    self:HandleStackList("Menu", self.Stack_Menu)
    self:HandleStackList("Modal", self.Stack_Modal)
end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:HandleStackList(InTagString, InStack)
    local PC = self:GetOwningPC()
    if not PC or not PC.StackTagList then
        print("无法获取玩家的 StackTagList")
        return
    end
    if not InStack then
        print("InStack无效：" .. InTagString)
        return
    end

    local Tag = PC.StackTagList:Find(InTagString)
    if not Tag then
        print("StackTagList找不到：" .. InTagString)
        return
    end
    self:AddStackList(Tag, InStack)
end
return M
