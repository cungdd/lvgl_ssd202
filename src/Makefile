# Makefile for LVGL Application
# This Makefile builds the LVGL application with all necessary components

# Default target
all: lvgl_03

# Compiler and flags
# Use cross-compiler for OpenWrt builds, fallback to gcc for local builds
ifeq ($(OPENWRT_BUILD),1)
    # CC should be set by the calling Makefile
    ifndef CC
        $(error CC not set for OpenWrt build)
    endif
else
    CC ?= gcc
endif

CFLAGS += -std=c99 -Wall -Wextra -O2 -g
CFLAGS += -DLV_CONF_INCLUDE_SIMPLE
CFLAGS += -I. -Ilvgl/src -Ilv_drivers
CFLAGS += -DLV_COLOR_DEPTH=32
CFLAGS += -DLV_USE_LOG=0

# OpenWrt specific flags
ifdef OPENWRT_BUILD
CFLAGS += -DLV_USE_FBDEV=1 -DLV_USE_EVDEV=1
CFLAGS += -DLV_USE_SDL=0
endif

# Linker flags
LDFLAGS += -lpthread

# Source files
LVGL_SRCS = $(shell find lvgl/src -name "*.c" -not -path "*/examples/*" -not -path "*/demos/*")
UI_SRCS = $(shell find ui -name "*.c" 2>/dev/null || true)
MAIN_SRCS = main.c

# Note: lv_drivers is not compatible with LVGL 9.x
# We'll implement framebuffer support directly in main.c

# All source files
ALL_SRCS = $(MAIN_SRCS) $(LVGL_SRCS) $(UI_SRCS)

# Object files
OBJS = $(ALL_SRCS:.c=.o)

# Main target
lvgl_03: $(OBJS)
	@echo "Linking with $(CC)"
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compile source files
%.o: %.c
	@echo "Compiling $< with $(CC)"
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target
clean:
	rm -f $(OBJS) lvgl_03

# Install target (for OpenWrt)
install: lvgl_03
	# This will be called by the main Makefile

# Phony targets
.PHONY: all clean install

# Dependencies
main.o: main.c lvgl/lvgl.h ui/ui.h
ui/ui.o: ui/ui.h
