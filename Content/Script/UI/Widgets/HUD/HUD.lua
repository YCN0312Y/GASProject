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

function M:Construct()
    if self.CommonButton_AttributesMenu then
        self.CommonButton_AttributesMenu.OnButtonBaseClicked:Add(self, M.OnClicked_AttributesMenu)
    end
end

--function M:Tick(MyGeometry, InDeltaTime)
--end

function M:Destruct()
    if self.WidgetData and self.WidgetData.OnMessageWidgetRowDelegate then
        self.WidgetData.OnMessageWidgetRowDelegate:Remove(self, self.OnMessageWidgetRow)
    end
    if self.CommonButton_AttributesMenu then
        self.CommonButton_AttributesMenu.OnButtonBaseClicked:Remove(self, M.OnClicked_AttributesMenu)
    end

end

function M:WidgetDataSet()
    if self.Health then
        self.Health:SetWidgetData(self.WidgetData)
    end
    if self.Mana then
        self.Mana:SetWidgetData(self.WidgetData)
    end

    if self.WidgetData and self.WidgetData.OnMessageWidgetRowDelegate then
        self.WidgetData.OnMessageWidgetRowDelegate:Add(self, self.OnMessageWidgetRow)
    end
end

function M:OnMessageWidgetRow(InRow)
    local WidgetManager = UE.USubsystemBlueprintLibrary.GetGameInstanceSubsystem(self, UE.UYCNWidgetManagerSubsystem.StaticClass())
    if not WidgetManager then
        print("HUD：无法获取消息控件管理子系统")
        return
    end
    if not self.WidgetData then
        print("控制数据无效")
        return
    end

    local StackTag = UE.FGameplayTag()
    StackTag.TagName = "YCN.WidgetStack.Modal"

    WidgetManager:PushMessageWidget(StackTag, InRow.MessageWidget, InRow.Image, InRow.Message, self.WidgetData)
end

function M:OnClicked_AttributesMenu()
    local WidgetManager = UE.USubsystemBlueprintLibrary.GetGameInstanceSubsystem(self, UE.UYCNWidgetManagerSubsystem.StaticClass())
    if not WidgetManager then
        print("HUD：无法获取控件管理子系统")
        return
    end
    if not self.WidgetData then
        print("控制数据无效")
        return
    end

    local StackTag = UE.FGameplayTag()
    StackTag.TagName = "YCN.WidgetStack.Menu"

    local WidgetTag = UE.FGameplayTag()
    WidgetTag.TagName = "YCN.Widget.AttributesMenu"

    local PushWidget = UE.UYCNFunctionLibrary.GetWidgetByTag(WidgetTag)
    WidgetManager:PushSoftWidget(StackTag, PushWidget, self.WidgetData)
end
return M
