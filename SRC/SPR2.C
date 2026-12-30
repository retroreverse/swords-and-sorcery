/***************************************************************************
 *                                                                         *
 *   SPR2.C                                                                *
 *                                                                         *
 *   One of the library helpers of Swords & Sorcery.  spr2() formats text into*
 *   a ring of string space, so that several results can be alive at once  *
 *   (as arguments of one call).  It goes through regguard() first, the    *
 *   library's check that the module's registration state is intact.       *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

int used;   /* bytes of the ring already handed out */
char* ring; /* start of the 4096-byte ring          */
char* cur;  /* where the next string will go        */

/*
Formats text printf-style into the ring and returns it.  The ring is
4096 bytes, allocated and cleared on the first call.  Each result takes
its length plus the end byte; when more than 2048 bytes are in use the
next result starts again at the front.
Original address: 9:05E1.
*/
char* spr2(           /* printf into the string ring          */
           char* fmt, /*   printf-style format                */
           ...)       /*   arguments for the format           */
{
  char* p;
  va_list ap;
  int n;

  /* the registration guard runs on every message */
  regguard();
  /* first call: get the ring of 4096 bytes */
  if (ring == NULL) {
    ring = alczer(0x1000);
    cur = ring;
    used = 0;
  }
  /* the text will start here */
  p = cur;
  va_start(ap, fmt);
  /* format it, with its end mark */
  n = vsprintf(cur, fmt, ap) + 1;
  used += n;
  /* more than half the ring used: start over at the top */
  if (used > 0x800) {
    cur = ring;
    used = 0;
  } else {
    /* otherwise the next text follows this one */
    cur += n;
  }
  return (p);
}
