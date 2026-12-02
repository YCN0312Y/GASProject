--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WBP_CAW_HUD_C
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
    if self.WidgetController and self.WidgetController.OnMessageWidgetRowDelegate then
        self.WidgetController.OnMessageWidgetRowDelegate:Remove(self, self.OnMessageWidgetRow)
    end
end

function M:WidgetControllerSet()
    -- 给子控件 Health 和 Mana 设置 WidgetController

    if self.Health then
        self.Health:SetWidgetController(self.WidgetController)
    end
    if self.Mana then
        self.Mana:SetWidgetController(self.WidgetController)
    end

    if self.WidgetController and self.WidgetController.OnMessageWidgetRowDelegate then
        self.WidgetController.OnMessageWidgetRowDelegate:Add(self, self.OnMessageWidgetRow)
    end
end

function M:OnMessageWidgetRow(InRow)
    local WidgetManager = UE.USubsystemBlueprintLibrary.GetGameInstanceSubsystem(
        self, UE.UYCNWidgetManagerSubsystem.StaticClass()
    )
    if not WidgetManager then
        print("HUD：无法获取消息控件管理子系统")
        return
    end

    local StackTag = UE.FGameplayTag()
    StackTag.TagName = "YCN.WidgetStack.Modal"

    WidgetManager:PushMessageWidget(StackTag, InRow.MessageWidget, InRow.Image, InRow.Message, self.WidgetController)
end

return M
