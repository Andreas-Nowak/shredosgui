################################################################################
# ShredOS Enterprise GUI - read-only inventory prototype
################################################################################

SHREDOS_ENTERPRISE_GUI_VERSION = 1.0
SHREDOS_ENTERPRISE_GUI_SITE = $(TOPDIR)/package/shredos-enterprise-gui/src
SHREDOS_ENTERPRISE_GUI_SITE_METHOD = local
SHREDOS_ENTERPRISE_GUI_DEPENDENCIES = fltk

define SHREDOS_ENTERPRISE_GUI_BUILD_CMDS
	$(TARGET_CXX) $(TARGET_CXXFLAGS) $(TARGET_LDFLAGS) \
		-I$(STAGING_DIR)/usr/include -o $(@D)/shredos-enterprise-gui \
		$(@D)/main.cpp -lfltk -lX11 -lXext
endef

define SHREDOS_ENTERPRISE_GUI_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/shredos-enterprise-gui \
		$(TARGET_DIR)/usr/bin/shredos-enterprise-gui
endef

$(eval $(generic-package))
