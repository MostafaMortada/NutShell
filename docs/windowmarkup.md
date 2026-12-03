# Unnamed Markup Language

| Byte | Function |
| ---- | -------- |
| 0x00 | Data section terminator
| 0x01 | Display icon. Uses the next byte for which icon to display.
| 0x02 | Clear all text style effects.
| 0x03 | Toggle bold
| 0x04 | Toggle italics
| 0x05 | Toggle underline
| 0x06 | Button start, next byte is target
| 0x07 | Button terminator
| 0x08 | -
| 0x09 | \t
| 0x0A | \n
| 0x0B | Button start, next byte is command
| 0x0C | Set Cursor location. Next 6 bytes for cursor X and Y relative to top-left corner
| 20-7F | Print character
| 0x80 | Call shell function. Uses next byte.
| 0x81 | Draw file explorer. 
