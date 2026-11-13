/*
 * $Log: open_readwrite.c,v $
 * Revision 1.6  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.5  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.4  2020-11-22 23:51:50+05:30  Cprogrammer
 * use const keyword
 *
 * Revision 1.3  2019-07-18 10:08:38+05:30  Cprogrammer
 * fixed compiler warning
 *
 * Revision 1.2  2019-07-18 09:55:23+05:30  Cprogrammer
 * added dummy function to fix compiler warning
 *
 * Revision 1.1  2019-06-24 21:41:58+05:30  Cprogrammer
 * Initial revision
 *
 */
#include <sys/types.h>
#include <fcntl.h>
#include "open.h"

int
open_readwrite(const char *fn)
{
	return open(fn, O_RDWR | O_NDELAY);
}

void
getversion_open_readwrite_c()
{
	const char     *x = "$Id: open_readwrite.c,v 1.6 2026-11-13 21:22:32+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
