/***************************************************************************
 *                                                                         *
 *   MSGUTIL.C                                                             *
 *                                                                         *
 *   Formatted-output helpers for Swords & Sorcery.  xprf() and xprfmsg() are*
 *   the module's own versions of prf() and prfmsg(): they format text     *
 *   into the kernel's output buffer (prfptr) so that the next outprf()    *
 *   sends it to the player's screen.  Each one collects its variable      *
 *   arguments and hands them to vprf() or vprfmsg(), which do the work.   *
 *   Every output goes through regguard() first, the library's check       *
 *   that the module's registration state is intact.                       *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
The module's own prfmsg(): puts a message of the .MSG file, with its
arguments, into the kernel's output buffer.  It goes through vprfmsg() and
vprf(), so the registration guard runs on every message.
Original address: 9:0736.
*/
void xprfmsg(           /* prfmsg() with registration check     */
             int msgno, /*   message number in the .MSG file    */
             ...)       /*   arguments for the message's %s etc */
{
  va_list ap;

  /* the arguments after msgno are passed on as a list */
  va_start(ap, msgno);
  vprfmsg(msgno, ap);
}

/*
The module's own prf(): formats text into the kernel's output buffer
through vprf(), so the registration guard runs on every call.
Original address: 9:075D.
*/
void xprf(           /* prf() with registration check        */
          char* fmt, /*   printf-style format                */
          ...)       /*   arguments for the format           */
{
  va_list ap;

  /* the arguments after fmt are passed on as a list */
  va_start(ap, fmt);
  vprf(fmt, ap);
}

/*
Formats text into the kernel's output buffer and moves the buffer
pointer past it, like prf() does.  Called by xprf() and vprfmsg().
regguard() runs first, on every call.
Original address: 9:0787.
*/
void vprf(            /* format into the output buffer        */
          char* fmt,  /*   printf-style format                */
          va_list ap) /*   the caller's arguments             */
{
  /* the registration guard runs on every call */
  regguard();
  /* format into the kernel's output buffer */
  vsprintf(prfptr, fmt, ap);
  /* and move the buffer pointer past the text */
  prfptr += strlen(prfptr);
}

/*
Takes message number msgno from the module's message file and formats it
with the caller's arguments into the output buffer (through vprf()).
Original address: 9:07DC.
*/
void vprfmsg(            /* vprf() of a message from the .MSG    */
             int msgno,  /*   message number in the .MSG file    */
             va_list ap) /*   the caller's arguments             */
{
  /* the message text is the format */
  vprf(getmsg(msgno), ap);
}
