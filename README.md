# Sierra Breeze Enhanced

A native KWin window decoration for KDE Plasma 6.

## Desktop Appearance

#### Golden Gate Dark Window

![Modern window style](screenshots/modern-window.png)

#### Golden Gate Desktop View

![Modern window style](screenshots/modern-desktop.png)

## Included Decorations


#### Golden Gate

| Golden Gate | Golden Gate Active |
| :---: | :---: |
| <img src="screenshots/buttons/macGoldenGate.png" width="240" alt="macOS Golden Gate buttons"> | <img src="screenshots/buttons/macGoldenGateActive.png" width="240" alt="macOS Golden Gate Active buttons"> |

#### Tahoe

| Tahoe | Tahoe Active | Tahoe Dark Aurorae |
| :---: | :---: | :---: |
| <img src="screenshots/buttons/macSierra.png" width="240" alt="macOS Tahoe buttons"> | <img src="screenshots/buttons/macTahoeActive.png" width="240" alt="macOS Tahoe Active buttons"> | <img src="screenshots/buttons/macDarkAurorae.png" width="240" alt="macOS Tahoe Dark Aurorae buttons"> |


#### Sierra Breeze

| SBE Sierra | SBE Sierra Active | SBE Sierra Inactive |
| :---: | :---: | :---: |
| <img src="screenshots/buttons/sbeSierra.png" width="240" alt="SBE Sierra buttons"> | <img src="screenshots/buttons/sbeSierraActive.png" width="240" alt="SBE Sierra Active buttons"> | <img src="screenshots/buttons/sbeSierraInactive.png" width="240" alt="SBE Sierra Inactive buttons"> |

| SBE Dark Aurorae | SBE Dark Aurorae Active | SBE Dark Aurorae Inactive |
| :---: | :---: | :---: |
| <img src="screenshots/buttons/sbeDarkAurorae.png" width="240" alt="SBE Dark Aurorae buttons"> | <img src="screenshots/buttons/sbeDarkAuroraeActive.png" width="240" alt="SBE Dark Aurorae Active buttons"> | <img src="screenshots/buttons/sbeDarkAuroraeInactive.png" width="240" alt="SBE Dark Aurorae Inactive buttons"> |

#### Symbols

| Sierra Color Symbols | Dark Aurorae Color Symbols |
| :---: | :---: |
| <img src="screenshots/buttons/sierraColorSymbols.png" width="240" alt="Sierra Color Symbols buttons"> | <img src="screenshots/buttons/darkAuroraeColorSymbols.png" width="240" alt="Dark Aurorae Color Symbols buttons"> |

| Sierra Monochrome Symbols | Dark Aurorae Monochrome Symbols |
| :---: | :---: |
| <img src="screenshots/buttons/sierraMonochromeSymbols.png" width="240" alt="Sierra Monochrome Symbols buttons"> | <img src="screenshots/buttons/darkAuroraeMonochromeSymbols.png" width="240" alt="Dark Aurorae Monochrome Symbols buttons"> |

#### System

| Plasma | Gnome |
| :---: | :---: |
| <img src="screenshots/buttons/plasma.png" width="240" alt="Plasma buttons"> | <img src="screenshots/buttons/gnome.png" width="240" alt="Gnome buttons"> |


## Install a prebuilt package

- Arch Linux:
```
git clone https://aur.archlinux.org/kwin-decoration-sierra-breeze-enhanced-git.git
cd kwin-decoration-sierra-breeze-enhanced-git
makepkg -si
cd ..
rm -rf kwin-decoration-sierra-breeze-enhanced-git
```

## Install from source

Use a Plasma 6.3 or newer desktop with **KDecoration3** development files that
match your installed KWin. The build uses C++20, Qt 6.6 or newer, KDE Frameworks
6, CMake and Extra CMake Modules. Build the plugin again after a KWin upgrade
if Plasma can no longer load it.

### Fedora KDE Plasma Desktop

