#include "devfs-posix.c"

#include	<sys/ioctl.h>
#include	<sys/disk.h>

static vlong
osdisksize(int fd)
{
	u64int count;
	u32int bsize;

	if(ioctl(fd, DKIOCGETBLOCKCOUNT, &count) >= 0 &&
	   ioctl(fd, DKIOCGETBLOCKSIZE, &bsize) >= 0)
		return (vlong)count*bsize;
	return 0;
}
