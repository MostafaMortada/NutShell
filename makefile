NAME = NutShell
ICON = icon.png
APPVAR_PREFIX = NutShel
APPLICATION = YES
APPLICATION_DESCRIPTION = "(C)  2026  StephenM"
COMPRESSED = YES
ARCHIVED = YES
CFLAGS = -Wall -Wextra -Oz
CXXFLAGS = -Wall -Wextra -Oz
LTO = YES
PREFER_OS_LIBC = YES
MAKE_GFX = cd $(GFXDIR) && mkdir include -p && $(CONVIMG)
EXTRA_CLEAN = rm -rf src/gfx/include src/gfx/convimg.yaml.lst src/pista/tokenized src/pista/bin

BFLAG_TRANSLUCENT_TASKBAR ?= 0

ifeq ($(BFLAG_TRANSLUCENT_TASKBAR),1)
	CFLAGS += -DBFLAG_TRANSLUCENT_TASKBAR
endif

include $(shell cedev-config --makefile)

pista:
	@lua tools/tokenizepistachios.lua

# stole this from ceashell makefile lmao
installer:
	@make
	@make -C NutShell-Installer
	@convbin --iformat 8ek --input bin/$(NAME).8ek --oformat 8xv-split --maxvarsize 65200 --output bin/$(APPVAR_PREFIX).8xv --name $(APPVAR_PREFIX)

all:
	@make pista
	@make gfx
	@make installer
