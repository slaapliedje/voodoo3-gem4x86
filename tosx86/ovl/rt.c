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
/* GLIDE2X.OVL: what Glide needs and nobody starts up for an overlay. DOS/4GW calls no entry point of ours that
 * would prepare the C library, so nothing here may lean on such preparations. */
#include <stddef.h>
#pragma aux dbl = "push eax" "fnclex" "fnstcw [esp]" "and word ptr [esp],0fcffh" "or word ptr [esp],2ffh" "fldcw [esp]" "pop eax" modify [];
#pragma aux sgl = "push eax" "fnclex" "fnstcw [esp]" "and word ptr [esp],0fcffh" "fldcw [esp]" "pop eax" modify [];
void dbl(void);
void sgl(void);
void __cdecl double_precision_asm(void) { dbl(); }
void __cdecl single_precision_asm(void) { sgl(); }
int __cdecl _cpu_detect_asm(void) { return 5; }  /* a Pentium: this version has no 3DNow! code yet */
char *getenv(const char *name) { (void)name; return NULL; }

/* an error Glide can't go on from: end the program as DOS does */
extern void bye(int);
#pragma aux bye = "mov ah,4ch" "int 21h" parm [eax] aborts;
void exit(int code) { bye(code); }
/* the library's start-up code comes along with something and wants a program */
#pragma aux nomain "main";
int nomain(void) { return 0; }
