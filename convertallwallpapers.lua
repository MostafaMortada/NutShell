#!/usr/bin/lua

-- This script converts all wallpapers in `wallpapers/`.

function split(inputstr, sep) -- thanks stackoverflow
	if sep == nil then
		sep = "%s"
	end
	local t = {}
	for str in string.gmatch(inputstr, "([^"..sep.."]+)") do
		table.insert(t, str)
	end
	return t
end

local h = io.popen("ls wallpapers/*.png")
local filelist = split(h:read("a"), "\n")
h:close()

os.execute("mkdir -p wallpapers/converted_appvars/")
for i = 1, #filelist do
	local plain = filelist[i]:match("([^/\\]+)$"):match("(.+)%..+$") or filelist[i]:match("([^/\\]+)$")
	print(filelist[i], plain)
	os.execute("sh convertwallpaper.sh " .. filelist[i] .. " " .. plain:upper())
end
