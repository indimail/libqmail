/*
 * $Log: fmt_html.c,v $
 * Revision 1.1  2026-11-13 21:23:24+05:30  Cprogrammer
 * Fix warnings from -Wextra
 *
 * Revision 1.1  2020-09-30 09:16:27+05:30  Cprogrammer
 * Initial revision
 *
 */
#include "fmt.h"
#include "textcode.h"
#include "str.h"

size_t
fmt_html(char *dest, const char *src, size_t len)
{
	register const unsigned char *s = (const unsigned char *) src;
	size_t          written = 0, i;
	const char     *seq;

	for (i = 0; i < len; ++i) {
		switch (s[i])
		{
		case '&':
			seq = "&amp;";
			goto doit;
		case '<':
			seq = "&lt;";
			goto doit;
		case '>':
			seq = "&gt;";
			goto doit;
		case '\n':
			if (i < len && s[i + 1] == '\n') {
				seq = "<p>";
				++i;
			} else
				seq = "<br>";
		  doit:
			written += fmt_str(dest ? dest + written : 0, (char *) seq);
			break;
		default:
			if (dest)
				dest[written] = s[i];
			++written;
			break;
		}
		/*- in case someone gives us malicious input */
		if (written > ((size_t) -1) / 2)
			return (size_t) -1;
	}
	return written;
}

void
getversion_fmt_html_c()
{
	const char     *x = "$Id: fmt_html.c,v 1.1 2026-11-13 21:23:24+05:30 Cprogrammer Exp mbhangui $";

	(void) x;
}
