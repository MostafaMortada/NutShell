# PistaScript

## What is this?

PistaScript is a small programming langauge made to be able to easily define how windows look in NutShell.

## Program

A PistaScript program (aka a Pistachio) executes every time its window is updated.
It is divided into "sections" that specify *where* to start executing from. Naturally, on first run, that starting position is 0.

You can do whatever you want with whitespace. Keyworks are also case insensitive. (`text`, `TEXT`, `Text`, `tExT` are all identical.)

## Example code

```
Section 0
	SetWindowTitle "Welcome!" 0
	SetWindowDim 270 56
	CenterWindow

Section 1
	Icon 1
	Text "This is " 0
	Bold Text "NutShell." 0
	Icon 4
	Icon 5
	Icon 6
	uline Text "Some underlining?" 0

End
```

The program starts by setting the title, dimensions, and position. Then it encounters `Section 1`, it sets the starting execution position for next frame to it, and continues executing normally. Then, it terminates when it gets to `End`. On all consequent window updates, it starts at `Section 1` and executes from there.

## Tokens

| Command | Description |
| - | - |
`Text "String" 0` | Draws text at the cursor. Do not forget the 0, you gotta manually terminate the string!
`SetWindowTitle "String" 0` | Obvious. Same comment about the string as before.
`SetWindowDim WIDTH HEIGHT` | Obvious.
`CenterWindow` | Positions the window to be in the center of the screen.
`WindowToMouse` | Positions the upper-left corner of the window to be at the cursor.
`CloseWindow`  | Obvious.
`CloseIfUnfocused` | If window isn't focused/selected and it encounters this command, the window is closed. This is useful for stuff like right-click menus or pop-ups.
`SetWindowOption OPTION VALUE` | OPTION can be `Bordered`, `Fullscreen`, `Resizable`, and `Active`. VALUE can be `Yes`/`True` or `No`/`False`. (Note: `SetWindowOption Active No` is identical to CloseWindow)
`Icon NUM` | Draws an icon with the respective ID at the cursor position. do not use number 0.
