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
