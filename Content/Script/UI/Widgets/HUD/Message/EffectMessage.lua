--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CAW_EffectMessage_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

-- function M:Construct()
-- end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:BP_OnActivated()
    if not self.ShowAnim then
        print("ShowAnim动画无效")
        return
    end
    self:PlayAnimationForward(self.ShowAnim, 1.0, false)
end

function M:OnAnimationFinished(Animation)
    if Animation == self.ShowAnim then
        print("ShowAnim 播放结束")
        self:DeactivateWidget()
    end
end

return M
