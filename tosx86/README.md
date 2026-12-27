# Glide 3 for TOS/x86

3dfx's Glide 3.10 for the Voodoo 3 and Banshee (h3) as a static library for TOS/x86, from github.com/sezero/glide.
`tosx86/build.sh` makes `libglide3.a`, `tosx86/tests.sh tri patch` the test programs. Glide's DOS code is used
almost as it is; `fxtos.c` takes the place of its DPMI and VESA parts and talks to the kernel (XBIOS X_SCRLEND and X_GLIDE).
The licence is 3dfx's (LICENSE): changes to Glide stay open.

## GLIDE2X.OVL

`tosx86/ovl/build.sh` makes Glide 2 for the same cards as the overlay that DOS games load (Open Watcom in `$WATCOM`).
It has no 3DNow! code yet. Tomb Raider runs with it.
