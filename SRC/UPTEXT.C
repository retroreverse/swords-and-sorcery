/***************************************************************************
 *                                                                         *
 *   UPTEXT.C                                                              *
 *                                                                         *
 *   uptext() turns     a text into capitals.                              *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*
Turns a text into capitals.
Original address: 9:0681.
*/
void uptext(         /* turn a text into capitals            */
            char* s) /*   the text                           */
{
  regguard();
  while (*s) {
    *s = toupper(*s);
    ++s;
  }
}
