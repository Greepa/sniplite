# 文字识别

在安装版或 portable_full 的首选项中选择“文字识别”。默认使用 PP-OCRv6 Tiny。按 F4 框选识别，Shift + F4 框选后复制。

| 引擎 | 准备 | 适用范围 |
| --- | --- | --- |
| PP-OCRv6 Tiny | 便携完整版自带，安装版按需下载 | 本机识别，支持保留表格列 |
| PP-OCRv6 Small | 额外下载 21.2 MB | 多语言，含日语 |
| PP-OCRv5 Korean | 额外下载 13.5 MB | 韩语 |
| Windows OCR | 在 Windows 语言选项安装所需 OCR 包 | 跟随系统或指定语言 |
| Apple Vision | macOS 内置 | 可选语言、精度与表格 |
| Umi-OCR | 安装并运行 Umi-OCR，开启 HTTP 服务 | 使用该服务的默认模型 |
| OCR.space | 在首选项输入密钥并点击“保存密钥” | 语言提示、Engine 2 或 Engine 3 |
| Google Cloud Vision | 在首选项输入密钥并点击“保存密钥” | 语言提示、普通或文档检测 |

Umi-OCR 默认连接本机 `127.0.0.1:1224`，默认不写入配置。要连接另一台设备，退出 sniplite，在 `sniplite.ini` 的 `[sniplite]` 下添加一行，换成该设备的实际地址后重新启动。

```ini
umi_ocr_address=192.168.1.10:1224
```

Windows 和 macOS 均支持 IPv4 和带方括号的 IPv6，例如 `[::1]:1224`。端口范围为 1 到 65535。无需填写协议和路径。删除该行或地址无效时恢复默认值。

对端的 Umi-OCR 需要允许本机连接。识别时会通过明文 HTTP 发送所选图像，请只使用可信网络内的服务。

选择在线引擎时，识别操作会将所选图像发送给对应服务，可能产生费用。仅在点击“保存密钥”后，Windows 凭据管理器或 macOS 钥匙串才会保存该引擎的密钥。可以点击“删除密钥”移除。密钥不会写入配置文件。请求失败不会转发给其他引擎。

离线资源的来源与许可证见 [sniplite-ocr](https://github.com/MrTangLuyao/sniplite-ocr)。切换引擎不会自动下载或删除已有资源。Windows 也可以把校验通过的附加模型放进程序旁的 ocr 目录。首次安装附加模型时会同时准备必要的基础包。
