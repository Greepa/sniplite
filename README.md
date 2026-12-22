<div align="center">

<img src="pics/icon.png" width="96" alt="sniplite icon">

# sniplite

**Ultra-light, blazing-fast screenshot and pin tool**

[![English](https://img.shields.io/badge/English-1677e5?style=flat-square)](README.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](docs/README.zh-CN.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](docs/README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](docs/README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](docs/README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-eaeef2?style=flat-square)](docs/README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](docs/README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-eaeef2?style=flat-square)](docs/README.es.md)

[![version](https://img.shields.io/github/v/tag/Greepa/sniplite?sort=date&label=version&style=flat-square&color=1677e5)](https://github.com/Greepa/sniplite/releases) [![system](https://img.shields.io/badge/system-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#download) [![license](https://img.shields.io/badge/license-MIT-3b82f6?style=flat-square)](LICENSE)

<a href="https://trendshift.io/repositories/360581" target="_blank" rel="noopener noreferrer"><img src="https://trendshift.io/api/badge/trendshift/repositories/360581/weekly?language=Assembly" alt="Trendshift — Assembly repository of the week" width="250" height="55"></a>
<a href="https://trendshift.io/repositories/360581" target="_blank" rel="noopener noreferrer"><img src="https://trendshift.io/api/badge/trendshift/repositories/360581/daily?language=Assembly" alt="Trendshift — Assembly repository of the day" width="250" height="55"></a>

[**Download**](#download) | [Basic shortcuts](#basic-shortcuts) | [Performance](#performance)

<img src="pics/demo-edit.png" alt="Select an area and draw circles, arrows, text and numbers right on it" width="66%">
<br>
<img src="pics/demo-select.png" alt="Before a capture, the window or control under the mouse is found for you; the magnifier shows pixels and colors" width="32.5%"> <img src="pics/demo-pin.png" alt="Pin a screenshot or text on top of the screen; the wheel zooms" width="32.5%">
<br>
<img src="pics/demo-long.png" alt="Scroll a page and it is stitched into one long screenshot" width="66%">

</div>

## What it is

sniplite is a screenshot and pin tool for Windows. Press `F1`, drag out an area, mark it up and send it away — or pin it so it floats above other windows while you work. It stays out of the way in the tray, costs about 11 MB of idle memory, and the whole binary is under 500 KiB with no extra runtimes.

This branch drops two modules from upstream sniplite — screen recording and OCR — and keeps the rest: capture, annotation, pins, long screenshots, color picking and the command line.

## Features

**Capture**

- Area, window or single control: the window or control under the cursor is detected for you
- Full screen, multiple monitors, mixed DPI scaling and HDR
- Magnifier with live pixel position and color while selecting
- Press `R` to restore the last selection, `Page Up` to reopen capture history
- Auto-copy on double click, optional quick save of the last selection

**Annotate**

- Rectangle, ellipse, line, arrow, pen, marker, mosaic, text, number, spotlight, magnifier and color picker
- Re-edit annotations you already placed, change their layer order, undo and redo
- Hold `Shift` to straighten a line or arrow, drag its hollow handle to bend it

**Pin**

- Pin a screenshot or clipboard text above any window, zoom with the scroll wheel, `Ctrl` + wheel for opacity
- Move a selected pin with the arrow keys, one pixel per press
- `Shift` + double-click toggles its thumbnail, `Esc` removes it
- Right-click for copy, save, edit, reset, restore, last, text, thumbnail and hide/show all

**Long screenshot**: scroll the page and it is stitched into one image as you go

**Color picker**: pick any pixel on screen, live preview, HEX or RGB output

**History**: `Page Up` / `Page Down` browse past captures; kept in memory by default, saving on exit is optional

**Scriptable**: a full command line for headless capture, pins, drawing and export — plus a local MCP server for AI clients

**Clean and small**: one binary, no runtime, no ads, no telemetry

**Multilingual**: 8 built-in languages, follows Windows by default

> [!IMPORTANT]
> Many interactions in this project are borrowed from Snipaste — its UX is simply too good. Huge respect to the Snipaste developer.

## Download

Grab the installer or portable build from [Releases](https://github.com/Greepa/sniplite/releases/latest).

| Windows package | MCP | Updates |
| --- | --- | --- |
| `sniplite_win_setup_amd64.exe` | Yes | Yes |
| `sniplite_<version>_portable_full.exe` | Yes | No |
| `sniplite_<version>_portable_standard.exe` | No | No |

## Compatibility

- **OS**: Windows 10 2004+
- **Architecture**: x86-64 (amd64) only
- **Display**: Multi-monitor, mixed-DPI scaling, and HDR
- **Dependencies**: Zero extra runtimes

## Basic shortcuts

| Key | Action |
| --- | --- |
| `F1` | Capture |
| `F3` | Pin clipboard image or text |
| `Shift+F3` | Hide / show all pins |
| `Enter` | Copy capture |
| `Ctrl+S` | Save capture |
| `Ctrl+T` / `Middle click` | Pin directly |
| `Ctrl+L` | Long screenshot |
| `Esc` | Cancel |

Press R to restore the last selection or Page Up to open capture history. Browse with Page Up and Page Down. History is kept in memory by default. Saving it on exit is optional and unencrypted.

Use the arrow keys to move a pin by one pixel. Shift and double-click to toggle its thumbnail. Drag the hollow handle on a line or arrow to bend it. Hold Shift while dragging to straighten it.

Right-click the tray icon → **Settings** for more shortcuts and options. Most shortcuts can be remapped.

<img src="pics/ui/en.png" alt="sniplite Settings" width="66%">

## Command line

Works from terminals or scripts in both installed and portable builds. Run `sniplite help` for usage.

| Command | Action |
| --- | --- |
| `sniplite capture` | Interactive capture (same as `F1`) |
| `sniplite capture --full --out a.png` | Headless full-screen capture to file |
| `sniplite capture --rect 0,0,800,600` | Headless region capture to clipboard |
| `sniplite capture --wait --once` | Wait until done; quit afterwards if not already running |
| `sniplite pin [image]` | Pin an image (or clipboard if omitted) |
| `sniplite pick` | Open color picker |
| `sniplite settings [page]` | Open Settings (`hotkeys`, etc.) |
| `sniplite update [--install]` | Check for updates (`--install` updates automatically) |
| `sniplite status` / `quit` / `version` | Status / quit / version |

[Automation guide](docs/automation.md) covers editing, pin history and local MCP clients.

- **Mix outputs**: `capture` lets you combine `--out <file|dir>`, `--clip`, and `--pin`
- **Script-friendly**: Supports `--json` output and standard exit codes (`0` ok, `6` cancelled, etc.)
- **One-off switch**: `sniplite start --gdi` for low-memory capture; `--dxgi` to switch back to fast mode

## Performance

| Tool | Download | Idle memory | Hotkey to ready |
| --- | --- | --- | --- |
| **sniplite** | 0.4 MB | 11 MB | 12 ms |
| Snipaste 2.11.3 | 19 MB | 50 MB | 121 ms |
| PixPin 3.6.6 | 66 MB | 31 MB | 142 ms |
| Greenshot 1.3.328 | 4 MB | 16 MB | 252 ms |
| Flameshot 15.0.0 | 18 MB | 6 MB | N/A |
| ShareX 22.4.0 | 139 MB | 58 MB | N/A |

<sub>Casual benchmark — for reference only.</sub>

## Build

Run `zig build package` with Zig 0.17.1 and [NSIS 3 Unicode](https://nsis.sourceforge.io/) to build the installer and both versioned portable executables in `zig-out/packages`. See [build options](docs/architecture.md) for individual editions and macOS.

## License

Open source under the [MIT](LICENSE) License.

The core binary only uses Windows system libraries.
