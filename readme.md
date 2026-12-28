# Mac 游戏工作区

这里集中存放 Apple 芯片 Mac 上的游戏应用、构建工具、离线攻略和测试资料。**只想玩游戏时，直接打开下表中的应用即可。** 文中的相对路径以本文件所在目录为起点。终端命令也从这里执行。

| 想做什么 | 从哪里开始 |
|---|---|
| 玩《北欧女神·蕾娜斯》 | 在「应用程序」打开 `北欧女神·蕾娜斯.app`。工作区副本在 `VP/` |
| 跳过《北欧女神》开场 | 标题画面选 **Continue → 记忆卡 1 → 记录 1**，核对地点为阿尔托利亚山岳遗迹 |
| 玩《暗黑破坏神 II》离线增强版 | 打开 `d2r-work/out/macapp/D2R Plus.app`，详见[本地使用说明](d2r-work/out/macapp/使用说明.md) |
| 启动或构建其他 Switch 游戏 | 打开根目录的 `NX2Apple.app`，从游戏库启动，或按[中文版说明](NX2Apple/README.zh-CN.md)准备构建 |
| 更新应用或迁移存档 | 先退出游戏，按下文对应项目的路径备份存档。各应用的数据目录彼此独立 |

## 北欧女神·蕾娜斯

本地版本 **1.0（构建 10）**。应用内置 PCSX-ReARMed 核心、天幻 1.04 中文双盘、日文原版双盘和离线英灵手册。启动时沿用上次使用的盘。工作区副本和「应用程序」里的安装版共用同一张记忆卡，一次只打开一份。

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

英灵手册提供章节、迷宫、红莲迷宫、地图和攻略原图。可搜地点、人物或「换盘」。单独查攻略也可打开 `VP/英灵手册.app`。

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

## D2R Plus 2.1

本地增强版由 `d2r-mobile/` 和 `d2r-work/` 配合构建。默认使用「舒适养老」，可在「离线辅助 → 套用预设」切换轻量、舒适养老和爽刷。调整掉落后退回选角再进局。极乐世界角色沿用单独的掉落规则。

- 左键移动和交互，Shift + 左键使用主技能，右键使用当前技能，滚轮切换技能槽。
- I 或 B 开关面板，Q / E 翻页，Esc 返回。1–4 喝药，Shift + 数字给佣兵。
- 八爪鱼 4 在「操作 → 手柄布局」中先选自动识别。完整操作、倍率和实验功能见[本地说明](d2r-work/out/macapp/使用说明.md)。
- 角色目录为 `~/Library/Application Support/D2R Plus/save`。启动时备份非空存档到同级 `Backups`，保留最近 20 份。恢复前退出应用并另存当前 `save`。
- 历史离线构建和 NX2Apple 的同名游戏使用其他路径。切换版本前请分别备份。术士可用性、实体手柄和旧角色兼容性仍需按实际版本验证。

## NX2Apple 与 nxnative

`NX2Apple.app` 是图形启动器，`NX2Apple/` 是对应源码，`nxnative/` 是单独的引擎源码。根目录的 ZIP 是启动器安装包。首次构建先在启动器检查 Xcode 和依赖，按游戏配置选择本体、更新及配套内容，完成后从游戏库启动。

构建异常时，先记下游戏 ID、版本和所选引擎，再检查构建日志。应用能启动但游戏库未显示成功时，先核对输出目录和游戏库记录。可在 `~/Library/Application Support/nxnative/<游戏 ID>/` 查找 `last_build.json` 和 `save-location`，以实际记录为准。启动器的工具与引擎数据位于 `~/Library/Application Support/NX2Apple/`。

参考 [NX2Apple 构建说明](NX2Apple/BUILDING.zh-CN.md) · [游戏兼容列表](NX2Apple/GAMES.zh-CN.md) · [nxnative 说明](nxnative/README.md)。

## 本地构建与验证

### 北欧女神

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

### D2R Plus

源码与构建数据分开存放。已具备本地游戏数据、缓存和编译产物时，可从根目录重新打包。**这会更新现有输出目录**，先保留可用版本和自定义覆盖层。

```bash
DM_ROOT="$PWD/d2r-work" bash d2r-mobile/dm/tools/mac_app.sh
```

首次准备环境见 [D2R Mobile 中文说明](d2r-mobile/README.zh-CN.md) 和 [Mac 说明](d2r-mobile/docs/MAC.zh-CN.md)。本地脚本对 Plus 名称、输出目录、资源打包和覆盖层有专门设置，排错时查看 `d2r-work/*.log` 及 `d2r-work/out/macapp/romfs_overlay.local/`。

## 备份和分享

- `Diablo-II-1.0.35.0-dHzQeV/` 和 `repair-pQ2E1X/` 留有历史构建、日志、修复脚本或备份。清理前先核对存档和游戏库引用。
- `VP/` 中以数字命名的文件是开发期间使用的模拟器状态。部分测试依赖它们。玩家自己的即时存档位于用户资料库。
- 本工作区包含第三方项目、本地游戏数据、个人存档和构建日志。分享代码时请剔除游戏镜像、密钥、存档和私人路径，保留各子项目的许可与署名。核心许可见 [VP/Runtime/COPYING](VP/Runtime/COPYING)。

## 从私有 GitHub 仓库恢复工作区

[Releases 下载页](https://github.com/LezardZhang/mac-game-workspace/releases/latest)仅发布《北欧女神·蕾娜斯》。下载 `Lenneth-1.0-macOS.dmg` 并将游戏拖入「应用程序」即可。Git 中保留源码、测试脚本和第三方项目的版本引用，个人存档和本机测试状态不随仓库发布。

1. 克隆后在根目录执行 `git submodule update --init --recursive`，获取 NX2Apple、nxnative 和 D2R Mobile 的指定版本。
2. 只在全新检出的 D2R Mobile 子模块中执行 `git -C d2r-mobile apply ../patches/d2r-plus.patch`，恢复本地 Plus 改动。已有修改的工作区无需重复应用。打包 D2R Plus 所需的本地构建缓存和输入数据需另行准备。
3. 要用安装包中的资源重新构建北欧女神，请从应用的 `Contents/Resources/` 复制 `Discs/`、`Lenneth.icns` 至 `VP/`，将 `guide.html` 和 `originals/` 复制到 `VP/Guide/`。将 `Contents/Frameworks/Core.dylib` 复制为 `VP/Runtime/pcsx_rearmed_libretro.dylib` 后执行 `bash VP/build-player.sh`。重新生成攻略还需要本地的 `VP/Guide/store.js`。
