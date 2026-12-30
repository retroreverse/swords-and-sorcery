/***************************************************************************
 *                                                                         *
 *   STAMP.C                                                               *
 *                                                                         *
 *   Writes the registration record into LOGSAS.DLL after the link.        *
 *                                                                         *
 *   Logicom stamped every copy it shipped: the DOS stub that the linker   *
 *   puts at the front of a DLL ends in "Microsoft Windows", and in the    *
 *   released file these 17 bytes hold "Windows.", the end mark of the     *
 *   text and a record of six bytes.  regcheck() (REGCHK.C) reads that     *
 *   record back from the DLL.  The linker cannot write it, so this        *
 *   program does.  It first checks that the bytes it replaces are the     *
 *   linker's own, and stops if they are not.                              *
 *                                                                         *
 *   Logicom's own program is not known; this one was written to do the    *
 *   same work.                                                            *
 *                                                                         *
 *   Usage:  STAMP FILE.DLL                                                *
 *                                                                         *
 **************************************************************************/

#include <stdio.h>
#include <string.h>

#define STAMPOFF 0x6FL       /* place of the stamp in the file             */
#define STAMPLEN 17          /* its length                                 */

#define KIND     2           /* kind of copy: asks for an activation code  */
#define EDITION  2           /* edition: number of players                 */
#define NUMBER   0L          /* registration number or date: not used      */

#define KINDMASK 0x0A0A      /* regcheck()'s mask of the first word        */
#define NUMMASK  0x0A0A0A0AL /* regcheck()'s mask of the long after it     */

struct stamp {               /* what the stamp consists of                 */
  char text[11];             /*   rest of the stub's text                  */
  int kind;                  /*   kind of copy and edition, masked         */
  long number;               /*   registration number or date, masked      */
};

int main(int argc, char *argv[])
{
  FILE *fp;
  char linked[STAMPLEN];
  struct stamp stamp;

  if (argc != 2) {
    printf("usage: STAMP FILE.DLL\n");
    return (1);
  }
  if ((fp = fopen(argv[1], "r+b")) == NULL) {
    printf("STAMP: cannot open %s\n", argv[1]);
    return (1);
  }
  /* only a file fresh from the linker is stamped */
  if (fseek(fp, STAMPOFF, SEEK_SET) != 0 ||
      fread(linked, 1, STAMPLEN, fp) != STAMPLEN ||
      memcmp(linked, "Microsoft Windows", STAMPLEN) != 0) {
    printf("STAMP: %s does not hold the linker's stub\n", argv[1]);
    fclose(fp);
    return (1);
  }
  memcpy(stamp.text, "Windows.\r\n$", sizeof(stamp.text));
  stamp.kind = ~(((KIND << 8) + EDITION) ^ KINDMASK);
  stamp.number = ~(NUMBER ^ NUMMASK);
  if (fseek(fp, STAMPOFF, SEEK_SET) != 0 ||
      fwrite(&stamp, 1, STAMPLEN, fp) != STAMPLEN) {
    printf("STAMP: cannot write %s\n", argv[1]);
    fclose(fp);
    return (1);
  }
  fclose(fp);
  printf("%s stamped\n", argv[1]);
  return (0);
}
