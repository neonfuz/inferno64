/*
 * macOS serial port definitions: the ports are the
 * callout devices (/dev/cu.*) present when emu starts.
 */

#include <dirent.h>

static char *sysdev[16];

static void _buildsysdev(void);
#define	buildsysdev()	_buildsysdev()	/* called by eiainit */

#include <sys/ioctl.h>
#include "deveia-posix.c"
#include "deveia-bsd.c"


static struct tcdef_t bps[] = {
	{0,		B0},
	{50,		B50},
	{75,		B75},
	{110,		B110},
	{134,		B134},
	{150,		B150},
	{200,		B200},
	{300,		B300},
	{600,		B600},
	{1200,	B1200},
	{1800,	B1800},
	{2400,	B2400},
	{4800,	B4800},
	{9600,	B9600},
	{19200,	B19200},
	{38400,	B38400},
	{57600,	B57600},
	{115200,	B115200},
	{230400,	B230400},
	{-1,		-1}
};

static void
_buildsysdev(void)
{
	DIR *d;
	struct dirent *e;
	char buf[sizeof("/dev/")+sizeof(e->d_name)];
	int n;

	d = opendir("/dev");
	if(d == nil)
		return;
	n = 0;
	while(n < nelem(sysdev) && (e = readdir(d)) != nil){
		if(strncmp(e->d_name, "cu.", 3) != 0)
			continue;
		snprint(buf, sizeof(buf), "/dev/%s", e->d_name);
		sysdev[n++] = strdup(buf);
	}
	closedir(d);
}
