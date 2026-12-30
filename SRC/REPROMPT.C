/***************************************************************************
 *                                                                         *
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   Message helper for Swords & Sorcery.  msgreprompt() sends a message from*
 *   the .MSG file and then puts the player back at the prompt of the      *
 *   state he is in.                                                       *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Sends message number msgno (with its arguments) to the player, then
re-displays the prompt of his current substate and runs cncall(), the
kernel's check for pending input.
Original address: 9:01F4.
*/
void msgreprompt(           /* send a message, then re-prompt       */
                 int msgno, /*   message number in the .MSG file    */
                 ...)       /*   arguments for the message's %s etc */
{
  va_list ap;

  va_start(ap, msgno);
  vprfmsg(msgno, ap);
  showprompt(usrptr->substt);
  cncall();
}
