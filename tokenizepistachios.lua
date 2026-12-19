#!/usr/bin/lua

-- This script compiles all PistaScript files in `src/pista/`.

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

local h = io.popen("ls src/pista/*.pista")
local filelist = split(h:read("a"), "\n")
h:close()

os.execute("mkdir -p src/pista/bin/ src/pista/include/")
local head = io.open("src/pista/include/scripts.h", "w")
head:write("#ifndef SCRIPTS_H\n#define SCRIPTS_H\n\n")
for i = 1, #filelist do
	local binname = filelist[i]:gsub("src/pista/", "src/pista/bin/"):gsub("%.pista", ".bin")
	local cname = filelist[i]:gsub("src/pista/", "src/pista/include/"):gsub("%.pista", ".c")
	local plain = filelist[i]:match("([^/\\]+)$"):match("(.+)%..+$") or filelist[i]:match("([^/\\]+)$")
	os.execute("lua PistaScript/src/pistascript.lua " .. filelist[i] .. " > " .. binname)
	os.execute(string.format("convbin -i %s -o %s -j bin -k c -n ps_script_%s", binname, cname, plain))
	local h = io.open(cname, "r")
	local d = h:read("a")
	h:close()
	d = "#include \"scripts.h\"\n\n" .. d
	h = io.open(cname, "w")
	h:write(d)
	h:close()
	head:write("extern unsigned char ps_script_" .. plain .. "[];\n")
end

head:write("\n#endif\n")
head:close()
