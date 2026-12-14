---
name: glownote-project
description: GlowNote 项目（KDE 无限白板，/home/lds7871/CodeSave/drawy-master）架构知识库：项目简介、目录结构与快速定位表。在本项目中开发、修改代码或排查问题前应先加载；项目结构改动后必须同步更新本 skill，有必要时更新 README。
---

# GlowNote 项目知识库

## 项目简介

- **GlowNote** 是 KDE 官方轻量级无限白板/头脑风暴工具（GPL-3.0-or-later），版本 1.0.43。
- **技术栈**：C++23 + Qt6 Widgets（≥6.10）+ KF6（≥6.19：KConfig/KXmlGui/KI18n/IconThemes 等）+ CMake（≥3.27）+ ECM；压缩库 libzstd。本地二次开发已移除：UserFeedback 遥测、Sonnet 拼写检查、KCrash 崩溃报告（完全本地化）。
- **数据同步服务**（本地新增）：`synchronization_service/`，**.NET 10**（ASP.NET Core 最小 Web API）独立项目，与 C++ 主程序解耦；同步数据默认保存在该项目文件夹内的 `synced_data/`。
- **本地副本**：`/home/lds7871/CodeSave/drawy-master`（上游源码压缩包副本，无 `.git`；已清理云端 CI 配置与上游 pre-commit 配置；文档已中文化，法律文本 LICENSES/ 保留英文）。
- **核心功能**：压感手绘（Bezier 平滑）、无限画布、图片/文本/基础形状（矩形/椭圆/直线/箭头/菱形）、PNG/SVG 导出、多页面、撤销/重做、自动保存、插件系统、拖放与剪贴板。
- **三层库结构**：`libglownotegui`（src/gui，纯数据模型）→ `libglownotewidgets`（src/widgets，运行时+UI）→ `glownote` 可执行（src/apps）。依赖单向，模型层可独立测试。
- **文件格式**：`.glownote` = JSON + ZSTD 压缩。
- **关键机制**：QuadTree 空间索引（命中检测+按需重绘）、命令模式（撤销/重做）、ItemCache/CacheGrid 渲染缓存、Canvas 内容层+覆盖层双缓冲、每 Page 独立撤销栈。
- **构建**：`cmake --preset release && cmake --build build-release`。本机依赖已全部就绪（Qt6/KF6/ECM/kdoctools/ktextaddons/libzstd）。
- **插件扩展点**：`KPluginMetaData::findPlugins("glownotepluginforms")` + `src/gui/pluginform/`（PluginFormManager/PluginForm）。官方示例插件 Basic Shapes（Triangle/XBox）已在本地副本删除，故默认无插件、顶栏插件下拉按钮自动隐藏（`ToolButtonSelectPlugin` 在 `PluginFormManager::isEmpty()` 时 setVisible(false)）；开发新形状插件仍需每种形状 item + factory + serializer/deserializer 四件套。

## 目录结构

