# WinUI Notes — C++/WinRT

A multi-note desktop app built with **C++/WinRT + WinUI 3**, following the Fluent Design guidance for Windows 11. Notes are stored as plain `.txt` files in the app's local data folder.

一个用 C++/WinRT 与 WinUI 3 编写的多笔记桌面应用，界面遵循 Windows 11 的 Fluent Design 规范。

---

## 功能

- **笔记列表**：以卡片网格展示全部笔记，按创建时间倒序，新笔记自动出现在最前
- **创建与编辑**：居中固定宽度的编辑器，回车换行，标题栏显示笔记日期
- **保存**：写入应用私有目录，成功后显示短暂的成功提示条
- **删除**：删除文件后自动返回列表
- **键盘操作**：`Ctrl+N` 新建笔记，`Ctrl+S` 保存
- **空状态**：没有任何笔记时给出明确引导，而非空白页面
- **返回导航**：标题栏返回按钮随导航栈自动启用/禁用

## 环境要求

| 项目 | 版本 |
| --- | --- |
| 操作系统 | Windows 10 2004 (19041) 及以上；推荐 Windows 11 |
| Visual Studio | 2022 (17.x) 或更高，需勾选「使用 C++ 的桌面开发」 |
| Windows App SDK | 2.6.5（NuGet 自动还原） |
| C++/WinRT | 3.0.260818.1（NuGet 自动还原） |
| Windows SDK | 10.0.26100.0 |

应用以 **非打包（unpackaged）+ 自包含（self-contained）** 方式运行，无需 MSIX 部署，直接双击 exe 即可。

## 构建与运行

### Visual Studio

1. 打开 `WinUINotesCpp.sln`
2. 选择配置 `Debug | x64`（或 `Release | x64`）
3. 按 `F5` 运行

### 命令行

首次构建需要还原 NuGet 包，`-restore` 会自动完成：

```bat
msbuild WinUINotesCpp.sln -restore -p:Configuration=Release -p:Platform=x64
```

产物位于 `x64\<Configuration>\WinUINotesCpp\WinUINotes.exe`。

> 若跳过 `-restore` 直接构建，MIDL 会报 `undefined symbol: Microsoft.UI.Xaml.Data.Bindable`——这是缺少 WinUI 元数据引用所致，执行一次还原即可。

## 项目结构

```
WinUINotesCpp.sln
WinUINotesCpp/
├── App.xaml(.h/.cpp)             应用入口与全局资源
├── MainWindow.xaml(.h/.cpp)      窗口外壳：Mica 背景、自定义标题栏、导航 Frame
├── AllNotesPage.xaml(.h/.cpp)    笔记列表页
├── NotePage.xaml(.h/.cpp)        笔记编辑页
├── Project.idl                   WinRT 类型声明（页面与数据模型）
├── pch.h / pch.cpp               预编译头与诊断日志
├── app.manifest                  应用清单
├── WinUINotes.rc                 资源脚本：把应用图标嵌入 exe
├── WinUINotesCpp.vcxproj
├── Assets/
│   ├── WinUINotes.ico            exe 与快捷方式图标（16–256 px 多尺寸）
│   ├── TitleBarIcon.png          标题栏图标（随 exe 复制到输出目录）
│   └── Square44x44Logo.png 等    MSIX 用图标资源
└── Models/
    ├── Note.h / Note.cpp         单条笔记：文件名、正文、日期、保存/删除
    ├── AllNotes.h / AllNotes.cpp 笔记集合：递归枚举目录、排序、可观察集合
    └── AppData.h                 本地数据目录解析
```

## 实现说明

几个值得一提的实现细节：

- **窗口外壳**：使用 `MicaBackdrop` 让窗口背景取自桌面壁纸；`ExtendsContentIntoTitleBar(true)` 配合 XAML `TitleBar` 控件替换系统标题栏，从而把返回按钮纳入 Fluent 规范位置。页面背景设为 `Transparent` 以免遮盖 Mica。
- **导航**：起始页在 `MainWindow` 构造函数中显式 `Navigate`，而非在 XAML 里设置 `Frame.SourcePageType`——后者会产生重复的导航记录，导致退回按钮在首页就被错误启用。
- **返回按钮状态**：订阅 `Frame.Navigated`（前进与后退都会触发）同步 `TitleBar.IsBackButtonEnabled`。
- **数据绑定**：`Models.Note` 标记 `[Microsoft.UI.Xaml.Data.Bindable]`，视图层统一使用 `{Binding}`。
- **加载性能**：文件枚举与读取放在后台线程（`resume_background()`），返回 UI 线程后用 `IVector::ReplaceAll` 一次性替换集合，只触发一次 Reset 通知，避免列表逐项刷新造成闪烁。
- **DPI 处理**：`AppWindow` 的尺寸单位是物理像素，XAML 的单位是有效像素。起始窗口固定为 1080×720 物理像素并居中于显示器工作区；最小尺寸则按 `GetDpiForWindow` 换算（560×420 有效像素），保证高缩放下仍放得下编辑器。
- **诊断日志**：Debug 构建自动写入 `%TEMP%\WinUINotes-startup.log`；Release 构建仅在设置环境变量 `WINUINOTES_LOG=1` 时写入。

## 数据存放位置

```
%LOCALAPPDATA%\WinUINotes\WinUINotes\
```

每篇笔记一个 `notes<时间戳>_<序号>.txt` 文件。目录由 `Microsoft.Windows.Storage.ApplicationData.GetForUnpackaged` 解析，仅在应用自身内可见。

## 来源与致谢

界面结构、数据流与功能范围参照 Microsoft Learn 教程
[生成 WinUI 3 笔记应用](https://learn.microsoft.com/windows/apps/tutorials/winui-notes/)（共 5 步）实现，
本项目是该教程的 **C++/WinRT 重写版本**，并补充了空状态、保存反馈、DPI 适配等工程化处理。

原教程的文本、图示与示例代码版权归 Microsoft 所有；本仓库仅包含独立实现的 C++ 代码。

## 已知限制

- 列表按 **创建时间** 排序，编辑已有笔记不会使其上浮（如需按最后修改时间排序，可改用 `DateModified` 并同步调整卡片文案）。
- 删除操作无二次确认，直接移除文件。

## 许可证

[MIT](LICENSE)
