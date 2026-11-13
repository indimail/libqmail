/*
 * $Log: leapsecs_add.c,v $
 * Revision 1.5  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.4  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.3  2022-10-18 20:00:50+05:30  Cprogrammer
 * converted proto to ansic
 *
 * Revision 1.2  2004-10-22 20:26:02+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.1  2004-06-16 01:19:55+05:30  Cprogrammer
 * Initial revision
 *
 */
#include "leapsecs.h"
#include "tai.h"

/*
 * XXX: breaks tai encapsulation 
 */

extern struct tai *leapsecs;
extern int      leapsecs_num;

void
leapsecs_add(struct tai *t, int hit)
{
	int             i;
	uint64          u;

	if (leapsecs_init() == -1)
		return;

	u = t->x;

	for (i = 0; i < leapsecs_num; ++i) {
		if (u < leapsecs[i].x)
			break;
		if (!hit || (u > leapsecs[i].x))
			++u;
	}

	t->x = u;
}

void
getversion_leapsecs_add_c()
{
	const char     *x = "$Id: leapsecs_add.c,v 1.5 2026-11-13 21:22:32+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
