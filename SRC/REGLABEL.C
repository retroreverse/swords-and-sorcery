/***************************************************************************
 *                                                                         *
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The registration label of Swords & Sorcery.  reglabel() gives the text*
 *   shown in the audit line at the end of the module's start-up: the      *
 *   version, then the edition (the player limit, or U for none), and      *
 *   "(Demo)" when the copy is not registered.                             *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Returns the label of this copy: "1.24-2(Demo)" or "1.24-U(Demo)" for a
copy that is not registered, "1.24-2" or "1.24-U" for a registered one
(2 stands for the edition number, U for no player limit).  The text lives
in spr2()'s ring buffer, so it is good until a few more strings are built.
Original address: 9:06B5.
*/
char* reglabel(void) /* label of this copy                   */
{
  /* a demo copy: say so in the label */
  if (regdemo) {
    /* the edition's player limit, or U for unlimited */
    if (regedition > 0) {
      return (spr2("%s-%d(Demo)", version, regedition));
    }
    return (spr2("%s-U(Demo)", version));
  }
  if (regedition > 0) {
    return (spr2("%s-%d", version, regedition));
  }
  return (spr2("%s-U", version));
}
