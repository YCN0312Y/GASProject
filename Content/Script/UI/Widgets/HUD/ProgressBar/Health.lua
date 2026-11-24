--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

local GlobeProgressBar = require("UI.Widgets.HUD.ProgressBar.GlobeProgressBar")

---@type WBP_CUW_Health_C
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
        self.WidgetController.OnHealthChanged:Remove(self, self.OnHealthChanged)
        self.WidgetController.OnMaxHealthChanged:Remove(self, self.OnMaxHealthChanged)
    end
end

function M:WidgetControllerSet()
    local Controller = self.WidgetController
    if not Controller then
        return
    end
    Controller.OnHealthChanged:Add(self, self.OnHealthChanged)
    Controller.OnMaxHealthChanged:Add(self, self.OnMaxHealthChanged)
end

function M:OnHealthChanged(NewHealth)
    self.Health = NewHealth
    self:UpdateProgressBar()
end

function M:OnMaxHealthChanged(NewMaxHealth)
    self.MaxHealth = NewMaxHealth
    self:UpdateProgressBar()
end

function M:UpdateProgressBar()
    local Health = self.Health or 0
    local MaxHealth = self.MaxHealth or 0

    local Percent = (MaxHealth ~= 0) and (Health / MaxHealth) or 0

    GlobeProgressBar.SetProgressBarParcent(self, Percent)
end
return M
