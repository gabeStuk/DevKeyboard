# Dev Keyboard

Fcitx5 addon (c++) to define hotkeys for various developer-related text transformations.

## MVP Functionality
- Sha256
- Base64
- Cases (camelCase, TitleCase, snake_case, CAPITAL_SNAKE_CASE)

## Future Functionality
- Numeric base conversion
- Configurable hotkeys

## Tech Stack
- C++ (built with CMake)
- [Fcitx](https://wiki.archlinux.org/title/Fcitx) input method framework
- [OpenSSL](https://openssl-library.org/) cryptography library

## Installation


### Configure Build
In the project root directory
```sh
scripts/config-build.sh
```
### Building

> **__NOTE:__**
>
> To use the [prebuilt version](./release/), skip this step and run the installation directly

#### Dependencies
- [CMake](https://cmake.org/)
- [OpenSSL](https://www.openssl.org/)
- [Ninja](https://ninja-build.org/)
- [Fcitx5](https://fcitx-im.org/wiki/Fcitx_5)

###### Example Installation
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


### Installation

##### Install Input Method
```sh
scripts/install.sh
```