```text
glownote/
├── CMakeLists.txt               顶层构建脚本：版本、依赖检查、编译选项
├── CMakePresets.json            CMake 构建预设
├── config-glownote.h.in            版本宏头文件模板
├── sanitizers.supp              ASAN/LSAN 泄漏抑制文件
├── Doxyfile                     Doxygen 文档配置
├── .agents/skills/glownote-project/   本 skill（项目级架构知识库）
├── assets/
│   ├── screenshot.png           应用截图
│   └── uml/                     UML 类图（puml 源 + png）
├── doc/                         KDE 手册（docbook，已中文化）
├── LICENSES/                    REUSE 合规许可证文本（法律文本，保留英文原文）
├── po/                          中文翻译（仅 zh_CN；英文为源语言，其余 28 种已精简删除）
├── synchronization_service/     ★ .NET 10 数据同步服务（服务器端，独立项目）
│   ├── SyncService.csproj       net10.0 Web 项目；构建时把项目文件夹路径写入程序集元数据
│   ├── Program.cs               最小 Web API：/api/status、/api/files、/api/files/upload、/api/files/download
│   └── synced_data/             同步数据存储目录（服务启动时自动创建；所有同步数据保存在此）
└── src/
    ├── apps/                    可执行目标
    │   ├── main.cpp             ★ 程序入口：图标主题/命令行解析/MainWindow
    │   └── autotests/
    ├── config/
    │   └── glownoteglobalconfig.kcfg   全局配置定义（kcfg）
    ├── data/                    desktop 入口、AppStream 元数据、application-x-glownote MIME 定义
    ├── icons/                   应用图标资源
    ├── gui/                     ★ 库 libglownotegui：数据模型层
    │   ├── item/                图元模型
    │   │   ├── item.hpp         ★ Item 抽象基类：绘制/命中检测/属性/变换/序列化接口
    │   │   ├── freeform.*       自由曲线（Bezier 平滑、压感）
    │   │   ├── rectangle.* / ellipse.* / line.* / diamond.* / polygon.*
    │   │   ├── arrow/           箭头 + 6 种箭头头部（none/open/unfilled/filled/circle/diamond）
    │   │   ├── text.*           文本图元
    │   │   ├── image.*          图片图元
    │   │   ├── group.*          分组图元
    │   │   └── factory/         ★ 各形状的 ItemFactory（创建入口）
    │   ├── properties/          属性系统（描边/填充/字号/不透明度等）
    │   ├── serializer/          ★ JSON 序列化/反序列化（每种形状一套）+ PNG/SVG 导出
    │   ├── pluginform/          ★ 插件接口 PluginForm + KPluginMetaData 发现与管理
    │   ├── customelements/      用户自定义元素（保存复用）
    │   ├── common/constants.hpp 全局常量（基准线宽度、坐标步长、缩放限制等）
    │   └── common/utils/        ZSTD 压缩、数学、手绘工具函数
    ├── widgets/                 ★ 库 libglownotewidgets：运行时与 UI 层
    │   ├── window/              ★ MainWindow 主窗口 + BoardLayout 布局
    │   ├── context/             ★ ApplicationContext（准单例）聚合层
    │   │   ├── renderingcontext.*    画布渲染/缩放/FPS
    │   │   ├── spatialcontext.*      QuadTree + 坐标变换 + 命令历史
    │   │   ├── uicontext.*           工具栏/属性栏/按键绑定等 UI 聚合（内置工具在此注册）
    │   │   ├── selectioncontext.*    选中集合与变换句柄
    │   │   └── coordinatetransformer.* 世界坐标 ↔ 屏幕坐标
    │   ├── controller/          ★ Controller：事件分发中枢（鼠标/键盘/触控笔/滚轮/拖放）
    │   ├── canvas/              Canvas 部件（内容层 + 覆盖层双缓冲）
    │   ├── common/              画布叠加渲染（renderitems：横线/参考基准线/坐标标签）
    │   ├── tools/               ★ 13 种绘图工具（继承 Tool 接口）
    │   │   └── selectiontool/   选择工具（状态机：移动/缩放/旋转）
    │   ├── item/itemcache/      逐图元渲染缓存（CacheGrid 瓦片）
    │   ├── command/             ★ 命令模式：撤销/重做（插入/删除/移动/旋转/分组等）
    │   ├── data-structures/     QuadTree 空间索引 / CacheGrid 瓦片缓存 / OrderedList z 序
    │   ├── page/                ★ 多页面：Page（独立 QuadTree + 撤销栈）/ PageManager
    │   ├── jobs/                SaveAs/Load/Serialize/Deserialize/AutoSave 作业
    │   ├── mime/                拖放与剪贴板（glownote/图片/SVG/文本 MIME 处理）
    │   ├── transformhandler/    移动/缩放/旋转/线段专用变换句柄
    │   ├── keybindings/         ActionManager（动作+快捷键）/ KeybindManager
    │   ├── components/          ToolBar / PropertyBar / TopWidgets 等 UI 组件
    │   ├── customelementswidget/ 自定义元素列表 UI
    │   ├── dialog/              设置对话框（通用/输入/数据同步/其他）
    │   │   ├── general/         常规设置页部件（自动保存/画布颜色/参考基准线/横线/调色板）
    │   │   ├── input/           输入设置页部件（手绘/选择）
    │   │   ├── misc/            其他设置页部件（电源管理）
    │   │   └── sync/            ★ 数据同步设置页部件（服务器连接：启用/链接测试；已同步文件：列表/下载）
    │   ├── sync/                ★ SyncManager：数据同步单例（连接测试门控、保存时自动上传、文件列表/下载）
    │   ├── dbus/                ManagePowerManagement（全屏时抑制锁屏）
    │   ├── debug/               调试对话框
    │   ├── resources/           光标/字体/图标 qrc 资源
    │   └── autotests/           widgets 层单元测试
```
（注：原 `src/plugins/basicshapes/` 官方示例插件已删除，`src/CMakeLists.txt` 不再 add_subdirectory(plugins)）

