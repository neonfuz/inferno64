#include "dat.h"

/*
 * test-and-set for port/lock.c (the Linux version is ELF assembler).
 * Sequentially consistent, so it is also a full barrier like the
 * ldaxr/stlxr loop in Linux/arm-tas-v8.S.
 */
int
_tas(int *v)
{
	return __atomic_exchange_n(v, 1, __ATOMIC_SEQ_CST);
}
