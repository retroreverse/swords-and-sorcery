/***************************************************************************
 *                                                                         *
 *   RANDOM.C                                                              *
 *                                                                         *
 *   Random numbers for Swords & Sorcery.  A linear congruential generator *
 *   keeps its state in one long seed.  rndint() and rndlong() return a    *
 *   number in a range, using the high part of the seed.  The seed starts  *
 *   from the clock the first time a number is asked for.  Every draw      *
 *   goes through regguard() first, the library's check that the           *
 *   module's registration state is intact.                                *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "sas.h"

unsigned long seed; /* generator state (zero until first use) */

/*--- prototypes of the file's own (STATIC) functions ---------------------*/

STATIC void rndnext(void);

/*
Returns a random int from lo to hi inclusive.  If lo is above hi the range
is empty and lo comes back.  The high word of the seed picks the value.
Original address: 9:046D.
*/
int rndint(        /* random int in [lo, hi]               */
           int lo, /*   lowest value                       */
           int hi) /*   highest value                      */
{
  rndnext();
  if (lo > hi) {
    return (lo);
  }
  return ((unsigned)(seed >> 16) % (unsigned)(hi + 1 - lo) + lo);
}

/*
Returns a random long from lo to hi inclusive; lo comes back when lo is
above hi.
Original address: 9:04A0.
*/
long rndlong(         /* random long in [lo, hi]              */
             long lo, /*   lowest value                       */
             long hi) /*   highest value                      */
{
  rndnext();
  if (lo > hi) {
    return (lo);
  }
  return (seed % (unsigned long)(hi + 1 - lo) + lo);
}

/*
Moves the generator on one step.  A zero seed first becomes the clock
plus one.  The step multiplies the seed by 0x278DDE6D, modulo 2^32, worked
out here in 16-bit pieces.
Original address: 9:04F2.
*/
STATIC void rndnext(void) /* advance the seed one step            */
{
  unsigned lo, mid, sum;

  /* the registration guard runs on every call */
  regguard();
  /* first call: start from the clock */
  if (seed == 0L) {
    seed = (long)now() + 1;
  }
  /* one step of a linear congruential generator, done on */
  lo = (unsigned)seed;
  mid = (unsigned)((0x278DL * lo) & 0xFFFFL) + (unsigned)((0xDE6DL * lo) >> 16);
  /* 16-bit halves (multiplier 0x278DDE6D) */
  sum = mid + (unsigned)((0xDE6DL * (seed >> 16)) & 0xFFFFL);
  /* the halves are put together again */
  seed = ((unsigned long)sum << 16) + ((0xDE6DL * lo) & 0xFFFFL);
}
