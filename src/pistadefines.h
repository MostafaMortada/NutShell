/* pistadefines.h */

// PistaScript tokens

#ifndef PISTADEFINES_H
#define PISTADEFINES_H

/* COMMANDS */
#define PS_SETWINDOWDIM    1
#define PS_ICON            2
#define PS_TEXT            3
#define PS_BOLD            5
#define PS_ITAL            6
#define PS_ULINE           7
#define PS_BR              10
#define PS_CURSOR          11
#define PS_BOUNDBOX        12
#define PS_BUTTON          15
#define PS_ENDBUTTON       16
#define PS_DRAWBUTTON      17
#define PS_DRAWRECTANGLE   17 // Yes these two are identical
#define PS_MAIN            18
#define PS_SETWINDOWTITLE  19
#define PS_CENTERWINDOW    20
#define PS_IF              21
#define PS_ENDIF           22
#define PS_GOSECTION       23
#define PS_SECTION         24
#define PS_SETWINDOWOPTION 25
#define PS_CLOSEIFUNFOCUSED 26
#define PS_CLOSEWINDOW     27
#define PS_WINDOWTOMOUSE   28
#define PS_END             255

/* ARGUMENTS FOR PS_SETWINDOWOPTION */
#define PS_BORDERED        0
#define PS_FULLSCREEN      1
#define PS_RESIZABLE       2
#define PS_ACTIVE          3

/* BOOLEANS */
#define PS_FALSE           0
#define PS_TRUE            1
#define PS_NO              0
#define PS_YES             1

#endif
