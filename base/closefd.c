/* $Id: closefd.c,v 1.1 2026-11-13 21:29:05+05:30 Cprogrammer Exp mbhangui $ */

#include <unistd.h>
#if defined(__linux__)
#include <sys/syscall.h>
#endif

#if !defined(__FreeBSD__) && !defined(__sun)
static void
close_fds_loop(int start_fd, int max)
{
	long            max_fd = sysconf(_SC_OPEN_MAX);
	int             fd;

	if (max == 0) {
		if (max_fd < 0 || max_fd > 65536)
			max_fd = 65536;
	} else
		max_fd = max;
	for (fd = start_fd; fd < (int) max_fd; fd++)
		close(fd);
}
#endif

void
close_extra_fds(int start_fd, int count, int *extra)
{
	int            *efds;

	if (extra) {
		for (efds = extra; *efds != -1; efds++)
			close(*efds);
	}
#if defined(__FreeBSD__) || defined(__sun)
	/*- Declared in <unistd.h> / <stdlib.h> when _XOPEN_SOURCE is not set */
	closefrom(start_fd);
#elif defined(__linux__) && defined(SYS_close_range)
	if (syscall((long) SYS_close_range, start_fd, ~0U, 0U) == 0) {
		return;
	}
	close_fds_loop(start_fd, count);
#else
	close_fds_loop(start_fd, count);
#endif
}

/*-
 * $Log: closefd.c,v $
 * Revision 1.1  2026-11-13 21:29:05+05:30  Cprogrammer
 * Initial revision
 *
 */
