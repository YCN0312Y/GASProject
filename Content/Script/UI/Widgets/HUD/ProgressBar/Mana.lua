--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

local GlobeProgressBar = require("UI.Widgets.HUD.ProgressBar.GlobeProgressBar")

---@type WBP_CUW_Mana_C
local M = UnLua.Class()

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

-- function M:Construct()
-- end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:Destruct()
    if self.WidgetController then
        self.WidgetController.OnManaChanged:Remove(self, self.OnManaChanged)
        self.WidgetController.OnMaxManaChanged:Remove(self, self.OnMaxManaChanged)
    end
end

function M:WidgetControllerSet()
    local Controller = self.WidgetController
    if not Controller then
        return
    end
    Controller.OnManaChanged:Add(self, self.OnManaChanged)
    Controller.OnMaxManaChanged:Add(self, self.OnMaxManaChanged)
end

function M:OnManaChanged(NewMana)
    self.Mana = NewMana
    self:UpdateProgressBar()
end

function M:OnMaxManaChanged(NewMaxMana)
    self.MaxMana = NewMaxMana
    self:UpdateProgressBar()
end

function M:UpdateProgressBar()
    local Mana = self.Mana or 0
    local MaxMana = self.MaxMana or 0

    local Percent = (MaxMana ~= 0) and (Mana / MaxMana) or 0

    GlobeProgressBar.SetProgressBarParcent(self, Percent)
end

return M
