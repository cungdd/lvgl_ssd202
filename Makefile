#
# Copyright (C) 2024 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=lvgl_03
PKG_VERSION:=1.0
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

define Package/lvgl_03
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=LVGL GUI Application
  DEPENDS:=+libpthread +libc +libgcc
endef

define Package/lvgl_03/description
  LVGL GUI application for OpenWrt with custom components and framebuffer support.
  
  Requirements:
  - Framebuffer device (/dev/fb0) - ensure framebuffer is enabled in kernel
  - Input device (/dev/input/event0) - for touchscreen/input support
  - Kernel modules: fb, input-evdev (if available for your target)
  
  Note: Some kernel modules may not be available for all targets.
  Check your kernel configuration for framebuffer and input support.
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
	
	# Ensure lv_conf.h is properly configured
	if [ ! -f "$(PKG_BUILD_DIR)/lv_conf.h" ]; then \
		echo "ERROR: lv_conf.h not found in src directory"; \
		exit 1; \
	fi
endef

define Build/Compile
	# Build the application using the local LVGL source
	$(MAKE) -C $(PKG_BUILD_DIR) \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS) -DLV_CONF_INCLUDE_SIMPLE \
			-I$(PKG_BUILD_DIR) -I$(PKG_BUILD_DIR)/lvgl/src" \
		LDFLAGS="$(TARGET_LDFLAGS) -lpthread" \
		STAGING_DIR="$(STAGING_DIR)" \
		PKG_BUILD_DIR="$(PKG_BUILD_DIR)" \
		OPENWRT_BUILD=1
endef

define Package/lvgl_03/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/lvgl_03 $(1)/usr/bin/
endef

$(eval $(call BuildPackage,lvgl_03))