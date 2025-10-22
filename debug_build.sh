#!/bin/bash

# Debug build script for LVGL OpenWrt package
# This script builds with debug information and runs with gdb

echo "=== LVGL Debug Build ==="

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

echo "Building with debug information..."
cd src

# Clean previous build
make clean 2>/dev/null || true

# Build with debug flags
echo "Compiling with debug flags..."
if make OPENWRT_BUILD=1 CFLAGS="-g -O0 -DDEBUG -Wall -Wextra" 2>&1; then
    echo "✓ Build successful"
    
    if [ -f "lvgl_03" ]; then
        echo "✓ Binary created: lvgl_03"
        ls -la lvgl_03
        
        echo ""
        echo "=== Debug Information ==="
        echo "Binary size: $(stat -c%s lvgl_03) bytes"
        echo "Architecture: $(file lvgl_03)"
        
        echo ""
        echo "=== Running with strace (if available) ==="
        if command -v strace >/dev/null 2>&1; then
            echo "Running with strace to monitor system calls..."
            timeout 10s strace -e trace=openat,mmap,munmap,ioctl,write,read ./lvgl_03 2>&1 | head -50
        else
            echo "strace not available, running normally..."
            timeout 5s ./lvgl_03 2>&1 || echo "Process terminated or crashed"
        fi
        
        echo ""
        echo "=== Memory Analysis ==="
        if command -v valgrind >/dev/null 2>&1; then
            echo "Running with valgrind to check for memory issues..."
            timeout 10s valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all ./lvgl_03 2>&1 | head -100
        else
            echo "valgrind not available"
        fi
        
    else
        echo "⚠ Binary not found after build"
    fi
else
    echo "✗ Build failed"
    echo "Check the error messages above"
fi

cd ..

echo ""
echo "=== Debug Build Complete ==="
