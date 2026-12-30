/***************************************************************************
 *                                                                         *
 *   ANSIRSTR.C                                                            *
 *                                                                         *
 *   One of the library helpers of Swords & Sorcery.  ansirstrxf() runs the*
 *   kernel's rstrxf() with the user's page-break length set to            *
 *   "continuous" (CTNUOS) and puts the user's setting back afterwards.    *
 *   It goes through regguard() first, the library's check that the        *
 *   module's registration state is intact.                                *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Runs rstrxf() (the kernel's translation of the user's output stream)
with the screen-break length in the user's account set to CTNUOS (continuous
output, as the SDK's own sources do around rstrxf()), and puts the
user's own setting back afterwards.
Original address: 9:0594.
*/
void ansirstrxf(void) /* rstrxf() with page breaks off        */
{
  int saved;

  /* the registration guard runs on every call */
  regguard();
  /* keep the user's screen-break setting */
  saved = usaptr->scnbrk;
  /* continuous output: no page breaks */
  usaptr->scnbrk = CTNUOS;
  /* translate the output */
  rstrxf();
  /* put the setting back */
  usaptr->scnbrk = saved;
}
