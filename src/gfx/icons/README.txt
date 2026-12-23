To add more icons to this directory, make sure it is prefixed with `ico_`, is in PNG format, and the name has no spaces and is entirely in lowercase.
To make an icon accessible from a Pistachio, add it to the `icons[]` array in `src/window.c`.
To be able to add an icon name to the interpreter, modify the `tokens` table in `PistaScript/src/tokens.lua` and add the filename *without* the file extension, and assign it an ID. Make sure this ID is the same as its index in the `icons[]` array.
