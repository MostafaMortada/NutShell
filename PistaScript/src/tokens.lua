-- PistaScript token table

local u8, u16, var, sec, cst = 0, 1, 2, 3, 4

return {
	cmd = {
		-- Commands
		END						= {0xFF},					-- No args
		SETWINDOWDIM			= {1, u16, u8},				-- uint16 width, uint8 height
		ICON					= {2, u8},					-- uint8 index
		TEXT					= {3},						-- "string" null
															-- ID 4 is an open slot
		BOLD					= {5},						-- No args
		ITAL					= {6},						-- No args
		ULINE					= {7},						-- No args
		BACKSPACE				= {8},						-- Does nothing
		TAB						= {9},						-- No args
		BR						= {10},						-- No args
		CURSOR					= {11},						-- No args
		BOUNDBOX				= {12},						-- No args - uses the values in RX, RY, RW, RH
		LOADNUM					= {13, var, u16},			-- uint8 varindex, uint16 value
		DECLARE					= {13, var, u8},			-- Same as loadu8, just there for prettiness
		COPY					= {14, var, var},			-- uint8 destvar, uint8 srcvar
		BUTTON					= {15},						-- No args - uses the values in RX, RY, RW, RH
		ENDBUTTON				= {16},						-- No args (this terminates BUTTON)
		DRAWBUTTON				= {17},						-- No args - uses the values in RX, RY, RW, RH
		DRAWRECTANGLE			= {17},						-- Identical to DRAWBUTTON
		SETEXECUTIONPOINT		= {18},						-- No args
		SETWINDOWTITLE			= {19},						-- "string" NULL	*don't use a string longer than 32 characters, including the NULL
		CENTERWINDOW			= {20},						-- No args
		IF						= {21, var, cst, var},		-- uint8 var1, uint8 CONDITION, uint8 var2		*see tokens relating to IF below
		ENDIF					= {22},						-- No args (this terminates IF)
		GOSECTION				= {23, sec},				-- uint8 n
		SECTION					= {24, sec},				-- uint8 n
		SETWINDOWOPTION			= {25, cst, u8},			-- uint8 option, uint8 bool
		CLOSEIFUNFOCUSED		= {26},						-- No args
		CLOSEWINDOW				= {27},						-- No args
		WINDOWTOMOUSE			= {28},						-- No args
		GETATTRIBUTE			= {29, cst, var},			-- uint8 attribute, uint8 destvar
		ADD						= {30, var, var, cst},		-- uint8 var1, uint8 var2, uint8 addcarry
		SUB						= {31, var, var, cst},		-- uint8 var1, uint8 var2, uint8 subcarry
															-- 32 is space character
		REQUESTFULLREDRAW		= {130},
		CREATESUBWINDOW			= {131, sec},				-- uint8 section
		EOF						= {0xFF},					-- EOF is 4 END commands in a row, it exists purely as a marker for GOSECTION to stop searching
	},

	args = {

		-- Options for IF
		EQUALS = 1,
		["="] = 1,
		GREATERTHAN = 2,
		[">"] = 2,
		GREATERTHANEQUALS = 3,
		[">="] = 3,
		LESSTHAN = 4,
		["<"] = 4,
		LESSTHANEQUALS = 5,
		["<="] = 5,
		NOTEQUALS = 6,
		["!="] = 6,
		["~="] = 6,

		-- Options for ADD and SUB
		NOCARRY = 0,
		CARRY = 1,

		-- SETWINDOWOPTION options (and for GETATTRIBUTE too)
		BORDERED     = 1,
		FULLSCREEN   = 2,
		RESIZABLE    = 3,
		ACTIVE       = 4,
		WINDOWX      = 5,
		WINDOWY      = 6, -- Heh, it's my Jarona
		WINDOWWIDTH  = 7,
		WINDOWHEIGHT = 8,

		-- BOUNDBOX options
		FULL = 0,
		XMIN = 1,
		XMAX = 2,
		YMIN = 3,
		YMAX = 4,
	},


--		-- special variable indices
--		A = 0, -- Temporary storage
--		RX = 1,
--		RY = 2,
--		RW = 3,
--		RH = 4,

	const = {
		NULL = 0,

		-- Booleans
		FALSE = 0,
		TRUE = 1,
		NO = 0,
		YES = 1,

		-- TI-OS colors
		BLUE     = 10,
		RED      = 11,
		BLACK    = 12,
		MAGENTA  = 13,
		GREEN    = 14,
		ORANGE   = 15,
		BROWN    = 16,
		NAVY     = 17,
		LTBLUE   = 18,
		YELLOW   = 19,
		WHITE    = 20,
		LTGRAY   = 21,
		MEDGRAY  = 22,
		GRAY     = 23,
		DARKGRAY = 24,

		-- Icon indices! PLEASE KEEP THIS SYNCED WITH THE icons[] ARRAY IN src/window.c
		ICO_INFO        = 1,
		ICO_WARN        = 2,
		ICO_FOLDER      = 3,
		ICO_FILE        = 4,
		ICO_FILE_BASIC  = 5,
		ICO_FILE_C      = 6,
		ICO_FILE_BIN    = 7,
		ICO_FILE_ICEBIN = 8,
		ICO_FILE_ICESRC = 9,
		ICO_FILE_VBS    = 10,
		ICO_FILE_PY     = 11,
		ICO_FILE_MID    = 12,
		ICO_FILE_ZIP    = 13,
	}
}
