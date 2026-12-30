/***************************************************************************
 *                                                                         *
 *   SHOWFILE.C                                                            *
 *                                                                         *
 *   Paged display of a text file for Swords & Sorcery.  showopen() opens the*
 *   file and starts the display, showpage() sends as much of it as the    *
 *   player's output buffer will take, and closefile() closes it again.    *
 *   readline() reads one line at a time, treating CR, LF or CR LF as      *
 *   the end of a line.                                                    *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*--- prototypes of the file's own (STATIC) functions ---------------------*/

STATIC int readline(char* buf, int size, FILE* fp);

/*
Opens the named file for reading.  When it opens, the status code 0xF0 is
injected into the player's channel (btuinj(), the "cycle again" status
that makes the kernel call the state routine once more) and cncall() runs
the rest of the input line, so that showpage() is reached on the next cycle.

Returns the open file, or NULL when it cannot be opened.
Original address: 9:02A5.
*/
FILE* showopen(            /* open a text file for paged display   */
               char* name) /*   path of the file                   */
{
  FILE* fp;

  /* the file opened */
  if ((fp = fopen(name, "rb")) != NULL) {
    /* make the channel call for the first page */
    btuinj(usrnum, 0xF0);
    /* the rest of the command line is not used */
    cncall();
  }
  return (fp);
}

/*
Sends the next page of the open file.  Nothing is sent unless the player's
output buffer is empty (btuoba() equals outbsz-1); at most 1024 bytes are
queued, a line at a time
(each line goes through xprf() as its own format string, so a % in the file
is read as a format code).  When the file has run out and nothing was
queued, the file is closed and 0 is returned; otherwise the page is sent
and 1 is returned, so that the caller keeps going.
Original address: 9:02EE.
*/
int showpage(            /* send the next page of the file       */
             FILE** fpp) /*   the open file (closed at its end)  */
{
  char line[0x80];
  int n, room;

  /* send only when the output buffer is empty */
  if ((room = btuoba(usrnum)) == outbsz - 1) {
    if ((room = (room < 0x400 ? room : 0x400)) > 0x80) {
      /* fill the output buffer with lines of the file */
      clrprf();
      do {
        if ((n = readline(line, 0x80, *fpp)) == 0) {
          break;
        }
        xprf(line);
        room -= n;
      } while (room > 0x80);
      /* nothing was read: the file is finished */
      if (*prfbuf == '\0') {
        closefile(fpp);
        return (0);
      }
      /* send the page */
      outprf(usrnum);
    }
  }
  /* ask for the next page */
  btuinj(usrnum, 0xF0);
  return (1);
}

/*
Closes the file *fpp points to, if it is open, and sets the handle to NULL
so that a second call does nothing.
Original address: 9:03BD.
*/
void closefile(            /* close a file and forget the handle   */
               FILE** fpp) /*   handle to close, set to NULL       */
{
  if (*fpp != NULL) {
    fclose(*fpp);
    *fpp = NULL;
  }
}

/*
Reads one line of at most size-1 characters into buf and ends it with a
NUL.  A CR, an LF-less CR or a CR LF pair ends the line and is stored as a
single CR; the end of the file also ends it.

Returns the number of characters stored, so 0 means the end of the file.
Original address: 9:03F5.
*/
STATIC int readline(           /* read one line, CR/LF/CRLF ends it    */
                    char* buf, /*   where the line is built            */
                    int size,  /*   size of buf                        */
                    FILE* fp)  /*   file to read                       */
{
  int n, c;

  /* nothing read yet */
  n = 0;
  while (n < size - 1) {
    /* end of file ends the line */
    if ((c = fgetc(fp)) == EOF) {
      break;
    }
    /* CR ends the line; a LF after it is part of it */
    if (c == '\r') {
      if ((c = fgetc(fp)) != '\n') {
        /* something else after the CR belongs to the next line */
        ungetc(c, fp);
      }
      buf[n++] = '\r';
      break;
    }
    buf[n++] = c;
  }
  /* end the text */
  buf[n] = '\0';
  return (n);
}
