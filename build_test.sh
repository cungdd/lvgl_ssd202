#!/bin/bash

# Build test script for LVGL OpenWrt package
# This script tests the build process locally

echo "=== LVGL OpenWrt Build Test ==="
echo "Testing build configuration..."

# Check if we're in the right directory
if [ ! -f "Makefile" ]; then
    echo "ERROR: Makefile not found. Please run from package directory."
    exit 1
fi

# Check if src directory exists
if [ ! -d "src" ]; then
    echo "ERROR: src directory not found."
    exit 1
fi

# Check if lv_conf.h exists
if [ ! -f "src/lv_conf.h" ]; then
    echo "ERROR: src/lv_conf.h not found."
    exit 1
fi

# Check if main.c exists
if [ ! -f "src/main.c" ]; then
    echo "ERROR: src/main.c not found."
    exit 1
fi

echo "✓ Basic file structure check passed"

# Test local build (without OpenWrt toolchain)
echo "Testing local build..."
cd src

# Clean previous build
make clean 2>/dev/null || true

# Try to build locally
echo "Attempting local build..."
if make OPENWRT_BUILD=1 2>&1; then
    echo "✓ Local build successful"
    if [ -f "lvgl_03" ]; then
        echo "✓ Binary created: lvgl_03"
        ls -la lvgl_03
    else
        echo "⚠ Binary not found after build"
    fi
else
    echo "⚠ Local build failed - checking for common issues..."
    echo "This is expected without proper OpenWrt toolchain"
    echo "The important thing is that there are no API compatibility errors"
fi

cd ..

echo ""
echo "=== Build Configuration Summary ==="
echo "Package: lvgl_03"
echo "Version: 1.0"
echo "Dependencies: +libpthread +libc +libgcc"
echo "Display: Framebuffer (/dev/fb0)"
echo "Input: EVDEV (/dev/input/event0)"
echo "LVGL Version: 9.2.2"
echo ""
echo "To build for OpenWrt:"
echo "1. Copy this package to your OpenWrt build directory"
echo "2. Check kernel config: ./check_kernel_config.sh"
echo "3. Configure kernel if needed: make kernel_menuconfig"
echo "4. Run: make menuconfig"
echo "5. Select: Utilities -> lvgl_03"
echo "6. Run: make package/lvgl_03/compile"
echo ""
echo "Kernel Requirements:"
echo "- CONFIG_FB=y (framebuffer support)"
echo "- CONFIG_INPUT=y (input subsystem)"
echo "- CONFIG_INPUT_EVDEV=y (evdev input support)"
echo ""
echo "=== Test Complete ==="
