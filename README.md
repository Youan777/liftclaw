# liftclaw

STM32F103C8Tx（Cortex-M3）的 STM32CubeIDE 工程。

## 打开工程

不要双击 `.cproject` / `.project`：CubeIDE 会把它们当成普通文件打开，工程不会出现在左侧列表里。

正确做法（任选其一）：

1. `File → Import → General → Existing Projects into Workspace`，选择本目录。
2. `File → Open Projects from File System`，Directory 选择本目录。

## 目录

| 路径 | 说明 |
| --- | --- |
| `Core/Inc`、`Core/Src` | 用户代码与 HAL 初始化 |
| `Core/Src/Output` | 电机、PS2、OLED 等模块 |
| `Core/Src/liftclaw` | 机械爪、云台、步进相关模块 |
| `Drivers/` | STM32F1 HAL 驱动与 CMSIS |
| `liftclaw.ioc` | CubeMX 工程配置 |
| `STM32F103C8TX_FLASH.ld` | 链接脚本 |

## 编译

在 CubeIDE 里选 Debug 或 Release 直接 Build 即可。

## 注意

- `.settings/` 下的文件由 CubeIDE 按本机环境自动改写（含工具链哈希），不是手工配置。
