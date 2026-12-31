#!/usr/bin/lua

local errors = {
	nogivenfile = "No input files\nUse -h option for help.\n",
	fileaccess = "Unable to access file '%s'.\n",
	argumenterror = "%s:%d: Using %s '%s' in place of argument\n",
}

local tokens = require("PistaScript.src.tokens")
local vars, nextvarid = {A = 0, RX = 1, RY = 2, RW = 3, RH = 4}, 5
local sections, nextsecid = {}, 0

function split(str)
	local linen = {} -- line number of each token
	local l = 1
	local out = {}
	if not str or str == "" then return {} end
	local o = 1
	local inquote = false
	for i = 1, #str do
		out[o] = out[o] or ""
		if str:sub(i, i) == "\n" then linen[o] = l l = l + 1 end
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

local filename = arg[1]

if filename == "-h" or filename == "--help" then
	io.stderr:write("PistaScript tokenizer by StephenM\nUnnamed beta version\nproper help text coming soon\n")
	os.exit(0)
end

if #arg == 0 then
	io.stderr:write(errors.nogivenfile)
	os.exit(1)
end

io.stderr:write("Preparing to tokenize file '", filename, "'...\n")

local handle = io.open(filename)
if not handle then
	io.stderr:write(string.format(errors.fileaccess, filename))
	os.exit(1)
end
local plaintext = handle:read("a")
handle:close()

io.stderr:write("\tAbout to strip comments... ")
plaintext = plaintext:gsub("#[^\r\n]*", "") -- Removes comments
io.stderr:write("Done\n")

io.stderr:write("\tAbout to start lexing... ")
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
io.stderr:write("Done\n")

io.stderr:write("\tCreating symbol table for variables and sections... ")
i = 1
while i <= #tbl do
	if tbl[i] == "LOADNUM" or tbl[i] == "DECLARE" then
		if type(tbl[i+1]) == "string" and tokens.cmd[tbl[i+1]] == nil and vars[tbl[i+1]] == nil then
			vars[tbl[i+1]] = nextvarid
			nextvarid = nextvarid + 1
		end
	end
	if tbl[i] == "SECTION" then
		if type(tbl[i+1]) == "string" and tokens[tbl[i+1]] == nil and sections[tbl[i+1]] == nil then
			sections[tbl[i+1]] = nextsecid
			nextsecid = nextsecid + 1
		end
	end

	i = i + 1
end
io.stderr:write("Done\n")

io.stderr:write("\tReplacing textual tokens with numerical IDs... ")
i = 1
while i <= #tbl do
	if tbl[i] == "SETWINDOWDIM" then
		if tokens[tbl[i+1]] then
			io.stderr:write(string.format(errors.argumenterror, filename, linen[i+1], "reserved keyword", tokens[tbl[i+1]]))
		end
		local t = tbl[i + 1]
		tbl[i + 1] = math.floor(t / 256)
		table.insert(tbl, i + 1, t % 256)
	end
	if tbl[i] == "LOADNUM" or tbl[i] == "DECLARE" then
		local t = tbl[i + 2]
		tbl[i + 2] = math.floor(t / 256)
		table.insert(tbl, i + 2, t % 256)
	end

	if tbl[i] == "EOF" then
		table.insert(tbl, i+1, 255)
		table.insert(tbl, i+1, 255)
		table.insert(tbl, i+1, 255)
	end

	tbl[i] = tokens.cmd[tbl[i]] or tokens.args[tbl[i]] or tokens.const[tbl[i]] or vars[tbl[i]] or sections[tbl[i]] or tbl[i]
	i = i + 1
	--io.stderr:write(tbl[i] or "nil", "\n")
end
io.stderr:write("Done\n")

io.stderr:write("\tMaking sure of output... ")
for i = 1, #tbl do
	if type(tbl[i]) == "number" then
		local t = tbl[i]
		if type(t) ~= "string" then
			if t > 255 then
				io.stderr:write("ERROR: encountered number > 255 : " .. t .. "\n")
				os.exit(1)
			end
			if t < 0 then
				io.stderr:write("ERROR: encountered number < 0 : " .. t .. "\n")
				os.exit(1)
			end
			if math.floor(t) ~= t then
				io.stderr:write("ERROR: encountered decimal number : " .. t .. "\n")
				os.exit(1)
			end
		else
			io.stderr:write("ERROR: invalid keyword '" .. t .. "'\n")
			os.exit(1)
		end
	end
end
io.stderr:write("Done\n")

io.stderr:write("\tWriting output... ")

for i = 1, #tbl do
	if type(tbl[i]) == "string" then
		io.write(tbl[i]:sub(6, #tbl[i]))
	else
		io.write(string.char(tbl[i]))
	end
end
io.stderr:write("Done\n")

io.stderr:write("\tDone!\n")
