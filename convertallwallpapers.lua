#!/usr/bin/lua

-- This script converts all wallpapers in `wallpapers/`.

is_win = package.config:sub(1, 1) == "\\"

local h = io.popen((is_win and "dir /b wallpapers\\*.png" or "ls wallpapers/*.png"))

os.execute(is_win and "mkdir wallpapers\\converted_appvars 2>nul" or "mkdir -p wallpapers/converted_appvars")
for name in h:lines() do
	local plain = name:match("([^/\\]+)$"):match("(.+)%..+$") or name:match("([^/\\]+)$")
	io.write(name .. " -> " .. plain .. ".8xv\n") io.flush()
	os.execute("sh convertwallpaper.sh " .. name .. " " .. plain)
end

h:close()
