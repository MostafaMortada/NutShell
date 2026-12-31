/* pistadefines.h */

// PistaScript tokens

#ifndef PISTADEFINES_H
#define PISTADEFINES_H

/* COMMANDS */
#define PS_END               255 // EOF is 4 END commands in a row, it exists purely as a marker for GOSECTION to stop searching
#define PS_SETWINDOWDIM      1
#define PS_ICON              2
#define PS_TEXT              3
#define PS_BOLD              5
#define PS_ITAL              6
#define PS_ULINE             7
#define PS_BACKSPACE         8
#define PS_TAB               9
#define PS_BR                10
#define PS_CURSOR            11
#define PS_BOUNDBOX          12
#define PS_LOADNUM           13
#define PS_COPY              14
#define PS_BUTTON            15
#define PS_ENDBUTTON         16
#define PS_DRAWBUTTON        17
#define PS_DRAWRECTANGLE     17 // Yes these two are identical
#define PS_SETEXECUTIONPOINT 18
#define PS_SETWINDOWTITLE    19
#define PS_CENTERWINDOW      20
#define PS_IF                21
#define PS_ENDIF             22
#define PS_GOSECTION         23
#define PS_SECTION           24
#define PS_SETWINDOWOPTION   25
#define PS_CLOSEIFUNFOCUSED  26
#define PS_CLOSEWINDOW       27
#define PS_WINDOWTOMOUSE     28
#define PS_GETATTRIBUTE      29
#define PS_ADD               30
#define PS_SUB               31
#define PS_REQUESTFULLREDRAW 130
#define PS_CREATESUBWINDOW   131

/* COMPARISON */
#define PS_CMP_EQU          1
#define PS_CMP_GR           2
#define PS_CMP_GREQU        3
#define PS_CMP_LESS         4
#define PS_CMP_LESSEQU      5
#define PS_CMP_NEQU         6

/* OPTIONS FOR ADD AND SUB */
#define PS_ARH_NOCARRY  0
#define PS_CARRY        1

/* ARGUMENTS FOR PS_SETWINDOWOPTION */
#define PS_BORDERED     1
#define PS_FULLSCREEN   2
#define PS_RESIZABLE    3
#define PS_ACTIVE       4
#define PS_WINDOWX      5
#define PS_WINDOWY      6
#define PS_WINDOWWIDTH  7
#define PS_WINDOWHEIGHT 8

/* BOOLEANS */
#define PS_FALSE           0
#define PS_TRUE            1
#define PS_NO              0
#define PS_YES             1

/* SPECIAL VARIABLE INDICES */
#define PS_VAR_A  0
#define PS_VAR_RX 1
#define PS_VAR_RY 2
#define PS_VAR_RW 3
#define PS_VAR_RH 4

#define PS_NULL 0

#endif
