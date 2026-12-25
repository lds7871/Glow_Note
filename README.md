# GlowNote —— 自由记录，无限创意

基于 KDE 社区 [Drawy](https://apps.kde.org/zh-cn/drawy/) 白板软件修改而来的笔记软件 —— 在无限画布上记录、整理笔记与灵感。

<img src="./assets/screenshot.png" style="width: 100%" />

## 简介

GlowNote 是一款继承了[Drawy](https://apps.kde.org/zh-cn/drawy/)的**简洁**与**高性能**的笔记软件，使用体验类似于微软 OneNote——既能像白板一样自由书写绘制，也能像笔记软件一样组织图文内容。

> 微软白板在2026年10月停止支持，用户甚至连打开的权利都没有。作为微软白板（Microsoft Whiteboard）和 OneNote 的用户来说，这两个软件不仅不好用，其中一个甚至已经不让用了...此时[Drawy](https://apps.kde.org/zh-cn/drawy/)如同天神降临一般指引着我未来的路，在简单体验[Drawy](https://apps.kde.org/zh-cn/drawy/)后发现对触控和笔控以外的不错，遂进行修改与二次开发。

| 功能 | 说明 |
| --- | --- |
| 压感手绘与全触控支持 | 触屏/数位板/触控笔 |
| 双指触控 | 为windows系统适配了双指移动与缩放功能 |
| 无限画布与 UI | 向下向右无限拓展、用于定位的基准坐标线与写字线、优化的UI交互和视觉效果 |
| 内容与排版 | 支持图片、文本与基础形状；文本采用拖框排版与支持多字体和高亮 |
| 导出 | 将作品导出为图片（PNG）或 SVG |
| 调色板 | 可自定义 |
| 页面与存储 | 多页面、撤销/重做、自动保存与云存储（需要自己搭建示例服务器） |
| 配置 | 所有关键配置均可自由调整参数 |
| 本地化 | 完全本地化 |

## 技术栈

| 项 | 要求 |
| --- | --- |
| 语言标准 | C++23 |
| GUI 框架 | Qt 6 Widgets（≥ 6.10） |
| KDE Frameworks | KF6（≥ 6.19）：KConfig、KXmlGui、KI18n、IconThemes 等 |
| 构建 | CMake（≥ 3.27）+ ECM（extra-cmake-modules） |
| 压缩库 | libzstd（.glownote 文件为 JSON + ZSTD 压缩） |
| 同步服务（可选） | .NET 10（ASP.NET Core 最小 Web API，独立项目） |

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


### 数据同步

- **注意**： 此服务需用户自行开启与搭建示例服务器
- **客户端**：`src/widgets/sync/syncmanager.*`（同步逻辑单例）+ `src/widgets/dialog/sync/`（设置页「数据同步」）。
  同步条件：设置中「是否启用」已勾选 **且** 「测试链接」通过；满足后每次保存（含自动保存）都会把文件自动上传到服务器，
  上传失败会清除验证状态、需重新测试。设置页下方可浏览服务器已同步的文件并下载。
- **服务端**：[synchronization_service/](synchronization_service/)，基于 **.NET 10**（ASP.NET Core 最小 Web API），
  所有同步数据默认保存在服务器项目文件夹内的 `synced_data/` 目录中。详见 [synchronization_service/README.md](synchronization_service/README.md)。


## 自行编译

依赖：Qt6（Widgets）、KF6（见 [CMakeLists.txt](CMakeLists.txt)）、ECM、libzstd、shared-mime-info。

### 使用 cmake

```bash
cd <GlowNote 源码目录>
cmake --preset release
cmake --build build-release
./build-release/bin/glownote
```

### 使用 kde-builder

```bash
kde-builder glownote
```

### 使用 ASAN

可借助 `sanitizers.supp` 文件，例如：

```bash
LSAN_OPTIONS=suppressions=$PWD/sanitizers.supp glownote
```

## Drawy致谢与许可证

GlowNote 基于 KDE 社区软件 **Drawy** 修改而来，在此特别感谢 Drawy 项目及其所有开发者的工作：

- 项目主页：<https://apps.kde.org/zh-cn/drawy/>
- 源代码：<https://invent.kde.org/graphics/drawy>
- 许可证：Drawy 采用 [GPL-3.0-or-later](https://spdx.org/licenses/GPL-3.0-or-later.html)

Drawy 是一款优秀的无限白板工具，GlowNote 在其基础上进行了二次开发（功能增强与定制化修改）。依照 GPL-3.0-or-later 的要求，GlowNote 作为其修改/衍生版本，同样以 GPL-3.0-or-later 许可证发布（见下节）。

## 许可证（本项目）

本项目（GlowNote）采用 GNU 通用公共许可证第 3 版或更高版本（**GPL-3.0-or-later**），许可证全文见根目录 [LICENSE](LICENSE)。各文件许可证以文件头 SPDX 标注为准，其他相关许可证文本见 [doc/LICENSES/](doc/LICENSES/)。
