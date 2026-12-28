#!/bin/bash
# GLIDE2X.DLL for Windows programs on gem4x86: Glide 2 for the Voodoo 3 (h3), built with mingw. It drives the card itself, lent by
# the kernel (X_GLIDE), as the versions for DOS and TOS do: not for a real Windows.
cd "$(dirname "$0")/../.." || exit 1
O=tosx86/win/obj; H=glide2x/h3; S=swlibs; CC=i686-w64-mingw32-gcc
DEF="-DTOS_GLIDE_DLL -D__DJGPP__=2 -D__TOSX86__ -D__DOS__ -D__DOS32__ -DGLIDE_HW_TRI_SETUP=1 -DGLIDE_INIT_HWC -DGLIDE_PACKED_RGB=0 -DGLIDE_TRI_CULLING=1 -DGLIDE_LIB=1 -DH3 -DGLIDE_USE_C_TRISETUP=1 -DUSE_PACKET_FIFO=1 -DGLIDE_PACKET3_TRI_SETUP=1 $EXTRA"
INC="-Itosx86/win -Itosx86/include -I$O -I$H/glide/src -I$H/incsrc -I$H/minihwc -I$H/cinit -I$S/fxmisc -I$S/newpci/pcilib -I$S/fxmemmap"
gcc -m32 -w -std=gnu89 -D__DOS__ -D__DOS32__ ${DEF#*-D__DOS32__} $INC -o $O/fxgasm $H/glide/src/fxgasm.c && $O/fxgasm -inline > $O/fxinline.h && $O/fxgasm -hex > $O/fxgasm.h
SRC="$(for f in fifo gsplash g3df gu guclip gpci gump diglide disst ditex gbanner gerror gmovie digutex ddgump gaa gdraw gglide glfb gsst gtex gtexdl gutex xtexdl_def gxdraw distate distrip gstrip; do echo $H/glide/src/$f.c; done) $S/newpci/pcilib/fxpci.c $H/minihwc/hwcio.c $O/gdebug.c $H/minihwc/minihwc.c $H/cinit/h3cinit.c tosx86/fxtos.c tosx86/win/rt.c"
sed 's/gdbg_msgfile = stdout/gdbg_msgfile = 0/' $H/minihwc/gdebug.c > $O/gdebug.c
rm -f $O/*.o; bad=0
for f in $SRC; do
	[ -f $f ] || { echo "no $f"; continue; }
	$CC -O2 -std=gnu89 -march=pentium -mno-ms-bitfields -ffast-math -fno-strict-aliasing -w -include tosx86/win/pre.h -D__USE_MINGW_ANSI_STDIO=0 $DEF $INC -c $f -o $O/$(basename $f .c).o 2> $O/err || { bad=$((bad+1)); echo "== $f"; grep -m${MAXERR:-4} "error" $O/err; }
done
echo "$bad files with errors"; [ $bad = 0 ] || exit 1
{ echo "LIBRARY glide2x.dll"; echo EXPORTS
  i686-w64-mingw32-nm $O/*.o | sed -n 's/^[0-9a-f]* T _\(\(gr\|gu\|ConvertAndDownloadRle\)[A-Za-z0-9]*@[0-9]*\)$/  _\1 = \1/p' | sort -u; } > $O/glide2x.def
$CC -shared -s -o tosx86/win/GLIDE2X.DLL $O/*.o $O/glide2x.def -Wl,--image-base,0x12000000 -Wl,--disable-dynamicbase -nostartfiles -Wl,-e,_entry@12 -lmsvcrt-os -lkernel32 -lgcc 2>&1 | head -30
grep -c = $O/glide2x.def; ls -la tosx86/win/GLIDE2X.DLL
