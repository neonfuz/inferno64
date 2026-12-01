#include "dat.h"

#include <libkern/OSCacheControl.h>

int
segflush(void *a, ulong n)
{
	if(n)
		sys_icache_invalidate(a, n);
	return 0;
}
