#!/bin/sh

TIMEOUT=10

logn() {
  echo "droid-hcismd-up: $*" | systemd-cat -p notice
}

logd() {
  echo "droid-hcismd-up: $*" | systemd-cat -p debug
}

loge() {
  echo "droid-hcismd-up: $*" | systemd-cat -p err
}

wait_for_path() {
  TIME=0
  logd "Waiting for... $1"
  while [ "$TIME" -lt "$TIMEOUT" ]; do
    [ -e "$1" ] && return 0
    sleep 1
    TIME=$((TIME + 1))
  done
  loge "Timed out waiting for $1"
  return 1
}

wait_for_property_to_equal() {
  TIME=0
  logd "Waiting for... getprop $1 == $2"
  while [ "$TIME" -lt "$TIMEOUT" ]; do
    [ "$(getprop "$1")" = "$2" ] && return 0
    sleep 1
    TIME=$((TIME + 1))
  done
  loge "Timed out waiting for $1 == $2"
  return 1
}

logn "Initializing Bluetooth"

wait_for_path "/dev/smd3" || exit 1
wait_for_property_to_equal "ro.qualcomm.bt.hci_transport" "smd" || exit 1

logd "Requesting BT Mac address"
bt_mac=$(/system/bin/hci_qcomm_init -e -p 2 -P 2 -d /dev/ttyHSL0 2>&1 | grep -oE '([0-9a-f]{2}:){5}([0-9a-f]{2})')
logd "BT MAC: $bt_mac"
if [ -n "$bt_mac" ]; then
  echo "$bt_mac" > /var/lib/bluetooth/board-address
else
  loge "Couldn't find BT Mac address"
  exit 1
fi

# hci_smd comes from backports-bluetooth and is loaded via modules-load.d
wait_for_path "/sys/module/hci_smd/parameters/hcismd_set" || exit 1
echo 1 > /sys/module/hci_smd/parameters/hcismd_set

logn "Bluetooth initialized"
