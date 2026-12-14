# GlowNote

你随手的无限头脑风暴工具！—— 面向 KDE 的轻量级高性能无限白板

<img src="./assets/screenshot.png" style="width: 100%" />

## 简介

GlowNote 是一款以**简洁**与**高性能**为设计目标的轻量级无限白板，具备白板工具应有的核心功能：

1. 压感手绘（支持数位板/触控笔，含笔尾橡皮擦）
2. 画布新建时固定于左上角原点，仅可向右侧与下方无限拓展；最左侧与最顶部带有参考基准线，可在常规设置中自定义基准线颜色（随浅色/深色主题）与离窗口边距（0–50 px）；还可启用书写横线（模拟写字本），间隔/厚度/颜色/透明度均可调，横线仅盖在画布背景上、不遮挡内容
3. 支持图片、文本与基础形状（矩形、椭圆、直线、箭头、菱形、自由曲线等）；文本采用拖框排版：按住左键拉出编辑框，框宽即最大换行宽度，高度随内容增长
4. 将作品导出为图片（PNG）或 SVG
5. 可自定义调色板
6. 多页面、撤销/重做、自动保存
7. 滚轮上下滚动采用平滑缓动移动
8. 左侧属性浮动栏**下方**带一个独立的小折叠按钮（粗箭头）：点击 `<` 收起面板，按钮变为 `>`，点击 `>` 再展开，展开/收起带 200ms 缓动动画；收起状态在切换工具时保持
9. 数据同步：设置中可启用同步、填写同步服务器地址并测试链接；启用且链接测试通过后，**每次保存文件都会自动上传**到服务器；也可在设置页浏览、下载服务器上已同步的文件（同步服务见 `synchronization_service/`，基于 .NET 10）
10. 以及更多！

## 技术栈

| 项 | 要求 |
| --- | --- |
| 语言标准 | C++23 |
| GUI 框架 | Qt 6 Widgets（≥ 6.10） |
| KDE Frameworks | KF6（≥ 6.19）：KConfig、KXmlGui、KI18n、IconThemes 等 |
| 构建 | CMake（≥ 3.27）+ ECM（extra-cmake-modules） |
| 压缩库 | libzstd（.glownote 文件为 JSON + ZSTD 压缩） |

## 架构总览

### 三层库结构

```text
glownote（可执行文件，src/apps）
  └── libglownotewidgets（运行时与 UI 层，src/widgets）
        └── libglownotegui（数据模型层，src/gui）
```

- **libglownotegui**：纯数据模型——图元（Item）、属性系统、JSON 序列化、插件接口（PluginForm）。不依赖 UI，可独立测试。
- **libglownotewidgets**：应用运行时——主窗口、事件控制器、绘图工具、画布渲染、撤销/重做命令、空间索引、文件作业、多页面等。
- **glownote 可执行文件**：只负责初始化（图标主题、样式）与命令行解析。

### 核心数据流

```text
Qt 事件 → Canvas 转发 → Controller 分发 → 当前 Tool 处理
    → 创建/修改 Item → 写入当前 Page 的 QuadTree → 记录 Command（撤销栈）
    → RenderingContext 标记重绘 → ItemCache/CacheGrid 缓存渲染 → Canvas 双缓冲上屏

保存/加载：Page/QuadTree → ItemSerializer(JSON) → ZSTD 压缩 → .glownote 文件
```

类图（PlantUML 生成）见 [assets/uml/uml-diagram.png](assets/uml/uml-diagram.png)，源文件 [uml-plan.puml](assets/uml/uml-plan.puml)。⚠️ 该类图早于多页面等特性，个别类与当前代码有出入，以代码为准。

### 数据同步

- **客户端**：`src/widgets/sync/syncmanager.*`（同步逻辑单例）+ `src/widgets/dialog/sync/`（设置页「数据同步」）。
  同步条件：设置中「是否启用」已勾选 **且** 「测试链接」通过；满足后每次保存（含自动保存）都会把文件自动上传到服务器，
  上传失败会清除验证状态、需重新测试。设置页下方可浏览服务器已同步的文件并下载。
- **服务端**：[synchronization_service/](synchronization_service/)，基于 **.NET 10**（ASP.NET Core 最小 Web API），
  所有同步数据默认保存在服务器项目文件夹内的 `synced_data/` 目录中。详见 [synchronization_service/README.md](synchronization_service/README.md)。

> 📁 完整的**目录结构**与**快速定位**表已移入项目级 skill [`.agents/skills/glownote-project/SKILL.md`](.agents/skills/glownote-project/SKILL.md)：Agent 在本项目工作时会自动发现并加载它，并随代码改动同步维护。

## 编译

依赖：Qt6（Widgets）、KF6（见 [CMakeLists.txt](CMakeLists.txt)）、ECM、libzstd、shared-mime-info。

### 使用 kde-builder

```bash
kde-builder glownote
```

### 使用 cmake

```bash
git clone https://invent.kde.org/graphics/glownote && cd glownote
cmake --preset release
cmake --build build-release
./build-release/bin/glownote
```

### 使用 ASAN

可借助 `sanitizers.supp` 文件，例如：

```bash
LSAN_OPTIONS=suppressions=$PWD/sanitizers.supp glownote
```

## 讨论

欢迎加入 GlowNote 的 Matrix 房间一起讨论：https://go.kde.org/matrix/#/#glownote:kde.org

## 许可证

本项目采用 GNU 通用公共许可证第 3 版（GPL-3.0-or-later）。各文件许可证以文件头 SPDX 标注为准，许可证全文见 [LICENSES/](LICENSES/)。