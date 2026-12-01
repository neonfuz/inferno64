/*
 * AArch64 FPCR/FPSR access.  Written in C rather than as a .S file
 * because Mach-O assembly differs from ELF (symbol prefixes and
 * directives) and mkhost-MacOSX disables the .S rules anyway.
 */
#include "lib9.h"

void
setfcr(u32 fcr)
{
	u64 v;

	v = fcr;
	__asm__ __volatile__("msr fpcr, %0" : : "r"(v));
}

u32
getfcr(void)
{
	u64 v;

	__asm__ __volatile__("mrs %0, fpcr" : "=r"(v));
	return v;
}

void
setfsr(u32 fsr)
{
	u64 v;

	v = fsr;
	__asm__ __volatile__("msr fpsr, %0" : : "r"(v));
}

u32
getfsr(void)
{
	u64 v;

	__asm__ __volatile__("mrs %0, fpsr" : "=r"(v));
	return v;
}
