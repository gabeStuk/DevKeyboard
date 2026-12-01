# Dev Keyboard

Fcitx5 input method (c++) to define hotkeys for various developer-related text transformations.

## Demo

[Video Walkthrough](https://youtu.be/mb8m5pDA0pQ)

[Extended Demo](https://youtu.be/0ZdQvWe6EIM)

## MVP Functionality

- [x] Sha256
- [x] Base64
- [x] Cases (camelCase, TitleCase, snake_case, CAPITAL_SNAKE_CASE)

## Future Functionality

- [x] Use a pre-edit window to type a message and then insert it in a specific case or in b64/sha
- [x] Configurable hotkeys
- [ ] Numeric base conversion

## Tech Stack
- C++ (built with CMake)
- [Fcitx](https://wiki.archlinux.org/title/Fcitx) input method framework
- [OpenSSL](https://openssl-library.org/) cryptography library

## Installation

### Dependencies
- [CMake](https://cmake.org/)
- [OpenSSL](https://www.openssl.org/)
- [Ninja](https://ninja-build.org/)
- [Fcitx5](https://fcitx-im.org/wiki/Fcitx_5)

##### Example Installation
- Ubuntu
```sh
sudo apt install -y cmake build-essential ninja-build # cmake + ninja
sudo apt install -y openssl libssl-dev # openssl
sudo apt install -y fcitx5 fcitx5-configtool fcitx5-gtk fcitx5-qt im-config # fcitx5, use kde-config-fcitx5 instead of fcitx5-configtool for KDE
```
- Fedora
```sh
sudo dnf install cmake gcc-c++ ninja-build # cmake + ninja
sudo dnf install openssl openssl-devel # openssl
sudo dnf install fcitx5 fcitx5-gtk fcitx5-qt # fcitx5, use kcm-fcitx5 instead of fcitx5-configtool for KDE
```
- Arch
```sh
sudo pacman -S base-devel cmake ninja # cmake + ninja
sudo pacman -S openssl # openssl
sudo pacman -S fcitx5-im fcitx5-mozc # fcitx5, add kcm-fcitx5 for KDE
```

After all dependencies are resolved, run

```sh
scripts/build.sh
```

### Configure Build
In the project root directory
```sh
scripts/config-build.sh
```
### Building

> **__NOTE:__**
>
> To use the [prebuilt version](./release/), skip this step and run the installation directly

### Installation

##### Install Input Method
```sh
sudo scripts/install.sh
```

## Usage

After switching to the DevKeyboard input method (DK), highlight a span of text and press one of the configured hotkeys to convert that string to a specific case (see configuration section below for list of keys and their transformations)
(ie. code is so cool -> <mark>code is so cool</mark> -> (\*press f5\*) -> codeIsSoCool)

Additionally, by pressing the configured preedit hotkey (default `Ctrl`+`Shift`+`Space`), you can type out text in a preedit window and then press one of the hotkeys to insert that text in that specific case (or `Enter` to insert it as-is). This uses the same system as romanization for character-based languages (ie. 'ni hao' inserted as 你好). This feature is useful for places where fcitx struggles with selection, such as in a terminal.


## Configuration
To access fcitx5 input method configuration, go to System Settings > Input Method on KDE or run `fcitx5-configtool` for a GUI on other systems.
The config file for DevKeyboard is located at `~/.config/fcitx5/conf/dk.conf` by default

### Options
```ini
Override present capitalization in camel/title case # -- for example, 'frontDoor frame' -> [false: 'frontDoorFrame'], [true: 'frontdoorFrame' (frontDoor is read as one word)]
CamelOverrideCap=False

[BeginCompose] # ('Begin a preedit composition' in the GUI) -- Opens the preedit window to type text and insert it in a specific case
0=Control+Shift+space # default value

[UpperKey] # ('To UPPER CASE Conversion Key' in the GUI) -- Key for converting text to UPPER CASE
0=F1 # default value

[LowerKey] # ('To lower case Conversion Key' in the GUI) -- Key for converting text to lower case
0=F2 # default value

[SnakeKey] # ('To snake_case Conversion Key' in the GUI) -- Key for converting text to snake_case
0=F3 # default value

[UpperSnakeKey] # ('To UPPER_SNAKE_CASE Conversion Key' in the GUI) -- Key for converting text to UPPER_SNAKE_CASE
0=F4 # default value

[CamelKey] # ('To camelCase Conversion Key' in the GUI) -- Key for converting text to camelCase
0=F5 # default value

[TitleKey] # ('To TitleCase Conversion Key' in the GUI) -- Key for converting text to TitleCase
0=F6 # default value

[Sha256Key] # ('To sha256 (5d5b09...) Conversion Key' in the GUI) -- Key for converting text to its sha256 hash
0=F7 # default value

[ToB64Key] # ('To Base64 Conversion Key' in the GUI) -- Key for converting text to its base64 encoding (ie. abc -> YWJj)
0=F8 # default value

[FromB64Key] # ('From Base64 Conversion Key' in the GUI) -- Key for converting a base64 string to normal text (ie. a2V5cw== -> keys)
0=F9 # default value
```