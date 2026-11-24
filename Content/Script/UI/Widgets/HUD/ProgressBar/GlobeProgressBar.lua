--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CUW_GlobeProgressBar_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

-- function M:Construct()
-- end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:SetProgressBarParcent(Parcent)
    local Progress = self.ProgressBar_Globe
    if Progress then
        Progress:SetPercent(Parcent)
    end
end

return M
