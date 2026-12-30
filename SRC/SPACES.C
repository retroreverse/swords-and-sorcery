/***************************************************************************
 *                                                                         *
 *   SPACES.C                                                              *
 *                                                                         *
 *   One of the library helpers of Swords & Sorcery.  spaces() gives a     *
 *   cleared piece of spr2()'s string ring, to build a text in.            *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Returns a cleared buffer of n bytes (at most 2048) in spr2()'s ring.  The
place is claimed by formatting that many blanks, which are then zeroed.
Original address: 9:019F.
*/
char* spaces(       /* cleared buffer in the string ring    */
             int n) /*   its size in bytes                  */
{
  char* p;
  char* buf;

  p = buf = spr2("%*s", min(0x800, n), "");
  while (n-- > 0) {
    *p++ = '\0';
  }
  return (buf);
}
