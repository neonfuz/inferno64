/*
 * system- and machine-specific declarations for emu:
 * floating-point save and restore, signal handling primitive, and
 * implementation of the current-process variable `up'.
 */

/*
 * Holds a Darwin fenv_t (FPSR and FPCR, 16 bytes);
 * see FPsave and FPrestore in libmath/FPcontrol-MacOSX.c
 */
typedef struct FPU FPU;
struct FPU
{
	uvlong	env[4];
};

/*
 * kprocs run on pthreads; the size is rounded up to a whole
 * number of pages in kproc.  Linux/arm64 effectively gets 128k
 * because that is glibc's PTHREAD_STACK_MIN there.
 */
#define KSTACK (128 * 1024)
extern	Proc*	getup(void);

#define	up	(getup())

typedef sigjmp_buf osjmpbuf;
#define	ossetjmp(buf)	sigsetjmp(buf, 1)
