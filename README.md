# LVGL OpenWrt Package

LVGL GUI application package for OpenWrt with framebuffer and touchscreen support.

## Features

- **LVGL 9.2.2** - Latest version with full features
- **Framebuffer Display** - Direct framebuffer rendering (no X11/SDL)
- **Custom UI Components** - Pre-built UI components for embedded systems
- **OpenWrt Integration** - Native OpenWrt package with proper dependencies
- **Simplified Architecture** - No external driver dependencies, direct LVGL 9.x API

## Requirements

### Hardware
- ARM-based OpenWrt device (tested on sstar/ssd20x)
- Display with framebuffer support
- Touchscreen or input device (optional)

### Software
- OpenWrt 18.06 or later
- Kernel with framebuffer support
- LVGL 9.x compatible build environment

## Kernel Configuration

Before building, ensure your kernel has the required support:

```bash
# Check current kernel configuration
./check_kernel_config.sh

# Configure kernel if needed
make kernel_menuconfig
```

### Required Kernel Options

```
# Framebuffer Support
CONFIG_FB=y
CONFIG_FB_SIMPLE=y
CONFIG_FBDEV_CORE=y

# Input Support  
CONFIG_INPUT=y
CONFIG_INPUT_EVDEV=y

# Touchscreen (if using touch input)
CONFIG_TOUCHSCREEN=y
# Add specific touchscreen driver for your hardware
```

## Building

### 1. Prepare Package

```bash
# Copy package to OpenWrt build directory
cp -r lvgl_02 /path/to/openwrt/package/utils/
```

### 2. Configure OpenWrt

```bash
# Configure OpenWrt
make menuconfig

# Navigate to: Utilities -> lvgl_02
# Select and save
```

### 3. Build Package

```bash
# Build the package
make package/lvgl_02/compile

# Install to target
make package/lvgl_02/install
```

## Installation on Target Device

### 1. Install Package

```bash
# Copy .ipk file to target device
scp bin/packages/arm_cortex-a7_neon/utils/lvgl_02_1.0-1_arm_cortex-a7_neon.ipk root@target:/tmp/

# Install on target
opkg install /tmp/lvgl_02_1.0-1_arm_cortex-a7_neon.ipk
```

### 2. Configure Display

Ensure framebuffer device exists:
```bash
# Check framebuffer device
ls -la /dev/fb*

# If not present, load framebuffer module
modprobe fb
```

### 3. Configure Input (if using touchscreen)

```bash
# Check input devices
ls -la /dev/input/event*

# Test input device
evtest /dev/input/event0
```

### 4. Run Application

```bash
# Run LVGL application
/usr/bin/lvgl_app
```

## Configuration

### Display Settings

Edit `/usr/bin/lvgl_app` or modify source to adjust:
- Display resolution
- Color depth
- Buffer size

### Input Settings

Configure input device path in `src/main.c`:
```c
#define EVDEV_PATH "/dev/input/event0"  // Change if needed
```

## Troubleshooting

### Build Issues

1. **Kernel modules missing**: Remove kmod dependencies from Makefile
2. **Framebuffer not found**: Check kernel configuration
3. **Input not working**: Verify evdev support in kernel

### Runtime Issues

1. **No display**: Check framebuffer device exists
2. **No input**: Verify input device permissions
3. **Performance issues**: Adjust buffer size in lv_conf.h

### Debug Commands

```bash
# Check framebuffer info
fbset -i

# Test input device
evtest /dev/input/event0

# Check running processes
ps | grep lvgl
```

## Development

### Local Testing

```bash
# Test build configuration
./build_test.sh

# Check kernel configuration
./check_kernel_config.sh
```

### Modifying UI

Edit files in `src/ui/` directory:
- `ui_welcome.c` - Welcome screen
- `ui_main_menu.c` - Main menu
- `ui_settings.c` - Settings screen

### Adding Components

Create new components in `src/ui/components/`:
- Follow existing component patterns
- Update `ui_comp.h` with new declarations
- Register components in main UI files

## License

This package is licensed under the GNU General Public License v2.
LVGL library has its own license terms.

## Support

For issues specific to this package:
1. Check kernel configuration
2. Verify hardware compatibility
3. Review OpenWrt documentation
4. Check LVGL documentation for API usage

## Changelog

- **v1.0**: Initial release with LVGL 9.2.2
- Framebuffer display support
- EVDEV input support
- Custom UI components
- OpenWrt integration
