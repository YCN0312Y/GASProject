--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CAW_EnemyAttribute_C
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
    local Enemy = self.WidgetData and self.WidgetData:Cast(UE.AYCNEnemy.StaticClass())
    if not Enemy then
        print("Enemy转换失败！")
        return
    end
    Enemy.OnHealthChanged:Remove(self, self.OnHealthChangedFunc)
    Enemy.OnMaxHealthChanged:Remove(self, self.OnMaxHealthChangedFunc)
end

function M:WidgetDataSet()
    local Enemy = self.WidgetData and self.WidgetData:Cast(UE.AYCNEnemy.StaticClass())
    if not Enemy then
        print("Enemy转换失败！")
        return
    end

    Enemy.OnHealthChanged:Add(self, self.OnHealthChangedFunc)
    Enemy.OnMaxHealthChanged:Add(self, self.OnMaxHealthChangedFunc)
end

function M:OnHealthChangedFunc(NewValue)
    self.Health = NewValue
    self:UpdateProgressBar()
end

function M:OnMaxHealthChangedFunc(NewValue)
    self.MaxHealth = NewValue
    self:UpdateProgressBar()
end

function M:UpdateProgressBar()
    local HealthPB = self.ProgressBar_Health
    if not HealthPB then
        print("HealthPB无效！")
        return
    end

    local Health = self.Health or 0
    local MaxHealth = self.MaxHealth or 0

    local Percent = (MaxHealth ~= 0) and (Health / MaxHealth) or 0

    HealthPB:SetPercent(Percent)
end

return M
