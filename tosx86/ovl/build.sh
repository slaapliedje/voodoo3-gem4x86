#!/bin/bash
# GLIDE2X.OVL for DOS programs: Glide 2 for the Voodoo 3 (h3), built with Open Watcom
cd "$(dirname "$0")/../.." || exit 1
export WATCOM=${WATCOM:-$HOME/dev/toolchains/watcom}
export PATH=$WATCOM/binl64:$PATH INCLUDE=$WATCOM/h
O=tosx86/ovl/obj; H=glide2x/h3; S=swlibs
DEF="-D__DOS__ -D__DOS32__ -DINIT_DOS -DGLIDE_HW_TRI_SETUP=1 -DGLIDE_INIT_HWC -DGLIDE_PACKED_RGB=0 -DGLIDE_TRI_CULLING=1 -DGLIDE_LIB=1 -DH3 -DGLIDE_USE_C_TRISETUP=1 -DUSE_PACKET_FIFO=1 -DGLIDE_PACKET3_TRI_SETUP=1 $EXTRA"
INC="-Itosx86/ovl -I$O -I$H/glide/src -I$H/incsrc -I$H/minihwc -I$H/cinit -I$S/fxmisc -I$S/newpci/pcilib -I$S/fxmemmap"
gcc -m32 -w -std=gnu89 ${DEF//-DINIT_DOS/} $INC -o $O/fxgasm $H/glide/src/fxgasm.c && $O/fxgasm -inline > $O/fxinline.h && $O/fxgasm -hex > $O/fxgasm.h
SRC="$(for f in fifo gsplash g3df gu guclip gpci gump diglide disst ditex gbanner gerror gmovie digutex ddgump gaa gdraw gglide glfb gsst gtex gtexdl gutex xtexdl_def gxdraw distate distrip gstrip; do echo $H/glide/src/$f.c; done) $S/newpci/pcilib/fxpci.c $S/newpci/pcilib/fxdpmi2.c $H/minihwc/hwcio.c $H/minihwc/gdebug.c $H/minihwc/minihwc.c $H/minihwc/dos_mode.c $H/cinit/h3cinit.c"
rm -f $O/*.o; bad=0
for f in $SRC; do
	[ -f $f ] || { echo "no $f"; continue; }
	wcc386 -zq -bt=dos -mf -5s -fp5 -fpi87 -otexan -zp4 -w0 -s ${CF} $DEF $INC $f -fo=$O/$(basename $f .c).o > $O/err 2>&1 || { bad=$((bad+1)); echo "== $f"; grep -m${MAXERR:-4} "Error" $O/err; }
done
echo "$bad files with errors"
wcc386 -zq -bt=dos -mf -5s -fp5 -fpi87 -otexan -w3 -s tosx86/ovl/rt.c -fo=$O/rt.o || bad=1
[ $bad = 0 ] || exit 1
{ echo "format os2 le dll initglobal"; echo "option quiet,nodefaultlibs,map=$O/glide2x.map,nocaseexact"
  echo "name tosx86/ovl/GLIDE2X.OVL"
  for f in $O/*.o; do echo "file $f"; done
  echo "library $WATCOM/lib386/dos/clib3s.lib,$WATCOM/lib386/math387s.lib"
  while read n; do echo "export '$n'"; done < tosx86/ovl/names.txt; } > $O/ovl.lnk
wlink @$O/ovl.lnk && ls -la tosx86/ovl/GLIDE2X.OVL
[ $? = 0 ] && python3 - tosx86/ovl/GLIDE2X.OVL <<'PYEND'
# as DOS programs' loaders know it: no entry point to call, and its name in small letters
import struct, sys
p = sys.argv[1]; d = bytearray(open(p, 'rb').read())
o = struct.unpack_from('<I', d, 0x3C)[0]
struct.pack_into('<I', d, o + 0x10, struct.unpack_from('<I', d, o + 0x10)[0] | 0x200)
struct.pack_into('<II', d, o + 0x18, 0, 0)
n = o + struct.unpack_from('<I', d, o + 0x58)[0]
d[n + 1:n + 1 + d[n]] = d[n + 1:n + 1 + d[n]].lower()
open(p, 'wb').write(d)
PYEND
