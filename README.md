# SteamlessController

A lightweight Windows system tray app that lets you use a **Steam Controller** as a standard gamepad - without Steam running.

<img width="263" height="154" alt="image" src="https://github.com/user-attachments/assets/7f4a63f6-b700-47dd-aeac-1fa8f78fcd04" />

When **Steamless Mode** is active, the app disables the controller's built-in keyboard/mouse emulation (lizard mode) and exposes it as a virtual Xbox controller (or PlayStation controller) via [ViGEmBus](https://github.com/nefarius/ViGEmBus), making it compatible with any game that supports Xbox or PlayStation controllers.

## Features

- Supports all connection modes! Puck, wired, and Bluetooth!
- Runs alongside Steam! No need to close Steam to toggle modes or force you to use your PC in a weird way.
- Brand new extensive remapping controls for back buttons and trackpads. Save custom mappings and automatically load them per game!
- Use the trackpad as a **directional pad** — press its outer edge for a direction and its middle for a button of its own — or as a **single button**. Each direction, the click and a tap are all rebindable.
- Auto modes mean the app turns on when you want it, and off when you don't. Or, use manual control to turn on and off when you want.
- **Steam + Y turns the controller off**, just like it does under Steam.
- Start on launch, suppress notifications, make this utility your own.

<img width="478" height="373" alt="image" src="https://github.com/user-attachments/assets/171522c4-71a3-46ff-bfa1-d7c5d4b845c6" />

<img width="770" height="780" alt="image" src="https://github.com/user-attachments/assets/0c4da5c6-6c9f-4748-a8b8-7552e90ad6d9" />

## Requirements

