--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CAW_DamageText_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

function M:Construct()
    if not self.DamageAnim then
        print("DamageAnim无效！")
        return
    end

    self:PlayAnimationForward(self.DamageAnim, 1, false)
end

--function M:Tick(MyGeometry, InDeltaTime)
--end

return M