## 快速定位

| 想修改/查看什么 | 去哪里 |
| --- | --- |
| 程序入口、命令行参数 | `src/apps/main.cpp` |
| 主窗口组装、窗口标题、关闭逻辑 | `src/widgets/window/window.cpp` |
| 事件分发（鼠标/键盘/触控笔/手势） | `src/widgets/controller/controller.cpp` |
| 新增绘图工具 | 在 `src/widgets/tools/` 继承 `Tool`，再到 `src/widgets/context/uicontext.cpp` 的 `initializeUIContext()` 注册 |
| 新增形状图元 | `src/gui/item/` 加 item + `factory/`，`src/gui/serializer/` 加序列化 |
| 画布渲染、缩放逻辑 | `src/widgets/context/renderingcontext.cpp`、`src/widgets/canvas/` |
| 渲染性能/缓存 | `src/widgets/item/itemcache/`、`src/widgets/data-structures/cachegrid.cpp` |
| 撤销/重做 | `src/widgets/command/`（每种操作一个 Command 类） |
| .glownote 文件格式（保存） | `src/gui/serializer/` + `src/widgets/jobs/serializejob.cpp` |
| 文件加载/自动保存 | `src/widgets/jobs/loadjob.cpp`、`src/widgets/jobs/autosavejob.cpp` |
| 命中检测、空间查询 | `src/widgets/data-structures/quadtree.cpp` |
| 坐标变换（世界 ↔ 屏幕） | `src/widgets/context/coordinatetransformer.cpp` |
| 多页面管理 | `src/widgets/page/` |
| 快捷键、菜单动作 | `src/widgets/keybindings/actionmanager.cpp` |
| 属性栏（线宽/颜色等） | `src/widgets/components/propertybar.cpp` + `src/gui/properties/` |
| HUD 面板背景（左上/正上/左侧/左下等所有悬浮面板） | 统一走 `src/widgets/components/frame.cpp` Frame::paintEvent：先 blit 身后 Canvas 内容作合成基底（避免 HUD 单独重绘时 alpha 叠加变实），再叠 `hudBackgroundOpacity()`（设置「画布设置-HUD背景透明度」，0~100，默认 75）alpha 的背景色；边框始终不透明；连接 `GlowNoteGlobalConfig::configChanged` 实时刷新 |
| 属性栏折叠（面板下方独立的 `<` / `>` 小按钮） | `src/widgets/components/propertybar.cpp`：`PropertyBar` 是普通 `QWidget` 容器（内含 `Frame` 面板 `m_panel` + 下方按钮行）；`setCollapsed()` 用 `QVariantAnimation`（200ms / OutCubic）驱动 `m_collapseProgress`，`applyCollapseProgress()` 每帧设 `m_panel` 的 `maximumHeight` 并 `updateGeometry()`，`sizeHint()` 按进度插值（1.0 时只剩按钮尺寸）；箭头由 `PropertyBarToggleButton::paintEvent` 自绘粗折线（`QRectF{rect()}.center()` 保证精确居中），状态跨工具切换保持 |
| 默认调色板 | `src/widgets/dialog/general/defaultcolorswidget.cpp` |
| 拖放导入/复制粘贴 | `src/widgets/mime/` |
| 变换句柄（移动/缩放/旋转） | `src/widgets/transformhandler/` |
| 开发形状插件 | 参考 `src/gui/pluginform/`（PluginFormManager/PluginForm 接口；官方示例插件 Basic Shapes 已删除，新插件按 item + factory + serializer/deserializer 四件套编写，放到插件搜索路径如 `bin/glownotepluginforms/`） |
| 设置项 | `src/config/glownoteglobalconfig.kcfg` + `src/widgets/dialog/`（注意：kcfg 生成的方法名直接取 entry 名，如 Sync 组 `SyncEnabled` entry → `syncEnabled()`，**不会**自动加组名前缀） |
| 数据同步（设置页 UI） | `src/widgets/dialog/sync/`：`configuresyncwidget`（页）+ `syncconnectionwidget`（是否启用/链接服务器/测试链接）+ `syncfileswidget`（已同步文件列表/下载） |
| 数据同步（逻辑） | `src/widgets/sync/syncmanager.*`：单例；同步条件=Sync/SyncEnabled 已启用且链接测试通过；保存钩子在 `actionmanager.cpp`（saveCurrentFile/saveAsNewFile）与 `jobs/autosavejob.cpp`，启动时已启用则后台静默测试（`window.cpp`）；上传失败会清除验证状态 |
| 同步服务器（.NET 10） | `synchronization_service/`：`dotnet build -c Release && dotnet run`；接口见其 README；数据存项目文件夹内 `synced_data/`（可用环境变量 GLOWNOTE_SYNC_DATA_DIR 覆盖） |
| 主题模式（主菜单直接两项浅色/深色） | kcfg `Appearance.ThemeMode` 枚举（`EnumThemeMode::Light/Dark`，默认 Light）；两个互斥可勾选项**直接挂在主菜单**（`src/widgets/components/topleftwidgets.cpp`，**已替换掉 KColorSchemeMenu 的全方案列表**；子菜单 popup 在本应用的弹出环境里打不开，故不用子菜单，主菜单 also 改为构造时一次性构建）；`UIContext::isDarkTheme()` 改读该配置（不再看系统 Plasma 主题），`slotThemeChanged()` 用内置 `themePalette()`（Breeze 系浅色/深色，Active/Inactive/Disabled 三组；注意 Qt6.10 只有 `setColor(group, role, color)` 重载）应用应用级调色板 + 派生 tooltip 色 + 选画布浅/深背景色（与设置里 Light/Dark 背景色对应）。**坑**：kcfg 生成的 setter 只给成员赋值、从不 emit `configChanged`（信号声明了但无人发射，frame.cpp/uicontext 里的 configChanged 连接对写配置无效）；切换后必须 `save()` 持久化 + 手动调 `UIContext::slotThemeChanged()`（TopLeftWidgets 持 UIContext 指针直接驱动）；生成的枚举是 class 包嵌套 enum（`EnumThemeMode::type`），setter 实参是 int |
| 画布叠加渲染层级（参考基准线/书写横线） | `src/widgets/common/renderitems.cpp` renderCanvas：画布背景 → 横线 → 内容瓦片 → 基准线 → 选择句柄；基准线上每 `Common::referenceCoordinateStep`（500，定义于 `src/gui/common/constants.hpp`）世界像素画一个坐标刻度+数字标签（竖线标 y 在刻度右侧、横线标 x 居中在刻度下方且空间不足时翻到线上方，从 500 起，原点 0 不标）；坐标轴与刻度始终完全不透明，仅数字平时 90% 透明（10% 不透明度）、鼠标悬停其上时**即时**切为完全不透明（无动画）；设置「常规-基准线-刻度数字始终显示」（kcfg `BaselineLabelsAlwaysOpaque`，默认关）打开后数字始终不透明；鼠标位置经 `Controller::mouseMoved` → `RenderingContext::setMouseViewPos` 跟踪、`leave` 时清除，悬停状态存于 `RenderingContext::setBaselineLabelsHovered` |
| 文本拖框排版交互 | `src/widgets/tools/texttool.cpp`（overlay 拖框预览 + `setWrapWidth`） |
| 文本高亮（属性栏「文本高亮」行：选中文本背景烘焙高亮） | **烘焙式设计**：高亮作为字符格式写进文档选区（`TextItem::setProperty` 的 `TextHighlight` case：mergeCharFormat 背景色，透明色=清除），随 HTML 序列化持久化，离开文本框不丢失；选区装饰按字符游程拆分（draw() 里逐字符以 **+1 偏移窥探** `charFormat().background()` 同色合并成 run，每个 run 一条 `ctx.selections`；注意 `QTextCursor::charFormat()` 返回光标**左侧**字符格式，直接读游标位置会漏掉选区首字）：已高亮 run 用自身高亮色、未高亮 run 用经典 `Common::selectionBackgroundColor`，避免选区色盖住高亮状态。`Property::Type::TextHighlight`（`property.hpp/.cpp`：枚举末位、priority 20 排末行、序列化字符串 TextHighlight）；控件 `texthighlightwidget.cpp` **不用 ColorWidgetBase/公共调色盘、不支持自定义色**：固定互斥两色块（QButtonGroup：透明=无高亮 + 亮黄 #ffff00），点击即应用；`SelectionContext::updatePropertyOfSelectedItems` 对 TextHighlight **绕过 `needsPropertyUpdate` 相等门控**（色块是动作而非状态变更，重复点击也要烘焙新选区）；图元默认属性为透明；PropertyManager 注册、Text 工具 `m_properties` 末位、`mousePressed` 写栏值到新 item；属性栏重建时 `PropertyBar::assignPropertyValue` 从选中 item 回写控件勾选态；反序列化 QColor 分支在 `itemdeserializer.cpp` |
| 滚轮平滑滚动缓动 | `src/widgets/context/spatialcontext.cpp` `smoothScrollBy`（目标累加 + 指数缓动，直接 setOffsetPos 即取消） |
| 图标/光标资源 | `src/widgets/resources/`、`src/icons/` |
| 中文翻译 | `po/zh_CN/glownote.po` |
| 改了 po 但界面仍显示英文 | KF6 KLocalizedString 运行时加载的是**已安装**的 `~/.local/share/locale/zh_CN/LC_MESSAGES/glownote.mo`（不是 build 目录里的 mo）；改完 po 需 `msgfmt po/zh_CN/glownote.po -o ~/.local/share/locale/zh_CN/LC_MESSAGES/glownote.mo`（或重新安装）并重启应用 |
| 单元测试 | `src/gui/autotests/`、`src/widgets/autotests/` |
| UML 类图 | `assets/uml/uml-diagram.png`（源：`assets/uml/uml-plan.puml`） |

## 同步维护规则（重要）

项目发生改动后，必须执行以下同步维护：

1. **本 skill（必须）**：只要新增/删除/重命名了目录或关键文件，或新增工具/图元/插件/命令等结构性变化，必须同步更新本 skill 的「目录结构」与「快速定位」。
2. **README.md（有必要时）**：若改动涉及对外信息（功能描述、构建方式、依赖、架构调整），还须同步更新 README。
3. **变动记录**：由操作者主动提及时记录。按 agent-daily-log 规范将本次改动记入当天日志（`/home/lds7871/桌面/Agent日志/年_月_日_日志.md`）。
4. **git**：非操作者主动要求，不主动更新git状态，git由操作者手动维护。

本 skill 位于 `<项目根>/.agents/skills/glownote-project/SKILL.md`（项目级 skill，Agent 在本项目工作时自动发现）。
