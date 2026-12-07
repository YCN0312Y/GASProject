--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type Button_Icon_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

function M:Construct()
    local Icon = self.CommonImage_Icon
    if not Icon or not self.IconDefaultColor then
        return
    end
    Icon:SetBrushTintColor(self.IconDefaultColor)
end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:BP_OnHovered()
    local Icon = self.CommonImage_Icon
    if not Icon or not self.IconSelectedColor or not self.IconDefaultColor then
        return
    end
    Icon:SetBrushTintColor(self.IconSelectedColor)

end

function M:BP_OnUnHovered()
    local Icon = self.CommonImage_Icon
    if not Icon or not self.IconDefaultColor then
        return
    end
    Icon:SetBrushTintColor(self.IconDefaultColor)
end

return M
