# ShredOS Enterprise GUI

A graphical interface project for ShredOS, built on the official
[PartialVolume/shredos.x86_64](https://github.com/PartialVolume/shredos.x86_64)
Buildroot-based distribution.

## Goals

- Boot directly into a polished, full-screen enterprise-style interface.
- Discover and display storage devices without modifying them.
- Preserve the existing ShredOS boot and recovery behavior.
- Integrate with nwipe only through a carefully validated control boundary.
- Keep destructive erase actions disabled until device identity checks,
  confirmation flows, and end-to-end tests are complete.

## Design direction

Premium enterprise UI: graphite and deep navy surfaces, restrained cyan/blue
accents, clear typography, device inventory, status indicators, and explicit
safety messaging.

## Planned milestones

1. Inspect the upstream Buildroot configuration and graphics stack.
2. Add a non-destructive GUI package and boot-to-GUI prototype.
3. Add storage inventory and stable device identification.
4. Design and test the nwipe integration and safety controls.
5. Build and test bootable ISO images on BIOS/UEFI hardware.

## Development status

Project scaffold only. No GUI implementation, Buildroot integration, or bootable
image has been produced yet.

## Safety

This project is not yet suitable for production data sanitization. Do not use
development builds to erase real devices.
