/*
** THIS SOFTWARE IS SUBJECT TO COPYRIGHT PROTECTION AND IS OFFERED
** ONLY PURSUANT TO THE 3DFX GLIDE GENERAL PUBLIC LICENSE. THERE IS NO
** RIGHT TO USE THE GLIDE TRADEMARK WITHOUT PRIOR WRITTEN PERMISSION OF
** 3DFX INTERACTIVE, INC. A COPY OF THIS LICENSE MAY BE OBTAINED FROM
** THE DISTRIBUTOR OR BY CONTACTING 3DFX INTERACTIVE INC (info@3dfx.com).
** THIS PROGRAM. IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER
** EXPRESSED OR IMPLIED. SEE THE 3DFX GLIDE GENERAL PUBLIC LICENSE FOR A
** FULL TEXT OF THE NON-WARRANTY PROVISIONS.
**
** USE, DUPLICATION OR DISCLOSURE BY THE GOVERNMENT IS SUBJECT TO
** RESTRICTIONS AS SET FORTH IN SUBDIVISION (C)(1)(II) OF THE RIGHTS IN
** TECHNICAL DATA AND COMPUTER SOFTWARE CLAUSE AT DFARS 252.227-7013,
** AND/OR IN SIMILAR OR SUCCESSOR CLAUSES IN THE FAR, DOD OR NASA FAR
** SUPPLEMENT. UNPUBLISHED RIGHTS RESERVED UNDER THE COPYRIGHT LAWS OF
** THE UNITED STATES.
**
** COPYRIGHT 3DFX INTERACTIVE, INC. 1999, ALL RIGHTS RESERVED
*/
/* Glide on TOS/x86: how it reaches the card. The kernel lends it the screen (X_SCRLEND) and opens the card's
 * registers and memory (X_GLIDE); after that Glide drives the chip itself, as under DOS.
 * Takes the place of swlibs/newpci/pcilib/fxdpmi2.c and h3/minihwc/dos_mode.c. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mint/osbind.h>
#include <3dfx.h>
#define FX_DLL_DEFINITION
#include <fxdll.h>
#include "fxpci.h"
#include "pcilib.h"
#include <gdebug.h>
#include <h3cinit.h>
#include "glide.h"
#include "fxglide.h"

extern long __x86_trap14(long op, ...);
#define X_SCRLEND 0x560A
#define X_GLIDE   0x560C

static struct {
	long size;
	unsigned long id, where, regs, regs_len, mem, mem_len, io;
} card;

static long port(unsigned long p, unsigned long v) { return __x86_trap14(X_GLIDE, 1L, p, v); }
unsigned char tos_in8(unsigned short p) { return (unsigned char)port(p | 1ul << 16, 0); }
unsigned short tos_in16(unsigned short p) { return (unsigned short)port(p | 2ul << 16, 0); }
unsigned long tos_in32(unsigned short p) { return (unsigned long)port(p | 4ul << 16, 0); }
void tos_out8(unsigned short p, unsigned char v) { port(p | 0x101ul << 16, v); }
void tos_out16(unsigned short p, unsigned short v) { port(p | 0x102ul << 16, v); }
void tos_out32(unsigned short p, unsigned long v) { port(p | 0x104ul << 16, v); }

static int opened, borrowed;           /* a picture of ours is shown; the screen was lent to us here, not before */
static void leave(void)
{
	if (card.size) {
		__x86_trap14(X_GLIDE, 2L, 0L, 0L);
		if (borrowed)
			__x86_trap14(X_SCRLEND, 2L, 0L);
		opened = borrowed = 0;
		card.size = 0;
	}
}

static FxBool start(void)
{
	if (card.size)
		return FXTRUE;
	borrowed = !(__x86_trap14(X_SCRLEND, 0L, 0L) & 2);
	if (__x86_trap14(X_SCRLEND, 1L, 0L) != 1)
		return FXFALSE;
	card.size = sizeof card;
	if (__x86_trap14(X_GLIDE, 0L, &card, 0L) != 1) {
		card.size = 0;
		if (borrowed)
			__x86_trap14(X_SCRLEND, 2L, 0L);
		return FXFALSE;
	}
	{
		static int once;
		if (!once++)
			atexit(leave);
	}
	return FXTRUE;
}

static FxBool stop(void) { return FXTRUE; }             /* (the card stays ours until the program ends) */
static const char *ident(void) { return "@#% fxPCI for TOS/x86"; }
static FxU8 i8(FxU16 p) { return tos_in8(p); }
static FxU16 i16(FxU16 p) { return tos_in16(p); }
static FxU32 i32(FxU16 p) { return tos_in32(p); }
static FxBool o8(FxU16 p, FxU8 v) { tos_out8(p, v); return FXTRUE; }
static FxBool o16(FxU16 p, FxU16 v) { tos_out16(p, v); return FXTRUE; }
static FxBool o32(FxU16 p, FxU32 v) { tos_out32(p, v); return FXTRUE; }

