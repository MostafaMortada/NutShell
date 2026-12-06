# NutShell

Window-based TI-84 Plus CE shell

Will add more details later, this readme is very rushed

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
