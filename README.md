# NutShell

This is NutShell, a window-based shell for the TI-84 Plus CE calculator!

## Installation

Transfer `NUTSHELL.8xp` and the appvar(s) named like `NutShel.n.8xv` to your calculator, then run `prgmNUTSHELL`. NutShell is now installed in the `[Apps]` menu!

## Controls

|     Key     |        Action         |
| ----------- | --------------------- |
| Arrow keys  | Move mouse cursor
| 2nd / enter | Click mouse cursor
| clear       | Close selected window
| graph       | Quit shell

## Building

1. Clone with `git clone --recurse-submodules https://github.com/MostafaMortada/NutShell`
2. Make sure to have the CE C toolchain (and Lua, optionally) installed on your system.

*The following step is optional, unless you've modified the scripts in `src/pista/`. Otherwise, the needed assets are pre-compiled.*
*Also, for this command specifically, Windows is unsupported at the moment as the `compilepistascripts.lua` file depends on the `ls` shell command.*

3. `make pista`

*The following steps are mandatory:*

4. `make gfx`
5. `make installer`

Compiled appvars are in `bin/`, installer is in `NutShell-Installer/bin/`.

----------

(c) Copyright 2026 StephenM
GNU GPL v3 License
