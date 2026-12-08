#!/usr/bin/lua

function split(str)
	local out = {}
	if not str or str == "" then return {} end
	local o = 1
	local inquote = false
	for i = 1, #str do
		out[o] = out[o] or ""
		if not inquote and (str:sub(i, i) == " " or str:sub(i, i) == "\n" or str:sub(i, i) == "\t") then
			if out[o] ~= "" then o = o + 1 end
		elseif str:sub(i, i) == "\"" then
			if not inquote then out[o] = out[o] .. 'STR::' end
			--out[o] = out[o] .. '"'
			inquote = not inquote
			--if not inquote then o = o + 1 end
		else
			out[o] = out[o] .. str:sub(i, i)
		end
	end
	return out
end

local filename = arg[1]

if filename == "-h" or filename == "--help" then
	io.stderr:write("PistaScript compiler by StephenM\nUnnamed beta version\nproper help text coming soon\n")
	os.exit(0)
end

if #arg == 0 then
	io.stderr:write("No input files\nUse -h option for help.\n")
	os.exit(1)
end

local handle = io.open(filename)
if not handle then
	io.stderr:write("ERROR: Unable to access file '" .. filename .. "'.\n")
	os.exit(1)
end
local plaintext = handle:read("a")
handle:close()

local tokens = {
	["END"] = 0xFF,
	["SETWINDOWDIM"] = 1,
	["ICON"] = 2,
	["TEXT"] = 3,
	["ENDTEXT"] = 4,
	["BOLD"] = 5,
	["ITAL"] = 6,
	["ULINE"] = 7,
	["BACKSPACE"] = 8,
	["TAB"] = 9,
	["BR"] = 10,
	["CURSOR"] = 11,
	["BOUNDBOX"] = 12,
	["SPRITE"] = 13,
	["SETVAR"] = 14,
	["BUTTON"] = 15,
	["ENDBUTTON"] = 16,
	["DRAWBUTTON"] = 17,
	["MAIN"] = 18,
	["SETWINDOWTITLE"] = 19,
	["CENTERWINDOW"] = 20,
	["IF"] = 21,
	["ENDIF"] = 22,
	["GOSECTION"] = 23,
	["SECTION"] = 24,
}

local tbl = split(plaintext)
--tbl[#tbl+1] = 0
--tbl[#tbl+2] = 0
--tbl[#tbl+3] = 0
local i = 1
while i <= #tbl do
	if type(tbl[i]) == "string" then
		if tbl[i]:sub(1, 5) ~= "STR::" then
			tbl[i] = tonumber(tbl[i]) or tbl[i]:upper()
		end
	end
	i = i + 1
end

i = 1
while i <= #tbl do
	--if type(tbl[i]) ~= "string" then
		if tbl[i] == "CURSOR" or tbl[i] == "DRAWBUTTON" or tbl[i] == "SETWINDOWDIM" then
			--if tbl[i + 1] < 256 then
			--	table.insert(tbl, i + 1, 0)
			--else
				local t = tbl[i + 1]
				tbl[i + 1] = math.floor(t / 256)
				table.insert(tbl, i + 1, t % 256)
			--end
		end
		if tbl[i] == "BOUNDBOX" or tbl[i] == "BUTTON" then
			--if tbl[i + 3] < 256 then
			--	table.insert(tbl, i + 3, 0)
			--else
			do
				local t = tbl[i + 3]
				tbl[i + 3] = math.floor(t / 256)
				table.insert(tbl, i + 3, t % 256)
			end
			--if tbl[i + 1] < 256 then
			--	table.insert(tbl, i + 1, 0)
			--else
			do
				local t = tbl[i + 1]
				tbl[i + 1] = math.floor(t / 256)
				table.insert(tbl, i + 1, t % 256)
			end
		end

		tbl[i] = tokens[tbl[i]] or tbl[i]
	--end
	i = i + 1
end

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
--print(table.concat(tbl, " "))

for i = 1, #tbl do
	--io.stderr:write(i .. " : ")
	if type(tbl[i]) == "string" then
		--io.stderr:write(tbl[i],  "\n")
		io.write(tbl[i]:sub(6, #tbl[i]))
	else
		--io.stderr:write(tbl[i], "\n")
		io.write(string.char(tbl[i]))
	end
end
