#!/usr/bin/lua

--if tonumber(_VERSION:match("%s(.+)$")) <

local f = string.format

function msg_done()
	io.stderr:write("\27[2G\27[0;1;32m✓\27[0m\n")
end

local errors = {
	nocliargs     = "\27[0;31mE: No arguments were provided\27[0m\nUse -h option for help.\n",
	nogivenfile   = "\27[0;31mE: No input file was provided\27[0m\nUse -h option for help.\n",
	nooutputfile  = "\27[0;31mE: No output file was provided\27[0m\nUse -h option for help.\n",
	fileaccess    = "\27[0;31mE: Unable to access file '%s'.\27[0m\n",
	argumenterror = "\27[0;31mE: %s:%d: Invalid argument #%d '%s' to command '%s'\27[0m\n",
	commanderror  = "\27[0;31mE: %s:%d: Unknown command '%s'\27[0m\n",
	numbererror   = "\27[0;31mE: %s:%d: Numerical value is outside of supported range\27[0m\n", -- No number given here because 16 bit numbers are split into two items
}

local tokens = require("PistaScript.src.tokens")
local vars, nextvarid = {A = 0, RX = 1, RY = 2, RW = 3, RH = 4}, 5
local sections, nextsecid = {}, 0

function split(str)
	str = str:gsub("\r", "")
	local linen = {} -- line number of each token
	local l = 1
	local out = {}
	if not str or str == "" then return {}, {} end
	local o = 1
	local inquote = false
	for i = 1, #str do
		out[o] = out[o] or ""
		linen[o] = l
		if str:sub(i, i) == "\n" then l = l + 1 end
		if not inquote and (str:sub(i, i) == " " or str:sub(i, i) == "\n" or str:sub(i, i) == "\t") then
			if out[o] ~= "" then o = o + 1 end
		elseif str:sub(i, i) == "\"" then
			if not inquote then out[o] = out[o] .. 'STR::' end
			inquote = not inquote
		else
			out[o] = out[o] .. str:sub(i, i)
		end
	end
	return out, linen
end

if #arg == 0 then
	io.stderr:write(errors.nocliargs)
	os.exit(0)
end

if arg[1] == "-h" or arg[1] == "--help" then
	io.stderr:write("Usage: tokenizer.lua [options] input_file output_file\nproper help text coming soon\n")
	os.exit(0)
end

if arg[1] == "-v" or arg[1] == "--version" then
	io.stderr:write("PistaScript tokenizer unnamed beta version\n")
	os.exit(0)
end

local i = 0
repeat
	i = i + 1
until arg[i] == "-" or (arg[i] or ""):sub(1,1) ~= "-"

local filename = arg[i]
local outname = arg[i + 1]

if not filename then
	io.stderr:write(errors.nogivenfile)
	os.exit(1)
end

if not outname then
	io.stderr:write(errors.nooutputfile)
	os.exit(1)
end

local plaintext = ""

if filename == "-" then
	local ln, maxln = 1, 1
	local t = {}
	io.stderr:write("Enter empty line to end input.\n")
	while true do
		io.stderr:write(ln, " ")
		local inp = io.read():gsub("\r$", "")
		if inp == "" then break end
		plaintext = plaintext .. inp .. "\n"
		ln = ln + 1
	end
	filename = "stdin"
else
	io.stderr:write("Preparing to tokenize file '", filename, "'...\n")

	local handle = io.open(filename)
	if not handle then
		io.stderr:write(f(errors.fileaccess, filename))
		os.exit(1)
	end
	plaintext = handle:read("*a")
	handle:close()

end

io.stderr:write("[ ] About to strip comments... ")
plaintext = plaintext:gsub("#[^\r\n]*", "") -- Removes comments
msg_done()

io.stderr:write("[ ] About to start lexing... ")
local tbl, linen = split(plaintext .. " EOF")
local i = 1
while i <= #tbl do
	if type(tbl[i]) == "string" then
		if tbl[i]:sub(1, 5) ~= "STR::" then
			tbl[i] = tonumber(tbl[i]) or tbl[i]:upper()
		end
	end
	i = i + 1
end
msg_done()

