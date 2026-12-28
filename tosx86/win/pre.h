/* The C library's headers as mingw wants to be seen, before Glide's sources are told that this is no Windows */
#ifndef TOS_PRE_H
#define TOS_PRE_H
#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <assert.h>
#include <signal.h>
#include <setjmp.h>
#undef _WIN32
#undef __WIN32__
#undef WIN32
#undef __WIN32
#undef WINNT
#undef __WINNT__
#undef __WINNT
#undef __MINGW32__
#undef _INC_CONIO
#endif
