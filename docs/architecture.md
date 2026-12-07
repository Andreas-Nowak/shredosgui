# GUI foundation architecture

The prototype uses FLTK/X11 and reads storage inventory from /sys/block.
It displays device name, model, capacity and transport, with a refresh action.

This prototype does not execute shell commands, write to block devices, invoke
nwipe, or expose erase controls.

The upstream ShredOS defconfig and FLTK package indicate FLTK requires C++
support and Xorg. They do not alone prove that Xorg server, video drivers and
input configuration are fully enabled in the shipped image.

Do not replace the existing nwipe_launcher or inittab entry yet. First build
and test the GUI in an Xorg-enabled development image. Then add an opt-in
boot selector and fallback to the original nwipe startup.

Any future destructive workflow must revalidate device identity immediately
before execution and require explicit confirmation.
