#!/usr/bin/python3
# Feed the hardware RNG (msm_rng) into the kernel entropy pool.
#
# Kernel 3.4 has no getrandom() and nothing else credits entropy, so
# entropy_avail stays at 0. Current dbus/glibc wait for /dev/random to
# become readable, which then hangs the whole boot (D-Bus, dsme, UI).
# Minimal rngd replacement: wait until the kernel asks for entropy
# (/dev/random writable = below write_wakeup_threshold), then top it up.
import fcntl
import select
import struct

RNDADDENTROPY = 0x40085203  # _IOW('R', 0x03, int[2])
CHUNK = 512  # bytes per feed

with open("/dev/hwrng", "rb", buffering=0) as hwrng, \
        open("/dev/random", "wb", buffering=0) as pool:
    poller = select.poll()
    poller.register(pool, select.POLLOUT)
    while True:
        data = hwrng.read(CHUNK)
        fcntl.ioctl(pool, RNDADDENTROPY,
                    struct.pack("ii", len(data) * 8, len(data)) + data)
        poller.poll()
