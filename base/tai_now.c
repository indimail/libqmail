/*
 * $Log: tai_now.c,v $
 * Revision 1.6  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.5  2025-10-03 16:14:20+05:30  Cprogrammer
 * Fixed datatype for argument passed to time()
 *
 * Revision 1.4  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.3  2022-10-18 20:00:50+05:30  Cprogrammer
 * converted proto to ansic
 *
 * Revision 1.2  2004-10-22 20:31:33+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.1  2004-05-14 00:45:17+05:30  Cprogrammer
 * Initial revision
 *
 */
#include <time.h>
#include "tai.h"

void
tai_now(struct tai *t)
{
	t->x = 4611686018427387914ULL + (uint64) time((time_t *) NULL);
}

void
getversion_tai_now_c()
{
	const char     *x = "$Id: tai_now.c,v 1.6 2026-11-13 21:22:32+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
