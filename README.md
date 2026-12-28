# NutShell

This is NutShell, a window-based shell for the TI-84 Plus CE calculator!

More detailed description coming soon

## Smol disclaimer

**NO AI WAS USED IN THE MAKING OF THIS SHELL AT ALL!!!!**

## ANOTHER DISCLAIMER

**RUN THIS SHELL AT YOUR OWN RISK, IT HAS A RISK OF CRASHING! IF YOU ENCOUNTER ANY BUG OR CRASH PLEASE CREATE AN ISSUE ON GITHUB OR REPORT IT TO THE FORUM TOPIC ON [CEMETECH](https://ceme.tech/t21598/).**

## Installation

*Note, binaries aren't included in the repo so ya gonna have to build it yourself :p ~ See the 'Building' section for instructions*

Transfer `NutShell-Installer/bin/NUTSHELL.8xp` and the appvar(s) named like `bin/NutShel.n.8xv` to your calculator, then run `prgmNUTSHELL`. NutShell is now installed in the `[Apps]` menu!

## Controls

A lot of these keybinds are temporary and may change later.

|     Key     |        Action         |
| ----------- | --------------------- |
| Arrow keys  | Move mouse cursor
| 2nd / enter | Left-click mouse cursor
| Alpha / (-) | Right-click mouse cursor
| clear       | Close selected window
| window      | Wallpaper selection menu
| graph       | Quit shell

## Wallpapers

In the base directory of the repo, there are two utilities (run them from the base directory):
* `convertwallpaper.sh dir/to/image.png VARNAME` : This converts a single wallpaper, it takes the image you give it and generates the wallpaper appvar with the name specified and outputs into the directory `wallpapers/converted_appvars/`. MAKE SURE THE IMAGE IS AT A RESOLUTION OF 320x240.
* `convertallwallpapers.lua` : This is a Lua script that converts all wallpapers in the respective directory.

## Building

1. Clone with `git clone --recurse-submodules https://github.com/MostafaMortada/NutShell`
2. `cd NutShell`

**Make sure to have the latest CE C toolchain (and Lua, optionally, for step 3, and to use the other random utilities in the repo) installed on your system.**

*The following step is optional, unless you've modified the scripts in `src/pista/`. Otherwise, the needed assets are pre-compiled.*
*Also, for this command specifically, Windows is unsupported at the moment as the `tokenizepistachios.lua` file depends on the `ls` shell command.*

3. `make pista`

*The following steps are mandatory:*

4. `make gfx`
5. `make installer` *(see section below about build flags)*

Compiled appvars are in `bin/`, installer is in `NutShell-Installer/bin/`.

### Build Flags

Append these to `make installer` to build with the flags.

`BFLAG_TRANSLUCENT_TASKBAR=1` : Makes the taskbar translucent.

----------

## Licensing

(c) Copyright 2026 StephenM

All code in this project belongs to StephenM under the GNU GPL v3 License unless stated otherwise.

The code in the NutShell installer is taken from https://github.com/CE-Programming/app_tools which permits copying the sources.

The sample wallpapers provided in this repository belong to their respective authors and artists and I am in no way claiming ownership over them. If any of the artists want me to remove their wallpaper, I will gladly do so.

Some of the icons in this repository were drawn by me based on the Papirus Icon Theme, which are distributed under the GNU GPL v3 license.
