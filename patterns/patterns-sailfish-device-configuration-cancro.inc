%package -n patterns-sailfish-device-configuration-cancro
Summary: Jolla Configuration cancro
Requires: patterns-sailfish-device-configuration-common-cancro
Requires: patterns-sailfish-device-adaptation-cancro
# For devices with cellular modem. Those without one, please comment out:
Requires: patterns-sailfish-cellular-apps
# Release image: porting/R&D tools (patterns-sailfish-device-tools) dropped,
# they force USB developer mode and pull in jolla-rnd-device.
# Keep the two runtime pieces it used to provide:
# busybox-static is used by droid-hal's /init-debug at every boot,
# zypper is needed by the image kickstart and for package management.
Requires: busybox-static
Requires: zypper

Requires: sailfish-content-graphics-z%{icon_res}

# For multi-SIM devices
#Requires: jolla-settings-networking-multisim

# Introduced starting Sailfish OS 2.0.4.x:
# 3rd party accounts like Twitter, VK, cloud services, etc
Requires: jolla-settings-accounts-extensions-3rd-party-all

# Introduced starting Sailfish OS 2.1.1.26
# Required for Jolla Store Access
Requires: patterns-sailfish-consumer-generic

# For Mozilla location services (online)
Requires: geoclue-provider-mlsdb

# Devices with 2G or more memory should also include this booster
# to improve camera startup times and the like
Requires: mapplauncherd-booster-silica-qt5-media

%description -n patterns-sailfish-device-configuration-cancro
Pattern with packages for cancro configurations

%files -n patterns-sailfish-device-configuration-cancro
