<div align="center">

<img src="../pics/icon.png" width="96" alt="sniplite 图标">

# sniplite

**极度轻量快速的截图贴图工具**

[![English](https://img.shields.io/badge/English-eaeef2?style=flat-square)](../README.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-1677e5?style=flat-square)](README.zh-CN.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-eaeef2?style=flat-square)](README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-eaeef2?style=flat-square)](README.es.md)

[![版本](https://img.shields.io/github/v/tag/Greepa/sniplite?sort=date&label=%E7%89%88%E6%9C%AC&style=flat-square&color=1677e5)](https://github.com/Greepa/sniplite/releases) [![系统](https://img.shields.io/badge/%E7%B3%BB%E7%BB%9F-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#下载) [![许可证](https://img.shields.io/badge/%E8%AE%B8%E5%8F%AF%E8%AF%81-MIT-3b82f6?style=flat-square)](../LICENSE)

<a href="https://trendshift.io/repositories/360581" target="_blank" rel="noopener noreferrer"><img src="https://trendshift.io/api/badge/trendshift/repositories/360581/weekly?language=Assembly" alt="Trendshift — Assembly 周榜" width="250" height="55"></a>
<a href="https://trendshift.io/repositories/360581" target="_blank" rel="noopener noreferrer"><img src="https://trendshift.io/api/badge/trendshift/repositories/360581/daily?language=Assembly" alt="Trendshift — Assembly 日榜" width="250" height="55"></a>

[**下载**](#下载) | [默认快捷键](#默认快捷键) | [性能对比](#性能对比)

<img src="../pics/zh/demo-edit.png" alt="框选一块区域，直接在上面画圈、箭头、文字和序号" width="66%">
<br>
<img src="../pics/zh/demo-select.png" alt="截图前自动识别鼠标下的窗口和控件，放大镜能看清像素和颜色" width="32.5%"> <img src="../pics/zh/demo-pin.png" alt="把截图或文字钉在屏幕最上层，滚轮缩放" width="32.5%">
<br>
<img src="../pics/zh/demo-long.png" alt="滚动页面，自动拼成一张长截图" width="66%">

</div>

## 这个项目是什么

sniplite 是一个 Windows 上的截图与贴图工具。按 `F1` 框选一块区域，标注完直接复制或保存；也可以把截图钉在屏幕最上层，边做事边对照。平时安静地待在托盘里，空闲内存约 11 MB，本体不到 500 KiB，不需要任何额外运行库。

本分支在上游 sniplite 的基础上移除了录屏与 OCR 两个模块，其余功能全部保留：截图、标注、贴图、长截图、取色和命令行。

## 功能

**截图**

- 框选区域、窗口或单个控件：鼠标下的窗口与控件会被自动识别
- 全屏、多显示器、不同缩放比的高分屏与 HDR
- 框选时带放大镜，实时显示像素位置与颜色
- 按 `R` 恢复上次选区，按 `PgUp` 打开截图历史
- 双击自动复制，可选快速保存上次选区

**标注**

- 矩形、椭圆、直线、箭头、画笔、荧光笔、马赛克、文字、序号、聚光灯、放大镜、取色
- 已添加的批注可以再次修改、调整层级，支持撤销重做
- 按住 `Shift` 把直线或箭头拉直，拖动空心圆调整弧度

**贴图**

- 把截图或剪贴板文字钉在任意窗口之上，滚轮缩放，`Ctrl` + 滚轮调透明度
- 选中贴图后用方向键逐像素微调
- `Shift` + 双击切换缩略图，按 `Esc` 删除选中的贴图
- 右键可复制、保存、编辑、重置、恢复、上一张、文字、缩略图、隐藏/显示全部

**长截图**：滚动页面时边滚边拼接成一张长图

**取色器**：拾取屏幕上任意像素，实时预览，输出 HEX 或 RGB

**历史**：`PgUp` / `PgDn` 翻看历史截图，默认只存在内存里，可在首选项开启退出时保存

**可脚本化**：完整的命令行支持无界面截图、贴图、绘图与导出，并提供本地 MCP 服务供 AI 客户端调用

**纯净轻量**：单个可执行文件，无运行库依赖，无广告、不收集数据

**多语言**：内置 8 种语言，默认跟随系统

> [!IMPORTANT]
> 本项目的很多交互借鉴了 Snipaste 这款软件，其交互逻辑过于完美，向 Snipaste 开发者表示致敬。



## 下载

前往 [Releases](https://github.com/Greepa/sniplite/releases/latest) 下载安装版或便携版。

| Windows 版本 | MCP | 自动更新 |
| --- | --- | --- |
| `sniplite_win_setup_amd64.exe` | 有 | 有 |
| `sniplite_<版本>_portable_full.exe` | 有 | 无 |
| `sniplite_<版本>_portable_standard.exe` | 无 | 无 |

## 兼容性

- **系统**：Windows 10 2004+
- **架构**：仅支持 x86-64 (amd64)
- **显示**：支持多屏 不同缩放比高分屏（DPI）与 HDR 屏幕
- **依赖**：无需额外运行库



## 基本快捷键

| 按键 | 作用 |
| --- | --- |
| `F1` | 开始截图 |
| `F3` | 贴图（剪贴板图片或文字） |
| `Shift+F3` | 隐藏 / 显示所有贴图 |
| `Enter` | 复制截图 |
| `Ctrl+S` | 保存截图 |
| `Ctrl+T` / `鼠标中键` | 直接贴图 |
| `Ctrl+L` | 长截图 |
| `Esc` | 取消 |

更多快捷键与选项可在托盘右键 **首选项** 中查看 大部分快捷键都可以修改

<img src="../pics/ui/zh-CN.png" alt="sniplite 首选项" width="66%">



截图时按 R 恢复上次选区，按 PgUp 打开截图历史，用 PgUp 和 PgDn 翻页。历史默认只存在内存中，可在首选项开启退出时保存。历史文件未加密。

选中贴图后用方向键微调，按住 Shift 双击可切换缩略图。拖动直线或箭头上的空心圆调整弧度，按住 Shift 拖动可拉直。

## 命令行

支持在终端或脚本中调用 安装版与便携版通用，运行 `sniplite help` 可查看帮助

| 命令                                   | 作用                                                 |
| -------------------------------------- | ---------------------------------------------------- |
| `sniplite capture`                     | 交互截图（同 `F1`）                                  |
| `sniplite capture --full --out a.png`  | 无界面截全屏并保存                                   |
| `sniplite capture --rect 0,0,800,600`  | 无界面截指定区域到剪贴板                             |
| `sniplite capture --wait --once`       | 等待截完返回；未运行时截完即退出                     |
| `sniplite pin [图片]`                  | 贴图（省略路径则贴剪贴板）                           |
| `sniplite pick`                        | 打开取色器                                           |
| `sniplite settings [页面]`             | 打开首选项（可指定 `hotkeys`、`update` 等页）      |
| `sniplite update [--install]`          | 检查更新（`--install` 自动安装）                     |
| `sniplite status` / `quit` / `version` | 查看状态 / 退出 / 版本号                             |

[自动化指南](automation.md) 包含编辑、贴图历史及本机 MCP 客户端的使用示例。

- **组合输出**：`capture` 可同时搭配 `--out 文件或目录`、`--clip`（复制）、`--pin`（贴图）
- **脚本友好**：支持 `--json` 输出，并带标准退出码（`0` 成功、`6` 取消等）
- **临时切换**：`sniplite start --gdi` 用省内存抓屏，`--dxgi` 切回高速模式



## 性能对比

| 软件 | 下载大小 | 空闲内存 | 按下热键到就绪 |
| --- | --- | --- | --- |
| **sniplite** | 0.4 MB | 11 MB | 12 ms |
| Snipaste 2.11.3 | 19 MB | 50 MB | 121 ms |
| PixPin 3.6.6 | 66 MB | 31 MB | 142 ms |
| Greenshot 1.3.328 | 4 MB | 16 MB | 252 ms |
| Flameshot 15.0.0 | 18 MB | 6 MB | 未测得 |
| ShareX 22.4.0 | 139 MB | 58 MB | 未测得 |

<sub>非严谨测试，仅供参考。</sub>



## 编译

安装 Zig 0.17.1 和 [NSIS 3 Unicode](https://nsis.sourceforge.io/)，运行 `zig build package` 即可在 `zig-out/packages` 生成安装版和两个带版本号的便携版。单独编译某个版本和 macOS 构建方式见[构建选项](architecture.md)。



## 许可证

本项目基于 [MIT](../LICENSE) 协议开源。

本体仅依赖 Windows 系统库。
