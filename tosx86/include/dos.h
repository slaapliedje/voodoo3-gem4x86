/* What Glide's DOS code asks of DJGPP, for TOS/x86 (tosx86/fxtos.c) */
#ifndef TOS_DOS_H
#define TOS_DOS_H
unsigned char tos_in8(unsigned short);
unsigned short tos_in16(unsigned short);
unsigned long tos_in32(unsigned short);
void tos_out8(unsigned short, unsigned char);
void tos_out16(unsigned short, unsigned short);
void tos_out32(unsigned short, unsigned long);
#define inp(p) tos_in8(p)
#define inpw(p) tos_in16(p)
#define inpd(p) tos_in32(p)
#define outp(p, v) tos_out8(p, v)
#define outpw(p, v) tos_out16(p, v)
#define outpd(p, v) tos_out32(p, v)
#define inportb inp
#define inportw inpw
#define inportl inpd
#define outportb outp
#define outportw outpw
#define outportl outpd
#endif
