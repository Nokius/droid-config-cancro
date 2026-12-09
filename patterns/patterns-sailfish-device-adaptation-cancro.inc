%package -n patterns-sailfish-device-adaptation-cancro
Summary: Jolla HW Adaptation cancro
Requires: droid-hal-cancro
Requires: droid-hal-cancro-img-boot
Requires: droid-hal-cancro-kernel
Requires: droid-hal-cancro-kernel-modules
Requires: droid-config-cancro-sailfish
Requires: droid-config-cancro-pulseaudio-settings
Requires: droid-config-cancro-policy-settings
Requires: droid-config-cancro-preinit-plugin
Requires: droid-config-cancro-flashing
Requires: droid-config-cancro-bluez5
Requires: droid-hal-version-cancro

# Hybris packages
Requires: libhybris-libEGL
Requires: libhybris-libGLESv2
Requires: libhybris-libwayland-egl

# Sensors
Requires: hybris-libsensorfw-qt5

# Vibra (cancro uses the ffmemless kernel interface, see have_ffmemless
# in droid-hal-version-cancro)
Requires: libngf-qt5-qtfeedback

# Needed for /dev/touchscreen symlink
Requires: qt5-plugin-generic-evdev

# Android 5 base: no HIDL, use audioflingerglue for voice call audio
Requires: pulseaudio-modules-droid
Requires: pulseaudio-modules-droid-glue

# for audio recording to work:
Requires: qt5-qtmultimedia-plugin-mediaservice-gstmediacapture

# These need to be per-device due to differing backends (fbdev, eglfs, hwc, ..?)
Requires: qt5-qtwayland-wayland_egl
Requires: qt5-qpa-hwcomposer-plugin
Requires: qtscenegraph-adaptation

# For hybris devices with droidmedia, see HADK pdf for more information
Requires: gstreamer1.0-droid
Obsoletes: gmp-droid

# This is needed for notification LEDs
Requires: mce-plugin-libhybris

# USB mode controller
Requires: usb-moded

# Modem: Android 5.1 base talks to rild via socket, needs the legacy RIL plugin
Requires: ofono-ril-plugin

# hwrng-feed.service: seeds the entropy pool from msm_rng (kernel 3.4)
Requires: python3-base

# hammerhead, grouper, and maguro use this in scripts, so include for all
Requires: rfkill

# enable device lock and allow to select untrusted software
Requires: jolla-devicelock-daemon-encsfa

# For GPS
Requires: geoclue-provider-hybris

# For FM radio (QCOM iris)
Requires: qt5-qtmultimedia-plugin-mediaservice-irisradio
Requires: jolla-mediaplayer-radio

# For sdcard on Mi4
#Requires: sd-utils

%description -n patterns-sailfish-device-adaptation-cancro
Pattern with packages for cancro HW Adaptation

%files -n patterns-sailfish-device-adaptation-cancro
