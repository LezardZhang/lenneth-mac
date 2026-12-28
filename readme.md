# 北欧女神·蕾娜斯 Mac 版

[下载 macOS 安装包（约 1.2 GB）](https://github.com/LezardZhang/lenneth-mac/releases/latest/download/Lenneth-1.0-macOS.dmg) · [发布说明](https://github.com/LezardZhang/lenneth-mac/releases/latest) · [开场后存档导入说明](VP/StartSave/README.md)

适用于 **Apple 芯片 Mac**。应用 1.0（构建 10）内置 PCSX-ReARMed 核心、天幻 1.04 中文双盘、日文原版双盘和离线图文攻略。支持自动换盘、键盘和手柄改键、三槽即时存档。

## 安装与游玩

1. 下载并打开 `Lenneth-1.0-macOS.dmg`，把「北欧女神·蕾娜斯」拖入「应用程序」。应用使用本地签名，未做 Apple 公证。
2. 从「应用程序」启动。按 **⌘K** 查看按键，按 **⌘G** 打开攻略，按 **⌘J** 回到游戏。下次启动会沿用上次使用的盘。
3. 想跳过序章长剧情，可先退出游戏，按安装包内「开场后存档（可选）」的说明导入，再选 **Continue → 记忆卡 1 → 记录 1**。**导入会替换整张记忆卡，已有进度请先备份。**

### 开始游戏

- 想看完整剧情，选择 **New Game**。
- 想从战斗教学开始，读取普通难度的开场后存档。角色在遗迹入口的存档水晶旁，往右走即可。若记录 1 已被你改写，先查看存档地点和时间。
- 想继续上次即时保存的画面，打开「即时存档」，选中对应槽位后按 **⌘L**。

### 键盘和手柄

下表按八爪鱼 4 的实体位置列出默认键位。菜单中的「确认」和「取消」也适用于标题画面。

| PS 按键 | 键盘 | 手柄 |
|---|---|---|
| 上、左、下、右 | W、A、S、D | 十字键或左摇杆 |
| △ 三角 | I | 上方 Y |
| □ 方块 | J | 左侧 X |
| × 取消 | K | 下方 A |
| ○ 确认 | L | 右侧 B |
| L1、R1 | Q、E | LB、RB |
| L2、R2 | U、O | LT、RT |
| Start、Select | 回车、空格 | Menu / ＋、View / − |

「游戏 → 自定义键盘按键」用 **⌘,** 打开，「游戏 → 自定义手柄按键」用 **⇧⌘,** 打开。手柄面板可实时查看输入、切换 A/B 确认方式或单独改键。重复选键会交换绑定，点「保存」后生效。若 macOS 将手柄识别为 Pro Controller，先按实体键核对面板显示。

| 快捷键 | 用途 |
|---|---|
| ⌘K | 查看当前键盘和手柄绑定 |
| ⌘P | 暂停或继续 |
| ⌘G / ⌘J | 打开英灵手册 / 返回游戏 |
| ⌘S / ⌘L | 写入 / 读取当前即时存档槽位 |

英灵手册提供章节、迷宫、红莲迷宫、地图和攻略原图。可搜地点、人物或「换盘」。

### 正式存档、即时存档和恢复

**长期进度请在游戏内保存到记忆卡。** 即时存档适合战斗重试、跳跃前留档或临时离开。两者可以并用。

| 项目 | 行为 |
|---|---|
| 游戏内「记录」 | 写入 `Lenneth.mcr`。从标题画面 Continue 读取，四个盘位共用 |
| 即时存档 | 3 个独立槽位。先从「即时存档」菜单选槽，再按 ⌘S 覆盖该槽。退出后保留，菜单显示保存时间 |
| 即时读档 | ⌘L 恢复当时的游戏画面、光盘和最高成长开关，保留当前记忆卡内容 |
| 撤销上次读档 | 从「即时存档」菜单返回最近一次即时读档前的进度。仅本次运行有效，无法找回被覆盖的旧槽位 |
| 手柄快捷键 | 默认关闭。可在「即时存档」菜单启用 L3 存档、R3 读档。若摇杆按下已绑定游戏动作，需先释放相应绑定 |

在「游戏 → 打开存档目录」查看文件，也可在访达按 **⇧⌘G** 前往 `~/Library/Application Support/LennethPS/`。

- `Lenneth.mcr` 是 128 KiB 的正式记忆卡。换盘前和首次使用相关金手指前，应用会另存带时间戳的备份。
- `即时存档-1.vps` 至 `即时存档-3.vps` 保存模拟器状态。换核心或升级应用前，建议额外留一份游戏内存档。
- **恢复整张记忆卡会替换卡内所有记录。** 先完全退出应用，复制整个存档目录到安全位置，再将选定的备份复制为 `Lenneth.mcr`，重新打开并用 Continue 核对。
- 源码附带[普通难度开场后存档](VP/StartSave/开场后-普通难度.mcr)，DMG 内的「开场后存档（可选）」文件夹提供同一份记忆卡。请按[存档导入说明](VP/StartSave/README.md)操作。不要用 `VP/QA4/` 中的模拟章节测试卡替换正式进度。

### 换盘与画面

第四章结束前建议在游戏内另存一格。出现 **请放入 DISC 2** 后等待几秒即可。跨章节读取记忆卡时，应用会按游戏提示在同一语言的两张盘间自动切换。即时读档直接恢复保存时的盘号。

若提示一直未消失，选择「换盘 → 载入」中对应的盘。**「重启到」会重新启动游戏，未保存进度会丢失。** 正常换盘可以一直使用中文版。第五章进入世界地图后，建议另存新档再读回确认。

中文版已针对旧兼容模式引起的世界地图黑底做了运行时修复。若仍只见角色和小地图，先确认启动的是构建 8 或更新版本，再从游戏内记忆卡读档检查。

### 金手指

「金手指」菜单提供贤者之石效果、2 倍或 3 倍静音加速、MP 补给、出战队员 CP 补给和评价恢复。最高成长需在战斗结算或分配经验前开启，只影响之后的升级。关闭开关不会撤回已经写进角色的成长或资源。建议保留一格使用前的正式存档。

## 本地构建与验证

源码包含应用、攻略生成工具、测试和开场后存档。光盘、核心动态库、图标和生成好的攻略随安装包提供。首次在全新仓库中构建时，先安装上方的应用，再从仓库根目录复制资源。已有本地修改时请先备份，以下命令会覆盖同名文件。

```bash
(
  set -e
  app="/Applications/北欧女神·蕾娜斯.app/Contents"
  cp -cR "$app/Resources/Discs" "$app/Resources/Lenneth.icns" VP/
  cp -cR "$app/Resources/guide.html" "$app/Resources/originals" VP/Guide/
  cp "$app/Frameworks/Core.dylib" VP/Runtime/pcsx_rearmed_libretro.dylib
)
```

构建副本和安装版共用同一张记忆卡，一次只打开一份。重新生成攻略还需要本地的 `VP/Guide/store.js`。

准备好 Xcode 命令行工具和 macOS SDK。构建脚本使用 Clang、系统框架、zlib、`install_name_tool` 和 `codesign`。已有攻略和光盘资源时，可直接执行以下命令。

```bash
(
  cd VP
  bash build-player.sh
  codesign --verify --deep --strict "北欧女神·蕾娜斯.app"
  "./北欧女神·蕾娜斯.app/Contents/MacOS/Lenneth" --verify-vp
)
```

自检会打开窗口，使用临时记忆卡测试引导、手册和盘位切换，完成后退出。构建只更新 `VP/` 下的应用。要更新安装版，先退出游戏，保留旧版副本，再把新应用复制到「应用程序」。

| 代码或资源 | 维护用途 |
|---|---|
| `VP/Player.m`、`VP/Core.h` | 应用窗口、输入、音画、记忆卡、模拟核心和地形修复 |
| `VP/Bindings.h`、`VP/Gamepad.h` | 键盘与手柄设置、映射和偏好保存 |
| `VP/QuickState.h`、`VP/QuickState.inc` | 即时存档格式、校验、恢复、槽位菜单和撤销 |
| `VP/AutoDisc.h`、`VP/PromptSamples.inc` | 中日文换盘提示识别。更换汉化版本后需重新验证 |
| `VP/Cheats.h`、`VP/Tricks.inc` | 成长、资源和倍速开关 |
| `VP/Runtime/`、`VP/Discs/` | libretro 核心和光盘资源。`Game.m3u` 顺序必须是 CN1、CN2、JP1、JP2 |
| `VP/Guide/` | 手册源码、生成页面和 `originals/` 原图目录 |
| `VP/QA/`、`VP/QA4/` | 输入、战斗、即时存档、世界地图与自动换盘测试 |

只有修改攻略时才需要重新生成页面。编辑 `guide.base` 和对应脚本后，使用 Python 3 和 Node.js 执行下列命令，再重新构建主应用。

```bash
(cd VP/Guide && python3 publish.py && node test.js && bash build.sh)
```

仅在重新准备本地光盘资源时使用 `VP/prepare.py`。它依赖特定的 `Source/VP.zip` 文件顺序、日版镜像校验值和对应补丁，会重写 `Discs/` 下的文件。先备份现有光盘目录，其他版本或美版镜像不能直接套用。

**专项回归测试**会更新工作区测试产物。以下命令使用本地已有测试夹具，需保留 `VP/165000`、`VP/QA4/ch4.mcr` 等文件。换盘脚本还依赖「应用程序」中的安装版核心和光盘。

```bash
(
  set -e
  cd VP
  clang -O2 -fobjc-arc -framework Cocoa -framework WebKit -framework GameController \
    -framework AVFoundation QA/quicktest.m Guide/GuidePanel.m \
    Runtime/pcsx_rearmed_libretro.dylib -lz -o QA/quicktest
  bash QA/quicktest.sh
  bash QA4/check.sh
  bash QA4/cross.sh
)
```

`quicktest.sh` 验证即时读档、重启、跨盘、撤销和记忆卡隔离。`check.sh` 使用模拟第四章进度验证结算、换盘、第五章存档和重启读回。`cross.sh` 用生成的双章节测试卡检查中日文双向换盘和地形显示。专项测试未覆盖从序章到结局的完整流程。
