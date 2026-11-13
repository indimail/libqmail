/*
 * $Log: timestamp.c,v $
 * Revision 1.4  2026-11-13 21:22:32+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.3  2024-05-09 23:46:19+05:30  mbhangui
 * fix discarded-qualifier compiler warnings
 *
 * Revision 1.2  2004-10-22 20:31:47+05:30  Cprogrammer
 * added RCS id
 *
 * Revision 1.1  2004-09-19 18:54:00+05:30  Cprogrammer
 * Initial revision
 *
 */

#include "taia.h"
#include "timestamp.h"

static char     hex[] = "0123456789abcdef";

void
timestamp(char s[TIMESTAMP])
{
	struct taia     now;
	char            nowpack[TAIA_PACK];
	int             i;

	taia_now(&now);
	taia_pack(nowpack, &now);

	s[0] = '@';
	for (i = 0; i < 12; ++i)
	{
		s[i * 2 + 1] = hex[(nowpack[i] >> 4) & 15];
		s[i * 2 + 2] = hex[nowpack[i] & 15];
	}
}

void
getversion_timestamp_c()
{
	const char     *x = "$Id: timestamp.c,v 1.4 2026-11-13 21:22:32+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
