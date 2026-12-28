#!/bin/bash
# Glide 3 for the Voodoo 3 (h3) as a static library for TOS/x86: tosx86/libglide3.a
cd "$(dirname "$0")/.." || exit 1
export PATH=${TOSX86_SDK:-$PWD/../tosx86-sdk}/bin:$PATH
O=tosx86/obj; H=glide3x/h3; S=swlibs
DEF="-D__DJGPP__=2 -D__TOSX86__ -D__DOS__ -D__DOS32__ -DGLIDE3 -DGLIDE3_ALPHA -DGLIDE_HW_TRI_SETUP=1 -DGLIDE_INIT_HWC -DGLIDE_PACKED_RGB=0 -DGLIDE_PACKET3_TRI_SETUP=1 -DGLIDE_TRI_CULLING=1 -DUSE_PACKET_FIFO=1 -DH3 -DGLIDE_USE_C_TRISETUP $EXTRA"
INC="-Itosx86/include -I$O -I$H/glide3/src -I$H/incsrc -I$H/minihwc -I$H/cinit -I$S/fxmisc -I$S/newpci/pcilib -I$S/fxmemmap -I$S/texus2/lib"
FL="-O2 -std=gnu89 -march=pentium -ffast-math -fno-strict-aliasing -w"
SRC="$(for f in fifo distate gstrip distrip diget gsplash g3df gu gpci diglide disst ditex gbanner gerror gaa gdraw gglide glfb gsst gtex gtexdl xtexdl_def gxdraw gthread; do echo $H/glide3/src/$f.c; done) $S/newpci/pcilib/fxpci.c $H/minihwc/hwcio.c $H/minihwc/gdebug.c $H/minihwc/minihwc.c $H/cinit/h3cinit.c tosx86/fxtos.c"
rm -f $O/*.o; bad=0
# the offsets in Glide's structures, by a program of its own (same layout: 32 bits)
gcc -m32 -w -std=gnu89 $DEF $INC -o $O/fxgasm $H/glide3/src/fxgasm.c && $O/fxgasm -inline > $O/fxinline.h && $O/fxgasm -hex > $O/fxgasm.h
for f in $SRC; do [ -f $f ] || continue; i386-tos-gcc $FL $DEF $INC -c $f -o $O/$(basename $f .c).o 2> $O/err || { bad=$((bad+1)); echo "== $f"; grep -m${MAXERR:-4} "error" $O/err; }; done
echo "$bad files with errors"
[ $bad = 0 ] && { rm -f tosx86/libglide3.a; i386-tos-ar rcs tosx86/libglide3.a $O/*.o 2>/dev/null || llvm-ar rcs tosx86/libglide3.a $O/*.o; ls -la tosx86/libglide3.a; }
