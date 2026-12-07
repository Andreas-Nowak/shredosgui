# ShredOS Enterprise GUI

A graphical interface project for ShredOS, based on the official
[PartialVolume/shredos.x86_64](https://github.com/PartialVolume/shredos.x86_64)
Buildroot distribution.

## Current status

A first FLTK inventory prototype and Buildroot package skeleton are present on
`feature/gui-foundation`. This is source code only: it has not yet been
compiled, integrated into the upstream defconfig, boot-tested, or packaged as
an ISO.

## Prototype behavior

- Enumerates block devices through read-only `/sys/block` metadata.
- Displays kernel device name, model/vendor, capacity and transport where
  sysfs exposes those attributes.
- Provides a manual refresh button.
- Does not execute commands, write to block devices, invoke nwipe, or offer
  erase controls.

## Build integration still required

The package is not yet sourced from the Buildroot package Kconfig menu and is
not enabled in `configs/shredos_defconfig`. The shipped ShredOS defconfig and
init configuration must be reviewed before selecting a graphics backend.
The existing `nwipe_launcher` and `inittab` must remain unchanged until an
X server, video/input drivers, startup supervision and fallback path have
been built and tested.

## Safety

Not suitable for production data sanitization. Never use this prototype to
erase real devices. Device inventory is informational and does not determine
whether a device is safe to erase.