[KDecoration development package](https://packages.fedoraproject.org/pkgs/kdecoration/kdecoration-devel/)

```sh
sudo dnf install gcc-c++ cmake make extra-cmake-modules gettext \
  qt6-qtbase-devel qt6-qtbase-private-devel qt6-qtdeclarative-devel \
  kdecoration-devel kf6-kcmutils-devel kf6-kconfig-devel kf6-kconfigwidgets-devel \
  kf6-kcoreaddons-devel kf6-kguiaddons-devel kf6-kiconthemes-devel \
  kf6-ki18n-devel kf6-kwindowsystem-devel libxcb-devel
```

### Arch Linux and EndeavourOS

[KDecoration package and dependencies](https://archlinux.org/packages/extra/x86_64/kdecoration/)

```sh
sudo pacman -S --needed base-devel cmake extra-cmake-modules gettext \
  qt6-base qt6-declarative kdecoration kcmutils kconfig kconfigwidgets \
  kcoreaddons kguiaddons kiconthemes ki18n kwindowsystem libxcb
```

### Debian 13 and Kubuntu 26.04

KDecoration3 development files are available for [Debian 13](https://packages.debian.org/trixie/libkdecorations3-dev)
and [Ubuntu 26.04](https://packages.ubuntu.com/resolute/libkdecorations3-dev).

```sh
sudo apt update
sudo apt install build-essential cmake extra-cmake-modules gettext \
  qt6-base-dev qt6-base-private-dev qt6-declarative-dev libxcb1-dev \
  libkdecorations3-dev libkf6kcmutils-dev libkf6config-dev libkf6configwidgets-dev \
  libkf6coreaddons-dev libkf6guiaddons-dev libkf6iconthemes-dev \
  libkf6i18n-dev libkf6windowsystem-dev
```

### openSUSE Tumbleweed

```sh
sudo zypper install gcc-c++ cmake make extra-cmake-modules gettext-tools \
  qt6-widgets-devel qt6-dbus-devel qt6-gui-private-devel qt6-declarative-devel libxcb-devel \
  kdecoration6-devel kf6-kcmutils-devel kf6-kconfig-devel kf6-kconfigwidgets-devel \
  kf6-kcoreaddons-devel kf6-kguiaddons-devel kf6-kiconthemes-devel \
  kf6-ki18n-devel kf6-kwindowsystem-devel
```

### Alpine Linux

Enable the [community repository](https://pkgs.alpinelinux.org/package/edge/community/x86_64/kdecoration-dev) for your Alpine release. Run these commands
as root or with `doas`.

```sh
apk add build-base cmake extra-cmake-modules gettext-dev libxcb-dev \
  qt6-qtbase-dev qt6-qtbase-private-dev qt6-qtdeclarative-dev kdecoration-dev \
  kcmutils-dev kconfig-dev kconfigwidgets-dev kcoreaddons-dev kguiaddons-dev \
  kiconthemes-dev ki18n-dev kwindowsystem-dev
```

### Build and activate


```sh
chmod +x ./install.sh
./install.sh
```

Or alternatively,

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/usr -DKDE_INSTALL_USE_QT_SYS_PATHS=ON
cmake --build build/release --parallel 3
sudo cmake --install build/release
```

Open **System Settings → Colors & Themes → Window Decorations**, and select
**Sierra Breeze Enhanced**. KWin may have to be replaced after building to load the decoration.

## Customize

The settings panel exposes configurations for;

| Category | Setting | Configurable |
| --- | --- | --- |
| **Title** | Alignment | Left, center, center (full width) or right |
| | Font | Plasma's window title font or any installed font |
| | Letter spacing | Fractional spacing for titles with uneven gaps |
| **Buttons** | Style | Golden Gate, Tahoe, Sierra Breeze, Plasma, Gnome and symbol styles |
| | Position | Plasma's button layout or macOS layout |
| | Size | Tiny to very large |
| | Spacing | Gap between buttons |
| | Padding | Space around the buttons, which also sets the title bar height |
| | Horizontal offset | Extra distance from the side of the window |
| | Unison hovering | Light up all buttons when the pointer is over one |
| **Window** | Title bar visibility | Hide it never, when maximized or always |
| | Corner radius | How round the corners are, or 0 for square |
| | Corner rounding | Round the top corners when maximized, and the bottom corners on windows with no borders |
| | Background | Opacity and gradient |
| | Colors | Match the title bar to the window color, or use the system foreground colors |
| | Separator | Line between the title bar and the window |
| **Effects** | Animations | Turn on or off and set the duration |
| | Shadows | Size, strength and color, with separate settings for inactive windows |
| **Overrides** | Window-specific rules | Different settings for windows matched by title or class |



![Sierra Breeze Enhanced settings](screenshots/SBE_settings.png)

## Troubleshooting

- **CMake cannot find KDecoration3.** Check that the development package
  contains `KDecoration3Config.cmake`. Older Plasma 5 packages supply a
  different interface.
- **The decoration is missing from System Settings.** Check that the install
  log places `sierrabreezeenhanced.so` in Qt 6's `org.kde.kdecoration3` plugin
  directory. The settings module goes in `org.kde.kdecoration3.kcm`.
  Run `qtpaths6 --plugin-dir` to check your distribution's Qt plugin path.

## Uninstall

```sh
chmod +x ./uninstall.sh
./uninstall.sh
```

Or alternatively,

```sh
sudo cmake --build build/release --target uninstall
```

Configuration settings remain in `~/.config/sierrabreezeenhancedrc`.

## License and credits

Sierra Breeze Enhanced started as a fork of Breeze Enhanced. It builds on Breeze,
Sierra Breeze and Breeze Enhanced, with work by Salva Ardid, Tsu Jan,
the KDE window decoration authors and the contributors listed in the
[change log](ChangeLog) and repository history. The combined project is
distributed under the [GNU GPL v3](LICENSE).
