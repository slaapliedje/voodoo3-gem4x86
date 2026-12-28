#!/bin/bash
# the test programs: tosx86/*.TOS
cd "$(dirname "$0")/.." || exit 1
export PATH=${TOSX86_SDK:-$PWD/../tosx86-sdk}/bin:$PATH
for t in ${@:-tri}; do i386-tos-gcc -O2 -std=gnu99 -w -D__DJGPP__=2 -D__TOSX86__ -D__DOS__ -D__DOS32__ -DGLIDE3 -DGLIDE3_ALPHA -DH3 -Itosx86/include -Iglide3x/h3/glide3/src -Iglide3x/h3/incsrc -Iswlibs/fxmisc -include time.h -o tosx86/$(echo $t | tr a-z A-Z).TOS tosx86/$t.c tosx86/libglide3.a 2>&1 | grep -a "error\|undefined" | sort -u; done; ls -la tosx86/*.TOS
