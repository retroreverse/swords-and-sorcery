/***************************************************************************
 *                                                                         *
 *   REGCHK.C                                                              *
 *                                                                         *
 *   Registration check for Swords & Sorcery.  regcheck() decides whether this*
 *   copy of the module is registered, from three sources:                 *
 *                                                                         *
 *     - the activation code the sysop typed into the module's option      *
 *       (read from LOGSAS.MCV through stgopt());                          *
 *     - the registration number of the BBS (bturno), which is how a copy  *
 *       stamped for one system is recognised;                             *
 *     - six bytes the module reads back from its own file (LOGSAS.DLL,    *
 *       from file offset 0x7A on): a word and a long, each scrambled with *
 *       a fixed mask.  The word holds the kind of copy and its edition,   *
 *       the long holds a registration number or an expiry date.           *
 *                                                                         *
 *   makekey() works out the activation code that goes with a registration  *
 *   number and an edition; namehash() is its first step.  regguard() is    *
 *   called from the library's output and random-number routines, so that  *
 *   changing the state words afterwards stops the system.                 *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

/*--- the file's variables, in data-layout order (ds10:0000 on) -----------*/

/*
Everything from ds10:0000 to 0020 has an initialiser, so Borland C++ 3.1 keeps
these in source order.  regname has none and goes after them (ds10:0021).
*/

static int regseed = 0x95;          /* start value of the name hash         */
static char regbuf[9] = {0};        /* the 8-character key (ds10:0002)      */
static int regbusy = 0;             /* 1 while regcheck() is running        */
static int regstate = 0;            /* 0 = not checked, else kind + 1       */
static int regsave = 0;             /* copy of regstate, for regguard()     */
static int regmask1 = 0x0A0A;       /* mask of the stamped word             */
static long regmask2 = 0x0A0A0A0AL; /* mask of the stamped long             */
int regdemo = 1;                    /* 1 = not registered (demo limits)     */
int regedition = 0;                 /* edition: player limit, 0 = none      */
static int regseeds[3] = {0, 2, 8}; /* editions an activation code can name */
static char* regname;               /* module name given to regcheck()      */

/*--- prototypes of the file's own (STATIC) functions ---------------------*/

STATIC long namehash(char* name);

/*
Builds the activation code for a module name, a multiplier (the edition;
0 or less leaves the number alone) and a registration number.  The number
is mixed eight times with the hash of the name; then eight characters are
cut from it into regbuf: letters A to Z in positions 0, 5, 6 and 7 (I
becomes J and O becomes P, so the code cannot be misread), digits in
positions 1 to 4.

Returns regbuf.
Original address: 9:083E.
*/
STATIC char* makekey(             /* work out an activation code          */
                    char* name,  /*   module name                        */
                    int mult,    /*   edition multiplier                 */
                    long serial) /*   registration number                */
{
  int t;
  unsigned long n, h;
  int i;
  char c;

  /* start from the registration number, scaled by the edition */
  n = serial;
  if (mult > 0) {
    n = n * mult;
  }
  /* mix the number eight times with the name's hash, 4 bits each */
  h = namehash(name);
  for (i = 0; i < 8; i++) {
    n = n * ((h & 15) + 1);
    h >>= 4;
    t = (int)(n >> 28);
    n <<= 4;
    n += t;
  }
  /* cut eight characters from the number into regbuf */
  setmem(regbuf, 9, 0);
  for (i = 0; i < 8; i++) {
    switch (i) {
      case 0:
      case 5:
      case 6:
      case 7:
        /* a letter; I and O are replaced by J and P */
        c = n % 26 + 'A';
        switch (c) {
          case 'O':
            c = 'P';
            break;
          case 'I':
            c = 'J';
            break;
        }
        regbuf[i] = c;
        break;
      default:
        /* positions 1 to 4: a digit */
        regbuf[i] = n % 10 + '0';
        break;
    }
    n >>= 4;
  }
  return (regbuf);
}

/*
Hash of a module name: the characters up to the end or a '.', in upper
case, each folded into a 32-bit number that starts from the seed.
Original address: 9:0985.
*/
STATIC long namehash(            /* hash of a module name                */
                    char* name) /*   module name                        */
{
  char* p;
  int t;
  unsigned long h;

  /* start from the seed, spread over two bytes */
  h = ((long)regseed << 8 << 8) + ((long)regseed << 8);
  for (p = name; *p != '\0' && *p != '.'; p++) {
    /* fold in each character, upper case */
    h = h * (toupper(*p) + 1);
    t = (int)(h >> 28);
    h <<= 4;
    h += t;
  }
  return (h);
}

/*
Checks the registration of the module and sets the state words.  The
word at file offset 0x7A of the DLL has the kind of copy in its high byte
(0 stamped with a registration number, 1 dated, 2 asks for an activation
code) and the edition in its low byte; the long after it is the number or
the date.  A non-empty activation code in the option always means kind 2.

  kind 0: registered when the long is not zero and equals bturno;
  kind 1: registered while today's date is before the long;
  kind 2: registered when the code equals makekey() for the registration
          number and one of the editions in regseeds[]; that edition is
          kept.

Returns the state (kind + 1), or 0 when the file could not be read.
regdemo is left at 1 unless the copy is registered.
Original address: 9:0A39.
*/
int regcheck(            /* check the registration               */
             char* name, /*   module name (file base name)       */
             int keyopt) /*   number of the activation option    */
{
  int w;
  char mode;
  char* code;
  long v, serial;
  FILE* fp;
  int ok, i;

  /* mark the check as running, so regguard() stays quiet */
  regbusy = 1;
  ok = 0;
  regname = name;
  /* the activation code the sysop typed into the module's option */
  fp = opnmsg(spr2("%s.MCV", name));
  code = stgopt(keyopt);
  clsmsg(fp);
  /* the registration number of this BBS, then the DLL's own file */
  serial = atol(bturno);
  if (serial != 0L && (fp = fopen(spr2("%s.DLL", name), "rb")) != NULL) {
    if (fseek(fp, 0x7AL, 0) == 0) {
      if (fread(&w, 2, 1, fp) == 1) {
        /* unscramble the word: kind in the high byte */
        w = ~w;
        w ^= regmask1;
        mode = w >> 8;
        regedition = w & 0xFF;
        if (fread(&v, 4, 1, fp) == 1) {
          /* unscramble the long: number or date */
          v = ~v;
          v ^= regmask2;
          if (strlen(code) != 0) {
            mode = 2;
          }
          regstate = mode + 1;
          /* each kind of copy has its own test */
          switch (mode) {
            case 2:
              for (i = 0; i < 3; i++) {
                if (sameas(makekey(name, regseeds[i], serial), code)) {
                  ok = 1;
                  regedition = regseeds[i];
                  break;
                }
              }
              break;
            case 1:
              if (today() < (int)v) {
                ok = 1;
              }
              break;
            case 0:
              if (v != 0 && v == serial) {
                ok = 1;
              }
              break;
          }
        }
      }
    }
    fclose(fp);
  }
  /* leave the check; the state is now frozen for regguard() */
  regbusy = 0;
  regsave = regstate;
  regdemo = !ok;
  regguard();
  return (regstate);
}

/*
The guard.  While regcheck() is not running, regstate must be set and
must still equal the copy taken at the end of the check; if not, the
state words were changed behind the module's back and the system is shut
down.
Original address: 9:0C4F.
*/
void regguard(void) /* stop the system if the check is off  */
{
  if (regbusy == 0) {
    if (regstate == 0 || regstate != regsave) {
      catastro("%s: Registration Violation!", regname);
    }
  }
}
