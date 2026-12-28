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
/* GLIDE2X.DLL on gem4x86: the kernel's trap, and what Glide's assembly files would have */
__asm__(".text\n.globl ___x86_trap14\n___x86_trap14: int $0x8E\n ret");
void double_precision_asm(void) { unsigned short c; __asm__ volatile("fnclex; fnstcw %0" : "=m"(c)); c = (c & 0xFCFF) | 0x200; __asm__ volatile("fldcw %0" : : "m"(c)); }
void single_precision_asm(void) { unsigned short c; __asm__ volatile("fnclex; fnstcw %0" : "=m"(c)); c &= 0xFCFF; __asm__ volatile("fldcw %0" : : "m"(c)); }
int _cpu_detect_asm(void) { return 5; }         /* a Pentium: this version has no 3DNow! code yet */

static void (*last[8])(void);
static int nlast;
int atexit(void (*f)(void)) { if (nlast < 8) last[nlast++] = f; return 0; }
int __attribute__((stdcall)) entry(void *me, unsigned why, void *how)
{
	(void)me, (void)how;
	if (!why)                               /* the program ends: the card goes back */
		while (nlast) last[--nlast]();
	return 1;
}
