/***************************************************************************
 *                                                                         *
 *   ERRMSG.C                                                              *
 *                                                                         *
 *   Fatal-error helper for Swords & Sorcery.  fatalmsg() writes the module's*
 *   name and the text into the output buffer and hands the buffer to      *
 *   catastro(), which shuts the system down.                              *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Fatal error: clears the output buffer, writes "<module name>: " and the
caller's text into it, and passes the whole buffer to catastro(), which
does not return.
Original address: 9:0234.
*/
void fatalmsg(           /* report a fatal error and shut down   */
              char* fmt, /*   printf-style format                */
              ...)       /*   arguments for the format           */
{
  va_list ap;

  /* the caller's arguments follow fmt */
  va_start(ap, fmt);
  /* begin a new output text */
  clrprf();
  /* with the module's name */
  xprf("%s: ", module[sasstate]->descrp);
  /* then the caller's text */
  vprf(fmt, ap);
  /* report it and shut the system down */
  catastro(prfbuf);
}