io.stderr:write("[ ] Creating symbol table for variables and sections... ")
i = 1
while i <= #tbl do
	if tbl[i] == "LOADNUM" or tbl[i] == "DECLARE" then
		if type(tbl[i+1]) == "string" and tokens.cmd[tbl[i+1]] == nil and tokens.args[tbl[i+1]] == nil and tokens.const[tbl[i+1]] == nil and vars[tbl[i+1]] == nil then
			vars[tbl[i+1]] = nextvarid
			nextvarid = nextvarid + 1
		end
	end
	if tbl[i] == "SECTION" then
		if type(tbl[i+1]) == "string" and tokens.cmd[tbl[i+1]] == nil and tokens.args[tbl[i+1]] == nil and tokens.const[tbl[i+1]] == nil and sections[tbl[i+1]] == nil then
			sections[tbl[i+1]] = nextsecid
			nextsecid = nextsecid + 1
		end
	end

	i = i + 1
end
msg_done()

io.stderr:write("[ ] Validating syntax... ")
i = 1
local synerror = false
while i <= #tbl do
	local tc = tokens.cmd[tbl[i]]
	if tc then
		if tbl[i] == "TEXT" or tbl[i] == "SETWINDOWTITLE" then
			repeat
				i = i + 1
			until tbl[i] == 0 or tbl[i] == "NULL"
		else
			local tu8, tu16, tvar, tsec, tcst = 0, 1, 2, 3, 4
			for o = 2, #tc do
				local ar = tbl[i+o-1]
				if
					((tc[o] == tu8 or tc[o] == tu16) and not (type(ar) == "number" or tokens.const[ar])) or
					(tc[o] == tvar and not vars[ar]) or
					(tc[o] == tsec and not sections[ar]) or
					(tc[o] == tcst and not tokens.args[ar])
				then
					io.stderr:write(synerror and "" or "\n", f(errors.argumenterror, filename, linen[i], o-1, ar, tbl[i]))
					synerror = true
				end
			end
		end
	else
		io.stderr:write(synerror and "" or "\n", f(errors.commanderror, filename, linen[i], tbl[i]))
		synerror = true
	end

	i = i + #(tc or {1})
end
if synerror then os.exit(1) end
msg_done()

io.stderr:write("[ ] Replacing textual tokens with numerical IDs... ")
i = 1
while i <= #tbl do
	if tbl[i] == "SETWINDOWDIM" then
		local t = tbl[i + 1]
		tbl[i + 1] = math.floor(t / 256)
		table.insert(tbl, i + 1, t % 256)
		table.insert(linen, i+1, linen[i+1])
	end
	if tbl[i] == "LOADNUM" or tbl[i] == "DECLARE" then
		local t = tbl[i + 2]
		tbl[i + 2] = math.floor(t / 256)
		table.insert(tbl, i + 2, t % 256)
		table.insert(linen, i+2, linen[i+2])
	end

	if tbl[i] == "EOF" then
		table.insert(tbl, i+1, 255)
		table.insert(tbl, i+1, 255)
		table.insert(tbl, i+1, 255)
		table.insert(linen, i+1, linen[i])
		table.insert(linen, i+1, linen[i])
		table.insert(linen, i+1, linen[i])
	end

	tbl[i] =
		(tokens.cmd[tbl[i]] or {})[1] or
		tokens.args[tbl[i]] or
		tokens.const[tbl[i]] or
		vars[tbl[i]] or
		sections[tbl[i]] or
		tbl[i]

	i = i + 1
end
msg_done()

io.stderr:write("[ ] Validating numerical constants... ")
synerror = false
for i = 1, #tbl do
	if type(tbl[i]) == "number" then
		local t = tbl[i]
		if t > 255 or t < 0 or math.floor(t) ~= t then
			io.stderr:write(synerror and "" or "\n", f(errors.numbererror, filename, linen[i]))
			synerror = true
		end
	end
end
if synerror then os.exit(1) end
msg_done()

io.stderr:write("[ ] Writing output... ")

local h_out
if outname ~= "-" then
	h_out = io.open(outname, "wb")
	if not h_out then
		io.stderr:write(f(errors.fileaccess, outname))
		os.exit(1)
	end
	io.output(h_out)
end

for i = 1, #tbl do
	if type(tbl[i]) == "string" then
		io.write(tbl[i]:sub(6, #tbl[i]))
	else
		io.write(string.char(tbl[i]))
	end
end

if h_out then
	h_out:close()
end

msg_done()

io.stderr:write("    Done!\n")
