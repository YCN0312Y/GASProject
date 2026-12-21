# GAS功能实现讲解

## 1、属性值更新对应的控件值如何更新

### 控件->属性菜单->列表数据->条目控件

​		首先在推送控件的时候已经设置了该控件的WidgetData(控件数据)，在WidgetData中属性更新值的时候，就会执行OnAttributeInfo代理，而这个代理在YCNWidget_Attributes中绑定了回调函数，这个回调函数会调用UYCNListData_Base中的更新属性信息函数，这里会执行OnListDataUpdated代理，这个代理在YCNWidget_EntryBase中绑定了回调函数，这个回调函数会更新控件上的数据。

