#!/usr/bin/lua

local tokens = require("PistaScript.src.tokens")
local vars = {A = 0, RX = 1, RY = 2, RW = 3, RH = 4}
local sections = {}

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
			inquote = not inquote
		else
			out[o] = out[o] .. str:sub(i, i)
		end
	end
	return out
end

local filename = arg[1]

if filename == "-h" or filename == "--help" then
	io.stderr:write("PistaScript tokenizer by StephenM\nUnnamed beta version\nproper help text coming soon\n")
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

plaintext = plaintext:gsub("#[^\r\n]*", "") -- Removes comments

local tbl = split(plaintext .. " EOF")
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
	if tbl[i] == "LOADNUM" or tbl[i] == "DECLARE" then
		if type(tbl[i+1]) == "string" and tokens[tbl[i+1]] == nil and vars[tbl[i+1]] == nil then
			local max = 0
			for k, v in pairs(vars) do
				if v > max then
					max = v
				end
			end
			vars[tbl[i+1]] = max + 1
		end
	end
	if tbl[i] == "SECTION" then
		if type(tbl[i+1]) == "string" and tokens[tbl[i+1]] == nil and sections[tbl[i+1]] == nil then
			local max = 0
			for k, v in pairs(sections) do
				if v > max then
					max = v
				end
			end
			sections[tbl[i+1]] = max + 1
		end
	end

	i = i + 1
	--io.stderr:write(tbl[i] or "nil", "\n")
end

i = 1
while i <= #tbl do
	if tbl[i] == "SETWINDOWDIM" then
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

	tbl[i] = tokens[tbl[i]] or vars[tbl[i]] or sections[tbl[i]] or tbl[i]
	i = i + 1
	--io.stderr:write(tbl[i] or "nil", "\n")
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