### To run
- Windows 10 or later (64-bit)
- [ViGEmBus](https://github.com/nefarius/ViGEmBus/releases/latest) driver installed
- Steam Controller — wired USB (PID `0x1302`), wireless dongle (PID `0x1304`), or Bluetooth LE (PID `0x1303`, pair via Windows Bluetooth settings)

### To build
- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- [CMake](https://cmake.org/download/) 3.20 or later (included with Visual Studio, or install separately)
- Windows SDK 10.0.22000 or later (installed via Visual Studio Installer)

## Building

```bat
git clone https://github.com/ddeverill/SteamlessController.git
cd SteamlessController
cmake -B build
cmake --build build --target SteamlessController
```

The executable will be at `build\Debug\SteamlessController.exe`.

For a release build:

```bat
cmake -B build/release -G "Visual Studio 18 2025"
cmake --build build/release --config Release --target SteamlessController
```

> If you have Visual Studio 2022, replace `"Visual Studio 18 2025"` with `"Visual Studio 17 2022"`.

## Building the installer

The installer is compiled from `resources\InnoInstallerScript.iss` with [Inno Setup](https://jrsoftware.org/isinfo.php). It needs two things a fresh clone does not have.

**Release builds of all three executables it packages.** The command in the previous section builds only the tray app:

```bat
cmake --build build/release --config Release --target SteamlessController
cmake --build build/release --config Release --target SteamlessDeviceCycle
cmake --build build/release --config Release --target ViGEmBusProbe
```

`SteamlessDeviceCycle` is the elevated helper that restarts the controller's device node. `ViGEmBusProbe` is how Setup checks whether the driver actually installed, and it stays in the install folder afterwards as a diagnostic.

**The ViGEmBus driver installer**, which is not in this repository — it is a 6 MB vendored binary, and `*.exe` is gitignored. Download it from [ViGEmBus releases](https://github.com/nefarius/ViGEmBus/releases/latest) and place it here:

```
resources\ViGEmBus_1.22.0_x64_x86_arm64.exe
```

The filename must match `#define ViGEmSetup` at the top of the script. Inno resolves `[Files]` sources when it compiles, so a missing or differently named payload fails the build outright rather than producing an installer that silently ships no driver. If you update the ViGEmBus version, change the `#define` to match the new filename.

## CMake Targets

During development, I leveraged a number of small tools to help decode what buttons were mapped to, how parts of the Steam Controller device acquisition process worked, etc. These might be useful to you as well, feel free to build them and use them without needing to reinvent the wheel.

| Target | Description |
|---|---|
| `SteamlessController` | Main system tray application |
| `SteamlessDeviceCycle` | Elevated helper that disables and re-enables the controller's device node, run as an on-demand scheduled task. Shipped by the installer. |
| `ViGEmBusProbe` | Reports whether a ViGEm bus is present by enumerating its interface. Used by Setup to verify the driver installed, and shipped as a diagnostic. |
| `SteamProbe` | Console diagnostic tool — dumps raw HID report bytes as you interact with the controller. Useful for protocol research. |
| `RawControllerProbe` | Checks whether `Windows.Gaming.Input.RawGameController` can enumerate the Steam Controller (requires WinRT). |
| `GameLibraryProbe` | Console diagnostic — lists every application the per-game profile picker can find, with the source each came from and a per-source count. Ask for its output when someone reports that a game is missing from the picker. Given a directory, it instead runs only the Epic manifest reader against it. |

## How it works

The Steam Controller exposes a vendor HID collection (usage page `0xFF00`) that carries all game input in a 54-byte report (ID `0x42`) at ~60 Hz. By default the firmware runs in **lizard mode**, emulating a keyboard and mouse so the controller works without drivers.

SteamlessController sends HID feature reports to disable lizard mode, then reads the raw input reports and translates them into a virtual Xbox 360 controller via ViGEmBus. A background heartbeat re-sends the disable command every 800 ms to keep lizard mode off.

The full input report layout is documented in [`src/steam/SteamController.h`](src/steam/SteamController.h).

### Per-game profiles

A profile can be attached to one game instead of applying everywhere. The game
is chosen from a picker that draws on several sources at once: both Start Menu
and both Desktop shortcut folders, the installed MSIX/Store package list, Steam's
own manifests, and the records kept by the Epic Games Store, GOG Galaxy, Ubisoft
Connect and Battle.net. Anything none of those know about - a portable build, an
emulator, an itch.io download - can be added by hand, either by picking it out of
the applications currently running or by browsing to its `.exe`.

Whichever profile applies is decided by what is in the *foreground*, not by what
is running: a launcher that stays resident long after the game exits would
otherwise keep claiming the controller. See
[`src/app/ForegroundWatcher.h`](src/app/ForegroundWatcher.h) for why, and
[`src/app/GameLibrary.h`](src/app/GameLibrary.h) for the four shapes a game's
saved identity can take.

## Third-party

- [ViGEmClient](https://github.com/nefarius/ViGEmClient) — MIT License, built from source as a static library
- [Barlow](https://github.com/jpt/barlow) and [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) — SIL Open Font License 1.1, built into the executable unmodified. The license texts are in [`resources/fonts`](resources/fonts) and are installed next to the program

## Code signing policy

Note: While we've been approved for signing by our fantastic partners at SignPath, we're still pending our final production signature. Right now, debug builds are signed with a debug signature, and while the production build pipeline is set up, the final signature isn't live yet, so that path will fail. I'll update this readme when it's live!

Free code signing provided by [SignPath.io](https://about.signpath.io), certificate by [SignPath Foundation](https://signpath.org).

Releases will be built and signed by the [Release workflow](.github/workflows/release.yml) from this repository's source. Only this project's own executables and installer will be signed. The bundled ViGEmBus installer is signed by its own publisher and passes through unchanged.

Team roles:

- Committers and reviewers: [Dylan Deverill](https://github.com/ddeverill)
- Approvers: [Dylan Deverill](https://github.com/ddeverill)

### Privacy

SteamlessController sends no data about you or your system anywhere. Its fonts are built into the program, so no window loads anything from the web. The one network request it can cause is opt-in:

- If the ViGEmBus driver is missing, clicking the notification that says so opens its download page in your browser.