static FxBool map(FxU32 bus, FxU32 phys, unsigned long *lin, FxU32 *len)
{
	(void)bus; (void)len;
	if ((phys >= card.regs && phys - card.regs < card.regs_len) || (phys >= card.mem && phys - card.mem < card.mem_len)) {
		*lin = phys;                    /* one to one */
		return FXTRUE;
	}
	return FXFALSE;
}
static FxBool unmap(unsigned long a, FxU32 n) { (void)a; (void)n; return FXTRUE; }
static FxBool permit(const unsigned long a, const FxU32 n, const FxBool w) { (void)a; (void)n; (void)w; return FXTRUE; }
static FxBool msr(MSRInfo *in, MSRInfo *out) { (void)in; (void)out; return FXTRUE; }
static FxBool say(const char *s) { fputs(s, stderr); return FXTRUE; }
static FxBool pass(FxU32 *a, FxU32 n) { (void)a; (void)n; return FXTRUE; }

static const FxPlatformIOProcs procs = { start, stop, ident, i8, i16, i32, o8, o16, o32, map, unmap, permit, msr, msr, say, pass };

FxBool pciPlatformInit(void) { gCurPlatformIO = &procs; return FXTRUE; }

/* The mode: Glide knows how to set it on the chip; the kernel puts the old one back. */
FxBool setVideoMode(void *hwnd, int xres, int yres, int refresh, void *hmon)
{
	GR_DCL_GC;
	(void)hwnd; (void)hmon;
	if (!start())
		return FXFALSE;
	opened = 1;
	return h3InitSetVideoMode(gc->bInfo->regInfo.ioPortBase, xres, yres, refresh, FXTRUE);
}
#ifdef TOS_GLIDE_DLL                    /* a Windows game may go on in a window: the screen goes back now */
void resetVideo(void) { leave(); }
#else
void resetVideo(void) { }
#endif
/* Games ask whether there is a card long before they want it: it is not kept for that. (The mode is set again: looking
 * at the card moves the picture on the monitor.) */
void tos_idle(void)
{
#ifdef TOS_GLIDE_DLL
	if (!card.size || opened)
		return;
	__x86_trap14(X_GLIDE, 2L, 0L, 0L);
	if (borrowed)
		__x86_trap14(X_SCRLEND, 2L, 0L);
	borrowed = 0;
	card.size = 0;
#endif
}
FxBool tos_again(void) { return start(); }      /* grSstWinOpen after grSstWinClose: before the chip is touched */
#ifndef GR_MIN_RESOLUTION               /* Glide 2 */
#define GR_MIN_RESOLUTION 0
#define GR_MAX_RESOLUTION 0xF
#endif
FxBool checkResolutions(FxBool *list, void *hmon)
{
	int r;
	(void)hmon;
	for (r = GR_MIN_RESOLUTION; r <= GR_MAX_RESOLUTION; r++)
		list[r] = FXTRUE;
	return FXTRUE;
}

/* by their DJGPP names, for the files that use them without a header */
FxU32 _fenceVar;                        /* P6FENCE writes here, to empty the write buffers */
unsigned char inportb(unsigned short p) { return tos_in8(p); }
unsigned short inportw(unsigned short p) { return tos_in16(p); }
unsigned long inportl(unsigned short p) { return tos_in32(p); }
void outportb(unsigned short p, unsigned char v) { tos_out8(p, v); }
void outportw(unsigned short p, unsigned short v) { tos_out16(p, v); }
void outportl(unsigned short p, unsigned long v) { tos_out32(p, v); }

/* the SDK has no libm: what Glide and its tests need, by the x87 */
double sin(double x) { __asm__("fsin" : "+t"(x)); return x; }
double cos(double x) { __asm__("fcos" : "+t"(x)); return x; }
double pow(double x, double y)
{
	double z, k, r;
	if (x <= 0)
		return x == 0 && y > 0 ? 0 : 1;
	__asm__("fyl2x" : "=t"(z) : "0"(x), "u"(y) : "st(1)");  /* y * log2(x) */
	__asm__("frndint" : "=t"(k) : "0"(z));
	z -= k;                                                 /* -0.5 to 0.5 */
	__asm__("f2xm1" : "=t"(r) : "0"(z));
	r += 1;
	__asm__("fscale" : "=t"(r) : "0"(r), "u"(k));
	return r;
}
