# CtrBoy
 CtrBoy is a GB/GBC emulator for 3DS based on Walnut-CGB and minigb-apu.

## Features
CtrBoy supports various features including:
- Auto-save to SD card.
- Save states.
- RTC via the 3DS's RTC.
- Using console BIOSes.
- Game screenshots in PNG format.
- Multiple color modes for DMG games.
- Multiple scaling modes.
- RetroAchievements support.

## Setup
### Installation
1. Download `CtrBoy.cia` or `CtrBoy.3dsx` from the [releases](https://github.com/is-grass/CtrBoy/releases/latest/) page.

2. Install CtrBoy:
    - `CtrBoy.cia`
        1. Copy the file to any folder on your SD card and put it back in your console.
        2. Boot FBI and locate the file.
        3. Press on the file, and then press on `Install and delete CIA` and confirm.
        4. Exit from FBI.
        5. Start CtrBoy from the Home menu.
    - `CtrBoy.3dsx`
        1. Copy the file to `sdmc:/3ds`.
        2. Boot the Homebrew Launcher.
        3. Select CtrBoy and start it.

### Usage
1. Put your legally dumped games (with `.gb` or `.gbc` extension) in any folder of your SD card.
2. Place your BIOS files in `sdmc:/CtrBoy/`. *(Optional)*
3. Start the emulator and use the built-in file explorer to select a ROM to play.

## Controls
### Menus
- `A` Load a game, open a directory.
- `B` Exit from a menu or directory.
- `Y` Open the recently played menu.
- `X` Close the app.
- `D-Pad`, `Circle Pad` Navigate the menus.
- `Touch Screen` Go to settings.

### Game
- `A`, `B`, `D-Pad`, `Circle Pad`, `START` and `SELECT` Control the game.
- `X` Close the app.
- `Y` Open the achievements list.
- `Touch Screen` Pause or stop emulation, go to settings, take a screenshot, save-load a state, open the achievements list.

## Settings
When first booted CtrBoy will automatically create the `sdmc:/CtrBoy/settings.toml` file to store settings. If wanted it can be edited directly from the settings menu or manually from a computer.\
The possible settings are:

| Setting | Values | Description |
| :--------------- | :-------- | :-------- |
| `dmg_color_mode` | `0, 1, 2` | The color mode used for DMG games. In the settings it is shown as `DMG Green`, `Pocket Grey`, `GBC Colors`. |
| `screen_scale` | `0, 1, 2` | The scale of the screen. In the settings menu it is shown as `160x144`, `266x240`, `320x240`. |
| `bios` | `0, 1, 2` | The currently used BIOS. In the settings it is shown as `Disabled`, `DMG`, `CGB`. When this settings is not `0` a legally dumped BIOS should be placed at `sdmc:/CtrBoy/` the name shoud be `dmg_bios.bin` for DMG and `gbc_bios.bin` for GBC. |
| `base_path` | `default`, `<path-to-folder` | The folder wich will be showed when the emulator is started. Currently not editable through the settings menu. |
| `save_path` | `game`, `<path-to-folder>` | The folder where save files are stored. If set to `game`, they will be saved in the `saves` subfolder inside the game's directory; otherwise, they will be stored in the specified path. |
| `state_path` | `game`, `<path-to-folder>` | The folder where save states are stored. If set to `game`, they will be saved in the `state` subfolder inside the game's directory; otherwise, they will be stored in the specified path. |
| `screenshot_path` | `game`, `<path-to-folder>` | The folder where screenshots are stored. If set to `game`, they will be saved in the `screenshot` subfolder inside the game's directory; otherwise, they will be stored in the specified path. |

## Building
Dependencies:
- make
- [devkitARM](https://devkitpro.org/wiki/Getting_Started)
- [makerom](https://github.com/3DSGuy/Project_CTR)
- [bannertool](https://github.com/diasurgical/bannertool/)

After installing devkitARM install the needed portlibs with:
```
(dkp-)pacman -S 3ds-libpng 3ds-curl
```
Copy makerom and bannertool to `/opt/devkitpro/tools/bin` on Linux or `C:\devkitPro\tools\bin` on Windows.

Then go in the repo folder and run:
```
./build.sh
```
Or if you are on Windows double click `build.cmd`.

If you get errors make shure that you have the necessary devkitPro directories in your `PATH` and you are in the repo directory.

## Planned additions
- ~~Allow path settings editing directly from the settings menu.~~ *(Added)*
- ~~Add a recently played list.~~ *(Added)*

## Credits
- **Emulation Core:** [Walnut-CGB](https://github.com/Mr-PauI/Walnut-CGB) by [Mr-PauI](https://github.com/Mr-PauI), based on [Peanut-GB](https://github.com/deltabeard/Peanut-GB) by [deltabeard](https://github.com/deltabeard) (Mahyar Koshkouei).
- **APU Emulation:** [minigb-apu](https://github.com/deltabeard/minigb_apu) by deltabeard, based on [MiniGBS](https://github.com/baines/MiniGBS) by [Alex Baines](https://github.com/baines).
- **RetroAchievements support:** [rcheevos](https://github.com/RetroAchievements/rcheevos) by the [RetroAchievements](https://github.com/RetroAchievements) team and all the [contributors](https://github.com/RetroAchievements/rcheevos/graphs/contributors?all=1).


## Disclaimer
This project is an independent, open-source Game Boy and Game Boy Color emulator for Nintendo 3DS.

- **No Affiliation:** "Game Boy", "Game Boy Color", and "Nintendo 3DS" are registered trademarks of Nintendo Co., Ltd. This project is not affiliated with, endorsed by, or sponsored by Nintendo.
- **No Copyrighted Material Included:** This repository does not contain any copyrighted ROMs, BIOS files, or proprietary code. Users must supply their own legally obtained backups from hardware and software they own.
- **No Warranty:** This software is provided "as is", without warranty of any kind, express or implied. The author assumes no responsibility for any misuse of this software.

## License
This project is distributed under the GNU General Public License GPLv3 or later. See `LICENSE` for more details.