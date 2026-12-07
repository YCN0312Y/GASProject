--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CAW_AttritubeMenu_C
local M = UnLua.Class()

function M:Construct()
    if self.CommonButton_Close then
        self.CommonButton_Close.OnButtonBaseClicked:Add(self, M.OnClicked_Close)
    end
end

function M:Destruct()
    if self.CommonButton_Close then
        self.CommonButton_Close.OnButtonBaseClicked:Remove(self, M.OnClicked_Close)
    end
end

--function M:PreConstruct(IsDesignTime)
--end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:OnClicked_Close()
    self:DeactivateWidget()
end

return M
