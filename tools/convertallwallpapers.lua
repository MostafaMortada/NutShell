#!/usr/bin/lua

-- This script converts all wallpapers in `wallpapers/`.

is_win = package.config:sub(1, 1) == "\\"

if is_win then
	io.stderr:write("ERROR: It seems you are running this script on a Windows/DOS-like system.\nPlease use WSL, Linux or any standard POSIX environment to run this script.\n")
	os.exit(1)
end

local h = io.popen("ls wallpapers/*.png"))

os.execute(is_win and "mkdir -p wallpapers/converted_appvars")
for name in h:lines() do
	local plain = name:match("([^/\\]+)$"):match("(.+)%..+$") or name:match("([^/\\]+)$")
	io.write(name .. " -> " .. plain .. ".8xv\n") io.flush()
	os.execute("sh tools/convertwallpaper.sh " .. name .. " " .. plain)
end

h:close()
