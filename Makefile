# ----------------------------
# Makefile Options
# ----------------------------

NAME = HOOPS
ICON = icon.png
DESCRIPTION = "Beat Bill Game"
COMPRESSED = YES
CFLAGS = -Wall -Wextra -Oz
CXXFLAGS = -Wall -Wextra -Oz

# ----------------------------
include $(shell cedev-config --makefile)
