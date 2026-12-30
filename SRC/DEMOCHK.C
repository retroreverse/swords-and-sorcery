/***************************************************************************
 *                                                                         *
 *   DEMOCHK.C                                                             *
 *                                                                         *
 *   The demo test of Swords & Sorcery: tells whether a user of an         *
 *   unregistered copy is held to the demo limits.                         *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Whether the limits of the demo hold for the user of a channel: the copy is
not registered and the user does not hold flag 8 of the user record.
Original address: 9:0800.
*/
int demochk(          /* do the demo limits hold?              */
            int chan) /*   channel of the user                 */
{
  if (regdemo && !(user[chan].flags & 8L)) {
    return (1);
  }
  return (0);
}
