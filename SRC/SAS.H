/*--- limits ---------------------------------------------------------------*/

#define NAMSIZ     21    /* a character's name                        */
#define NSTATS     7     /* strength ... speed                        */
#define NPOINTS    3     /* hit, magic and endurance points           */
#define NCONDS     16    /* conditions a character can have           */
#define NHANDS     2     /* right, left                               */
#define NRINGS     8     /* rings worn                                */
#define NBELT      6     /* places on the belt                        */
#define NSACK      20    /* places in the sack                        */
#define NLOCKER    20    /* places in the locker                      */
#define NSPLBYT    8     /* bytes of a spell bit map                  */
#define NQUEUED    6     /* commands a player can type ahead          */
#define LINESIZ    79    /* one command                               */
#define NSEEN      7     /* names in the list beside the view         */
#define VIEWSIZ    9     /* rows and columns of the view              */
#define TEXTSIZ    2048  /* screen output collected in one round      */
#define NGROUND    20    /* items that can lie on one square          */
#define NMUSHLAND  6     /* regions where mushrooms grow              */
#define NCOMMANDS  46    /* commands of the players                   */
#define NINJCMDS   12    /* commands of the sysop                     */
#define NTOPICS    22    /* help topics                               */
#define NHIDEICONS 10    /* kinds of squares to hide behind           */
#define NDIRWORDS  20    /* words for the directions                  */
#define NAGES      5     /* names of ages                             */
#define NTITLES    12    /* titles of a class                         */
#define NSHOPS     7     /* shops                                     */
#define NSTOCK     16    /* kinds of goods in a shop                  */
#define NDOORS     20    /* open doors that will close                */
#define NATTACKS   6     /* natural attacks of a kind of NPC          */
#define NSAYINGS   6     /* lines an NPC says by itself               */
#define NBONUS     5     /* changes an enchanted item can make        */
#define NGROUNDS   10    /* kinds of squares an NPC walks on          */
#define NACTIVE    100   /* spells active on characters               */
#define NMAPFX     100   /* spells active on the map                  */
#define NAMELEN    78    /* longest word or name typed                */
#define LEFTHAND   1     /* the last of the two hands                 */
#define HELLOSIZ   641   /* the sysop's welcome                       */
#define USRRECLEN  2034  /* the Btrieve record of a user              */
#define MCF_SURCHG 0x1   /* sasmisc.flags: the surcharge hours are on */

/*--- conditions ----------------------------------------------------------*/

#define CND_POISONED    1
#define CND_DISEASED    2
#define CND_CURSED      3
#define CND_PARALYZED   4
#define CND_SLEEPING    5
#define CND_WEAK        6
#define CND_UNCONSCIOUS 7
#define CND_STUNNED     8
#define CND_BLIND       9
#define CND_DEAF        10
#define CND_DRUNK       11
#define CND_DEAD        12
#define CND_PETRIFIED   13
#define CND_FROZEN      14
#define CND_ERADICATED  15

/*--- kinds of points -----------------------------------------------------*/

#define PTS_HIT         0
#define PTS_MAGIC       1
#define PTS_ENDUR       2

/*--- statistics ----------------------------------------------------------*/

#define STA_STR         0
#define STA_DEX         1
#define STA_INT         2
#define STA_PER         3
#define STA_CON         4
#define STA_LUCK        5
#define STA_SPEED       6

/*--- what an enchanted item changes: struct bonus ------------------------*/

#define BON_STATS       1
#define BON_POINTS      9
#define BON_PROT        12
#define BON_TOHIT       13
#define BON_DAMAGE      14

/*--- classes of the players ----------------------------------------------*/

#define CLS_FIGHTER     1
#define CLS_MAGE        2
#define CLS_CLERIC      3
#define CLS_THIEF       4

/*--- alignments ----------------------------------------------------------*/

#define ALN_GOOD        0
#define ALN_NEUTRAL     1
#define ALN_CHAOTIC     2
#define ALN_EVIL        3

/*--- sexes ---------------------------------------------------------------*/

#define SEX_NONE        0
#define SEX_MALE        1
#define SEX_FEMALE      2

/*--- races ---------------------------------------------------------------*/

#define RAC_HUMAN       1
#define RAC_DWARF       2
#define RAC_ELF         3
#define RAC_GNOME       4
#define RAC_HALFLING    5

/*--- kinds of items ------------------------------------------------------*/

#define ITK_WEAPON      1
#define ITK_BOW         2
#define ITK_ARMOR       3
#define ITK_SHIELD      4
#define ITK_ROBE        5
#define ITK_BOOK        6
#define ITK_SCROLL      7
#define ITK_GEM         8
#define ITK_POTION      9
#define ITK_CORPSE      10

/*--- items the code asks for: index in items[] ---------------------------*/

#define ITM_SILVER        1
#define ITM_GOLD          2
#define ITM_BOTTLE1       46
#define ITM_BOTTLE2       47
#define ITM_BOTTLE3       48
#define ITM_BOTTLE4       49
#define ITM_MUG1          50
#define ITM_MUG2          51
#define ITM_MUG3          52
#define ITM_SPELLBOOK     53
#define ITM_SCROLL        55
#define ITM_WATER         56
#define ITM_SALTWATER     57
#define ITM_ALE           58
#define ITM_WINE          59
#define ITM_COFFEE        60
#define ITM_HEALING       61
#define ITM_STRENGTH      62
#define ITM_CUREPOISON    63
#define ITM_CUREDISEASE   64
#define ITM_MUSHROOM1     65
#define ITM_MUSHROOM2     66
#define ITM_MUSHROOM3     67
#define ITM_MUSHROOM4     68
#define ITM_MUSHROOM5     69
#define ITM_ROBE          71
#define ITM_LEATHER       73
#define ITM_DAGGER        99
#define ITM_SHORTSWORD    118
#define ITM_STAFF         121
#define ITM_ARROW         128
#define ITM_DOZENARROWS   129
#define ITM_CORPSE        130
#define ITM_STATUE        131
#define ITM_FROZEN        132
#define ITM_BONES         133
#define ITM_RING1         134
#define ITM_RING2         135

/*--- directions ----------------------------------------------------------*/

#define DIR_NORTH       1
#define DIR_SOUTH       2
#define DIR_EAST        3
#define DIR_WEST        4
#define DIR_NORTHEAST   5
#define DIR_NORTHWEST   6
#define DIR_SOUTHEAST   7
#define DIR_SOUTHWEST   8
#define DIR_UP          9
#define DIR_DOWN        10

/*--- results of an attack: tohit() ---------------------------------------*/

#define RES_MISSED      0
#define RES_NOEFFECT    1
#define RES_DODGED      2
#define RES_AURA        3
#define RES_SHIELD      4
#define RES_PARRIED     5
#define RES_ARMOR       6
#define RES_HIT         7
#define RES_DOUBLE      8

/*--- shops ---------------------------------------------------------------*/

#define SHP_WEAPONS     2
#define SHP_ARMOR       3
#define SHP_GENERAL     4
#define SHP_GEMS        5
#define SHP_POTIONS     6
#define SHP_HIDES       7

/*--- spells: index in spells[] -------------------------------------------*/

#define SPL_TRANSCRIBE          0
#define SPL_FIREBOLT            1
#define SPL_AURASHIELD          2
#define SPL_FEATHERFALL         3
#define SPL_SPEAROFICE          4
#define SPL_FIREBALL            5
#define SPL_WALLOFFLAMES        6
#define SPL_DARKNESS            7
#define SPL_WAKEOFFEAR          8
#define SPL_CONEOFFLAMES        9
#define SPL_ICESTORM            10
#define SPL_WIZARDEYE           11
#define SPL_DETECTINVISIBILITY  12
#define SPL_FIREBLAST           13
#define SPL_CLOAKOFINVISIBILITY 14
#define SPL_HOLYAURA            15
#define SPL_CUREWOUNDS          16
#define SPL_BLESS               17
#define SPL_CUREPOISON          18
#define SPL_CUREDISEASE         19
#define SPL_CLOAKOFDARKNESS     20
#define SPL_CUREPARALYSIS       21
#define SPL_BEFRIEND            22
#define SPL_STONETOFLESH        23
#define SPL_RESURRECT           24

/*--- squares the code asks for: legend records of SAS.MAP ----------------*/

#define ICO_OPENDOOR1     4
#define ICO_OPENDOOR2     5
#define ICO_OPENDOOR3     6
#define ICO_OPENDOOR4     7
#define ICO_OPENDOOR5     8
#define ICO_OPENDOOR6     9
#define ICO_SHUTDOOR1     10
#define ICO_SHUTDOOR2     11
#define ICO_SHUTDOOR3     12
#define ICO_SHUTDOOR4     13
#define ICO_SHUTDOOR5     14
#define ICO_SHUTDOOR6     15
#define ICO_STAIRSUP      16
#define ICO_STAIRSDN      17
#define ICO_TREE1         22
#define ICO_TREE2         23
#define ICO_TREE3         26
#define ICO_ALTAR1        28
#define ICO_ALTAR2        29
#define ICO_COUNTER1      34
#define ICO_COUNTER2      35
#define ICO_BEHINDCTR     36
#define ICO_LOCKERS       38
#define ICO_SECRETDOOR    55
#define ICO_SECRETOPEN    56
#define ICO_OCEANBOTTOM   79

/*--- fields of the character generator -----------------------------------*/

#define GEN_RACE        1
#define GEN_SEX         6
#define GEN_ALIGN       8
#define GEN_SWAP        11
#define GEN_CLASS       18
#define GEN_ACCEPT      22
#define GEN_ROLL        23
#define GEN_SELECT      24
#define GEN_STATS       25

/*--- an item: in a hand, a sack, a locker, a shop or on the ground --------*/

struct sasitem { /* 20 bytes                                  */
  int type;      /* +0x00 index in items[], 0 = none          */
  long value;    /* +0x02 value, or length of effect          */
  int qty;       /* +0x06 how many                            */
  int spell;     /* +0x08 scroll: the spell written on it     */
  long owner;    /* +0x0A id of the owner or of the corpse    */
  int inside;    /* +0x0E item type a container holds         */
  long flags;    /* +0x10 ITF_... flags                       */
};

/*--- a condition: poison, blindness ... -----------------------------------*/

struct sascond { /* 12 bytes                                  */
  int cond;      /* +0x00 CND_... number, 0 = none            */
  int delay;     /* +0x02 rounds before it begins             */
  int rounds;    /* +0x04 rounds it lasts, -1 = for ever      */
  int amount;    /* +0x06 points lost every time              */
  int every;     /* +0x08 rounds between two times            */
  int wait;      /* +0x0A rounds until the next time          */
};

/*--- a character, player or not -------------------------------------------*/

struct sasplr {                  /* 1173 bytes                        */
  char name[NAMSIZ];             /* +0x000 name                       */
  int class;                     /* +0x015 CLS_... , below 0 for NPCs */
  int level;                     /* +0x017 experience level           */
  long exp;                      /* +0x019 points above the level     */
  int chan;                      /* +0x01D channel, below 0 for NPCs  */
  long id;                       /* +0x01F serial number              */
  int sex;                       /* +0x023 1 = male, 2 = female       */
  int race;                      /* +0x025 race, 0 = not a person     */
  int align;                     /* +0x027 ALN_... alignment          */
  long age;                      /* +0x029 age in rounds              */
  long gold;                     /* +0x02D gold carried               */
  int x;                         /* +0x031 position on the map        */
  int y;                         /* +0x033                            */
  int z;                         /* +0x035 level, 0 = ground          */
  int plane;                     /* +0x037 copied with the position   */
  int facing;                    /* +0x039 DIR_... it looks to        */
  struct sascond conds[NCONDS];  /* +0x03B conditions                 */
  int stats[NSTATS];             /* +0x0FB STA_... strength ...       */
  int pts[NPOINTS][2];           /* +0x109 PTS_... hit points ...     */
  struct sasitem hands[NHANDS];  /* +0x115 right and left hand        */
  struct sasitem worn[2];        /* +0x13D                            */
  struct sasitem robe;           /* +0x165                            */
  struct sasitem armor;          /* +0x179                            */
  struct sasitem head;           /* +0x18D                            */
  struct sasitem neck;           /* +0x1A1                            */
  struct sasitem feet;           /* +0x1B5                            */
  struct sasitem gloves;         /* +0x1C9                            */
  struct sasitem rings[NRINGS];  /* +0x1DD                            */
  struct sasitem belt[NBELT];    /* +0x27D                            */
  struct sasitem sack[NSACK];    /* +0x2F5                            */
  char spells[NSPLBYT];          /* +0x485 bit map: spells learned    */
  int drown;                     /* +0x48D rounds under water         */
  int dead;                      /* +0x48F rounds left as a soul      */
  int murders;                   /* +0x491 good characters slain      */
  int flags;                     /* +0x493 PLF_... flags              */
};

/*--- one line of the list of characters beside the view -------------------*/

struct seen {              /* 14 bytes                                  */
  char letter;             /* +0x0 its letter in the view, 0 = free     */
  char shown;              /* +0x1 letter on the screen                 */
  int row;                 /* +0x2 line of the list                     */
  struct sasplr *plr;      /* +0x4 the character                        */
  int count;               /* +0x8 how many alike stand there           */
  int stars;               /* +0xA stars of health                      */
  int flags;               /* +0xC SEE_... flags                        */
};

/*--- a user: the Btrieve record (2034 bytes) and the rest of the VDA ------*/

struct sasusr {                      /* 5136 bytes                      */
  char userid[30];                   /* +0x0000 key 0                   */
  struct sasplr plr;                 /* +0x001E the character           */
  struct sasitem locker[NLOCKER];    /* +0x04B3 locker                  */
  long lkrgold;                      /* +0x0643 gold in the locker      */
  char spare[425];                   /* +0x0647 room in the record      */
  int opts;                          /* +0x07F0 OPT_... options         */
  char deflt;                        /* +0x07F2 default answer          */
  int count;                         /* +0x07F3 pause left, rank        */
  FILE *fp;                          /* +0x07F5 file being shown        */
  int inpcol;                        /* +0x07F9 characters typed        */
  int swapfld;                       /* +0x07FB statistic to swap       */
  int genfld;                        /* +0x07FD field of the generator  */
  int nqueue;                        /* +0x07FF commands waiting        */
  char queue[NQUEUED][LINESIZ];       /* +0x0801 the commands            */
  char lastcmd[LINESIZ];              /* +0x09DB for "repeat"            */
  char viewchr[VIEWSIZ][VIEWSIZ*2];  /* +0x0A2A view on the screen      */
  char viewclr[VIEWSIZ][VIEWSIZ*2];  /* +0x0ACC colours of the view     */
  char out[TEXTSIZ];                  /* +0x0B6E output of the round     */
  int terrain[3];                    /* +0x136E last terrain described  */
  struct seen seen[NSEEN];           /* +0x1374 characters in sight     */
  char ready[NSPLBYT];               /* +0x13D6 bit map: spells ready   */
  long shexp;                        /* +0x13DE experience shown        */
  int shlevel;                       /* +0x13E2 level shown             */
  long shgold;                       /* +0x13E4 gold shown              */
  int shcond;                        /* +0x13E8 condition shown         */
  int shpts[NPOINTS][2];             /* +0x13EA points shown            */
  int color;                         /* +0x13F6 colour, -1 = unknown    */
  int page;                          /* +0x13F8 page of the open book   */
  int lastitm;                       /* +0x13FA item "it" means         */
  int qty;                           /* +0x13FC quantity typed          */
  int msgrow;                        /* +0x13FE next message line       */
  int msgtime;                       /* +0x1400 rounds till erased      */
  int fought;                        /* +0x1402 rounds till exit        */
  long rnkpos;                       /* +0x1404 Btrieve position        */
  long svflags;                      /* +0x1408 usrptr->flags           */
  long flags;                        /* +0x140C USF_... flags           */
};

/*--- key 2 of the users: the ranking ---------------------------------------*/

struct rankkey {   /* 6 bytes                                         */
  int cls;         /* +0x0 class                                      */
  long exp;        /* +0x2 total experience                           */
};

/*--- treasure: an item on the ground --------------------------------------*/

struct treasure {       /* 26 bytes                                  */
  int x;                /* +0x00 where                               */
  int y;                /* +0x02                                     */
  int z;                /* +0x04                                     */
  struct sasitem item;  /* +0x06 what                                */
};

/*--- a spell's effect on the map ------------------------------------------*/

struct mapfx {    /* 21 bytes                                         */
  char oldicon;   /* +0x00 icon under it                              */
  char icon;      /* +0x01 icon shown                                 */
  int x;          /* +0x02 centre                                     */
  int y;          /* +0x04                                            */
  int z;          /* +0x06                                            */
  int rounds;     /* +0x08 rounds left, 0 = free                      */
  int level;      /* +0x0A level of the caster                        */
  char rows[7];   /* +0x0C bit map of the squares, a byte per row     */
  int flags;      /* +0x13 CEL_... flags of the squares               */
};

/*--- a door that will close by itself -------------------------------------*/

struct opendoor {  /* 10 bytes                                        */
  int icon;        /* +0x0 icon of the open door, 0 = free            */
  int x;           /* +0x2                                            */
  int y;           /* +0x4                                            */
  int z;           /* +0x6                                            */
  int rounds;      /* +0x8 rounds left                                */
};

/*--- order of the characters in a round -----------------------------------*/

struct turn {  /* 4 bytes                                             */
  int who;     /* +0x0 channel + 1, or NPC number (below 0)           */
  int speed;   /* +0x2 its speed                                      */
};

/*--- a region where mushrooms grow ----------------------------------------*/

struct mushland {  /* 18 bytes                                        */
  int type;        /* +0x00 item type                                 */
  int z;           /* +0x02 level                                     */
  int x1;          /* +0x04 corners                                   */
  int y1;          /* +0x06                                           */
  int x2;          /* +0x08                                           */
  int y2;          /* +0x0A                                           */
  int max;         /* +0x0C most that can grow                        */
  int bunch;       /* +0x0E most on one square                        */
  int count;       /* +0x10 growing now                               */
};

/*--- the map file SAS.MAP -------------------------------------------------*/

struct maphdr {      /* 256 bytes                                     */
  char title[40];    /* +0x00                                         */
  int nicons;        /* +0x28 legend records                          */
  int levels;        /* +0x2A                                         */
  int width;         /* +0x2C                                         */
  int height;        /* +0x2E                                         */
  int below;         /* +0x30 levels below the ground                 */
  char spare[206];   /* +0x32                                         */
};

struct legend {         /* 1024 bytes: one kind of square              */
  char title[16];       /* +0x000                                      */
  char ascii[2];        /* +0x010 the two characters shown             */
  char ansi[2];         /* +0x012 the same for ANSI screens            */
  char color[2];        /* +0x014 colours                              */
  char here[6][81];     /* +0x016 text for who stands there            */
  char afar[3][81];     /* +0x1FC text for who sees it                 */
  char ground[41];      /* +0x2EF "the floor", "the grass" ...         */
  char hardness;        /* +0x318 index in breakpct[]                  */
  char spare[229];      /* +0x319                                      */
  int flags;            /* +0x3FE CEL_... flags                        */
};

struct icon {      /* 8 bytes: what is kept of a legend record         */
  char ascii[2];   /* +0x0                                             */
  char ansi[2];    /* +0x2                                             */
  char color[2];   /* +0x4                                             */
  int flags;       /* +0x6                                             */
};

struct mapbuf {         /* 1036 bytes: 32 x 32 squares in memory        */
  int z;                /* +0x000 level                                 */
  int col;              /* +0x002 block column, from 1                  */
  int row;              /* +0x004 block row, from 1                     */
  int width;            /* +0x006 columns used                          */
  int height;           /* +0x008 rows used                             */
  char cells[32][32];   /* +0x00A icons                                 */
  int changed;          /* +0x40A 1 = must be written                   */
};

/*--- the Btrieve record of the game itself (LOGSASMC.DAT) -----------------*/

struct sasmisc {     /* 1018 bytes                                     */
  char key[4];       /* +0x000 "key"                                   */
  char hello[641];   /* +0x004 the sysop's welcome                     */
  int time;          /* +0x285 time of day, 0 - 7199 rounds            */
  int day;           /* +0x287 day of the moon, 0 - 31                 */
  long lastid;       /* +0x289 serial number of the last character     */
  char spare[363];   /* +0x28D                                         */
  int flags;         /* +0x3F8 1 = the surcharge hours are on          */
};

/*--- races and classes ----------------------------------------------------*/

struct sasrace {   /* 12 bytes                                         */
  char *name;      /* +0x0 noun                                        */
  char *adj;       /* +0x4 adjective                                   */
  int size;        /* +0x8 room the body takes                         */
  int weight;      /* +0xA weight of the body                          */
};

struct sasclass {      /* 56 bytes                                      */
  char *name;          /* +0x00                                         */
  int expbase;         /* +0x04 experience for level 2                  */
  int hitdie;          /* +0x06 hit points for a level                  */
  char *titles[12];    /* +0x08 titles, see titlelvl[]                  */
};

/*--- commands -------------------------------------------------------------*/

struct injcmd {      /* 10 bytes: a sysop command                       */
  char *name;        /* +0x0                                            */
  int (*rou)();      /* +0x4                                            */
  int help;          /* +0x8 help message                               */
};

struct sascmd {      /* 16 bytes: a player's command                    */
  char *name;        /* +0x0                                            */
  int perm;          /* +0x4 0 always, 1 alive ... 3 sysop              */
  int cost;          /* +0x6 part of a round it takes                   */
  int (*rou)();      /* +0x8                                            */
  int help;          /* +0xC help message                               */
  int flags;         /* +0xE CMD_... flags                              */
};

struct sashelp {   /* 6 bytes: a help topic                             */
  char *name;      /* +0x0                                              */
  int help;        /* +0x4 help message                                 */
};

struct sasdir {    /* 6 bytes: a word for a direction                   */
  char *name;      /* +0x0                                              */
  int dir;         /* +0x4 DIR_...                                      */
};

/*--- spells ---------------------------------------------------------------*/

struct sasspell {    /* 22 bytes                                        */
  char *name;        /* +0x00                                           */
  char *words;       /* +0x04 what must be chanted                      */
  int descr;         /* +0x08 message: what it does                     */
  int level;         /* +0x0A level needed                              */
  int points;        /* +0x0C magic points                              */
  int (*rou)();      /* +0x0E                                           */
  int price;         /* +0x12                                           */
  int flags;         /* +0x14 SPF_... flags                             */
};

struct activspl {        /* 10 bytes: a spell on a character            */
  int spell;             /* +0x0 index in spells[]                      */
  int rounds;            /* +0x2 rounds left                            */
  int level;             /* +0x4 level of the caster                    */
  struct sasplr *plr;    /* +0x6 on whom, NULL = free                   */
};

/*--- item types -----------------------------------------------------------*/

struct itemtype {    /* 32 bytes                                        */
  char *name;        /* +0x00 [adjective] <noun>                        */
  char *plural;      /* +0x04                                           */
  int descr;         /* +0x08 message: description                      */
  int help;          /* +0x0A message: help                             */
  int size;          /* +0x0C                                           */
  int weight;        /* +0x0E                                           */
  long value;        /* +0x10 gold                                      */
  int maxqty;        /* +0x14 most in one hand                          */
  int kind;          /* +0x16 ITK_... kind                              */
  int sub;           /* +0x18 index in the table of its kind            */
  int bonus;         /* +0x1A index in bonuses[]                        */
  long flags;        /* +0x1C ITF_... flags                             */
};

struct booktype {  /* 4 bytes                                           */
  int first;       /* +0x0 message: first page                          */
  int last;        /* +0x2 message: last page                           */
};

struct weaptype {  /* 12 bytes                                          */
  int ndice;       /* +0x0 damage: number of dice                       */
  int sides;       /* +0x2 sides of a die                               */
  int plus;        /* +0x4 added                                        */
  int bash;        /* +0x6                                              */
  int cut;         /* +0x8                                              */
  int flags;       /* +0xA WPF_... flags                                */
};

struct armrtype {  /* 8 bytes                                           */
  int prot;        /* +0x0 protection                                   */
  int prot2;       /* +0x2                                              */
  int prot3;       /* +0x4                                              */
  int prot4;       /* +0x6                                              */
};

struct bonus {     /* 20 bytes: what an enchanted item changes          */
  int what[5];     /* +0x0 BON_... 1-7 statistics, 9-11 points ...      */
  int amount[5];   /* +0xA                                              */
};

/*--- NPC types ------------------------------------------------------------*/

struct npctype {      /* 134 bytes                                      */
  char *name;         /* +0x00                                          */
  char *plural;       /* +0x04                                          */
  int descr;          /* +0x08 message: description                     */
  int help;           /* +0x0A message: help                            */
  int align;          /* +0x0C alignment                                */
  int age;            /* +0x0E age, -1 = any                            */
  int sex;            /* +0x10                                          */
  int race;           /* +0x12 0 = not a person                         */
  int class;          /* +0x14                                          */
  int stats[NSTATS];  /* +0x16 0 = roll                                 */
  int level;          /* +0x24                                          */
  int moves;          /* +0x26 steps in a round                         */
  int nattack;        /* +0x28 natural attacks in a round               */
  int mixpct;         /* +0x2A chance to pick them at random            */
  int spcpct;         /* +0x2C chance of the special attack             */
  int spcwait;        /* +0x2E rounds between two special attacks       */
  int attack;         /* +0x30 index in attacks[]                       */
  int walkpct;        /* +0x32 chance to wander                         */
  int chatter;        /* +0x34 index in chatters[]                      */
  int answers[5];     /* +0x36 what it says to a customer               */
  int fleepct;        /* +0x40 chance to flee                           */
  int fleewhen;       /* +0x42 when hurt this much                      */
  int magic;          /* +0x44 only weapons this good hurt it           */
  int handpct[2];     /* +0x46 chance to hold something                 */
  int handitm[2][5];  /* +0x4A one of these                             */
  int armrpct;        /* +0x5E chance to wear armor                     */
  int armritm[3];     /* +0x60 one of these                             */
  int robepct;        /* +0x66 chance to wear a robe                    */
  int robeitm[3];     /* +0x68 one of these                             */
  int hide;           /* +0x6E item made of its skin                    */
  int prot;           /* +0x70 natural protection                       */
  int hitlow;         /* +0x72 hit dice, from                           */
  int hithigh;        /* +0x74 to                                       */
  int hitdice;        /* +0x76 further dice                             */
  int hitside;        /* +0x78 with so many sides                       */
  int size;           /* +0x7A room the body takes                      */
  int weight;         /* +0x7C weight of the body                       */
  int shop;           /* +0x7E SHP_... shop it keeps                    */
  int sells;          /* +0x80 item it peddles                          */
  int buys;           /* +0x82                                          */
  int flags;          /* +0x84 NTF_... flags                            */
};

struct attack {       /* 128 bytes: natural attacks, the 6th is special */
  int hitmsg[6];      /* +0x00 messages                                 */
  int missmsg[6];     /* +0x0C                                          */
  int low[6];         /* +0x18 damage, from                             */
  int high[6];        /* +0x24 to                                       */
  int kind[12];       /* +0x30                                          */
  long flags[6];      /* +0x48 ATF_... flags                            */
  int effect[NCONDS]; /* +0x60 for each condition, index in atkfx[]     */
};

struct atkfx {   /* 16 bytes: how an attack brings a condition           */
  int pct;       /* +0x0 chance                                          */
  int amount;    /* +0x2 points lost every time                          */
  int low;       /* +0x4 rounds, from                                    */
  int high;      /* +0x6 to                                              */
  int unused[3]; /* +0x8                                                 */
  int flags;     /* +0xE 1 = nobody can resist                           */
};

struct chatter {  /* 64 bytes: what an NPC says by itself                */
  int pct;        /* +0x00 chance to begin                               */
  int say[6];     /* +0x02 messages, below 0 = wait so many rounds       */
  int noise[6];   /* +0x0E messages: sounds                              */
  int from[6];    /* +0x1A the sound is heard from so far                */
  int to[6];      /* +0x26 to so far                                     */
  int flags[6];   /* +0x32 CHF_... flags                                 */
  int random;     /* +0x3E 1 = in any order                              */
};

/*--- a kind of NPC in its part of the map ---------------------------------*/

struct npcgroup {   /* 52 bytes: from grouptbl[] and LOGSAS.CFG          */
  int type;         /* +0x00 NPC type, from 1                            */
  int max;          /* +0x02 most of them                                */
  int pct;          /* +0x04 chance that several come                    */
  int bunch;        /* +0x06 most that come together                     */
  int count;        /* +0x08 how many there are                          */
  int x;            /* +0x0A where they come from                        */
  int y;            /* +0x0C                                             */
  int z;            /* +0x0E                                             */
  int xlow;         /* +0x10 where they stay, 0 = anywhere               */
  int xhigh;        /* +0x12                                             */
  int ylow;         /* +0x14                                             */
  int yhigh;        /* +0x16                                             */
  int zlow;         /* +0x18                                             */
  int zhigh;        /* +0x1A                                             */
  int ground[10];   /* +0x1C icons they walk on                          */
  int dead;         /* +0x30 rounds a corpse lies there                  */
  int flags;        /* +0x32 NGF_... flags                               */
};

/*--- a living NPC ---------------------------------------------------------*/

struct sasnpc {            /* 26 bytes                                   */
  struct npctype *type;    /* +0x00                                      */
  struct npcgroup *group;  /* +0x04                                      */
  struct sasplr *plr;      /* +0x08 the character                        */
  int target;              /* +0x0C character it is after                */
  int say;                 /* +0x0E next line, below 0 = wait            */
  int nextsay;             /* +0x10 line after that                      */
  int threw;               /* +0x12 weapon it threw or dropped           */
  int alone;               /* +0x14 rounds since it saw somebody         */
  int spcwait;             /* +0x16 rounds until the special attack      */
  int flags;               /* +0x18 NPF_... flags                        */
};

#define percent(pct,n) ((int)(((pct)*(long)(n)+50L)/100L))

#define USF_DONE 0x1L
#define USF_PLAY 0x2L
#define USF_SPEAK 0x4L
#define USF_LEAVE 0x8L
#define USF_SURCHG 0x10L
#define USF_WAKE 0x20L
#define USF_QUIET 0x40L
#define USF_ESC 0x80L
#define USF_CSI 0x100L
#define USF_ENTER 0x200L
#define USF_NEXT 0x400L
#define USF_NEWMSG 0x800L
#define USF_MSG 0x1000L
#define USF_PAGED 0x2000L
#define USF_PROMPT 0x4000L
#define USF_NEWTIME 0x8000L
#define USF_COUNTED 0x10000L
#define USF_SWIM 0x20000L
#define USF_NEWPLR 0x40000L
#define OPT_COLOR 0x1
#define OPT_BRIEF 0x2
#define PLF_HIDDEN 0x1
#define PLF_NOHARM 0x2
#define PLF_NOCKED 0x4
#define PLF_EMPTIED 0x8
#define PLF_DELETE 0x10
#define SEE_ERASE 0x1
#define SEE_BESIDE 0x2
#define SEE_LETTER 0x4
#define SEE_NAME 0x8
#define SEE_STARS 0x10
#define ITF_WORTHLESS 0x1L
#define ITF_FOOD 0x2L
#define ITF_WILD 0x4L
#define ITF_GLASS 0x8L
#define ITF_FIXED 0x10L
#define ITF_VESSEL 0x20L
#define ITF_LID 0x40L
#define ITF_OPEN 0x80L
#define ITF_CLEAR 0x100L
#define ITF_LIQUID 0x200L
#define ITF_ARROW 0x400L
#define ITF_RING 0x800L
#define ITF_BODY 0x1000L
#define ITF_NECK 0x2000L
#define ITF_HEAD 0x4000L
#define ITF_FEET 0x8000L
#define ITF_SUIT 0x10000L
#define ITF_MUSHROOM 0x20000L
#define ITF_HELD 0x40000L
#define WPF_THROW 0x1
#define WPF_TWOHAND 0x2
#define WPF_NOSTRIKE 0x4
#define CMF_UNHIDE 0x1
#define CMF_UNNOCK 0x2
#define CEL_WALL 0x1
#define CEL_OPAQUE 0x2
#define CEL_SCENERY 0x4
#define CEL_CLIMB 0x8
#define CEL_FIRE 0x10
#define CEL_DARK 0x20
#define CEL_WATER 0x40
#define CEL_ICE 0x80
#define NTF_NAMED 0x1
#define NTF_GREEDY 0x2
#define NTF_DOORS 0x4
#define NTF_SWIMS 0x8
#define NTF_INWATER 0x10
#define NTF_FIREPROOF 0x20
#define NTF_TRACKS 0x40
#define NTF_CORPSE 0x80
#define NTF_EATSDEAD 0x100
#define NGF_ATSTART 0x1
#define NGF_AVOID 0x2
#define NPF_GANG 0x1
#define NPF_LAST 0x2
#define NPF_LEFT 0x4
#define NPF_SUMMONED 0x8
#define NPF_ATTACK 0x10
#define NPF_FLEE 0x20
#define NPF_EAT 0x40
#define NPF_LEFTHAND 0x80
#define NPF_RIGHTHAND 0x100
#define NPF_SEEN 0x200
#define NPF_BUSINESS 0x400
#define NPF_SELL 0x800
#define NPF_SKIN 0x1000
#define NPF_APPRAISE 0x2000
#define ATF_SURE 0x1L
#define ATF_FAR 0x2L
#define ATF_ONLYFAR 0x4L
#define ATF_POISON 0x8L
#define ATF_DISEASE 0x10L
#define ATF_PARALYZE 0x40L
#define ATF_PETRIFY 0x100L
#define ATF_STUN 0x800L
#define ATF_KILL 0x8000L
#define ATF_PARALYZE2 0x10000L
#define ATF_BURN 0x100000L
#define CHF_EMOTE 0x1
#define CHF_SHOUT 0x2
#define CHF_VERBATIM 0x4
#define SPF_MAGE 0x1
#define SPF_CLERIC 0x2
#define SPF_BYLEVEL 0x4
extern int kilipg;
extern char version[5];
extern struct module sasmodule;
extern char ansiclr[16];
extern struct mushland mushlands[NMUSHLAND];
extern struct sasrace races[5];
extern struct sasclass classes[4];
extern char *statnames[7];
extern char *sexnames[3];
extern char *alignnames[4];
extern char *condnames[16];
extern char *healthnames[7];
extern char *harmnames[7];
extern char *agenames[5];
extern char *dirnames[11];
extern long roundtime;
extern int dirx[11];
extern int diry[11];
extern int dirz[11];
extern long agelimits[5];
extern char *genbuttons[3];
extern char pmtchr;
extern char trsicn;
extern char *namebuf;
extern char *nounbuf;
extern char *shpfnm;
extern char *cmdstart;
extern int *channels;
extern int nplayers;
extern int msgtim;
extern int ghxtim;
extern int atxtim;
extern int xpawrd;
extern int xpawdp;
extern int hprcvp;
extern int mprcvp;
extern int spare;
extern int trscol;
extern int sflcol;
extern int sficol;
extern int mbocol;
extern int gtxcol;
extern int plrcol;
extern int oppcol;
extern int opncol;
extern int inpcol;
extern int pmtcol;
extern int curbuf;
extern int nbufrs;
extern int route[12];
extern int whichone;
extern int numbered;
extern int rsvmem;
extern int maxtreasure;
extern int ntreasure;
extern int walkx;
extern int walky;
extern int cellflags;
extern long cellbase;
extern struct mapbuf **mapbufs;
extern struct icon *icons;
extern struct legend *legend;
extern struct maphdr *maphdr;
extern struct sasplr *sasplr;
extern struct sasplr *othplr;
extern struct sasusr *sasusr;
extern struct sasusr *othusr;
extern struct opendoor *opendoors;
extern struct mapfx *mapfxs;
extern struct mapfx *fxptr;
extern struct sasmisc *misc;
extern struct treasure *treasures;
extern struct treasure *trsptr;
extern struct sasitem *itembuf;
extern struct sasitem *sackptr;
extern struct sasitem *lkrptr;
extern struct mushland *mushptr;
extern FILE *mapfp;
extern char *hellobuf;
extern char *schstg;
extern char *gopkey;
extern char *trsfnm;
extern int maxchars;
extern int surchg;
extern int schbeg;
extern int schend;
extern int rndtim;
extern int rounds;
extern int hmdtim;
extern int suslom;
extern int sasstate;
extern struct turn *turns;
extern struct sasusr *userbuf;
extern BTVFILE *userbb;
extern BTVFILE *miscbb;
extern FILE *sasmb;
extern int seconds;
extern int inchan;
extern struct sasusr **inusrs;
extern struct sasusr *inusr;
extern struct injcmd injcmds[NINJCMDS];
extern struct sascmd commands[NCOMMANDS];
extern struct sashelp helptopics[NTOPICS];
extern int hideicons[NHIDEICONS];
extern int npcfrozen;
extern struct sascmd *curcmd;
extern char wordbuf[79];
extern struct sasdir dirwords[NDIRWORDS];
extern char arrows[15];
extern int moondays[8];
extern int moonmsgs[8];
extern int breakpct[6];
extern char brackets[2][2];
extern int conbonus[26];
extern int fgtbonus[26];
extern char *digitnames[10];
extern char *teennames[10];
extern char *tennames[8];
extern int newx;
extern int newy;
extern int newz;
extern int firststep[11];
extern int nextstep[11];
extern int titlelvl[12];
extern long xpvalue;
extern int xpbase[20];
extern int xpperhp[20];
extern int xpgood[20];
extern int xpgreat[20];
extern int swapxy;
extern int mirrory;
extern int mirrorx;
extern int looky;
extern int lookx;
extern struct sasplr *looker;
extern struct sasspell spells[25];
extern struct activspl *activspls;
extern struct activspl *actptr;
extern int spellnum;
extern struct sasspell *curspell;
extern int chanting;
extern int hostility[4][4];
extern int hellomsgs[1][3];
extern int buymsgs[1][3];
extern int sellmsgs[1][3];
extern int nodealmsgs[1][3];
extern int unknownmsgs[1][3];
extern int shopstock[NSHOPS][NSTOCK];
extern struct atkfx *atkfxs[16];
extern int nnpcs;
extern int maxnpcs;
extern struct sasnpc *othnpc;
extern struct npcgroup *npcgroups;
extern int ngroups;
extern struct sasplr *npcplr;
extern struct sasnpc *npcs;
extern struct sasnpc *npc;
extern struct npctype *npctype;
extern struct npcgroup *npcgroup;
extern struct sasitem *shopitem;
extern struct atkfx *fxkind;
extern long npcserial;
extern struct npctype npctypes[52];
extern struct attack attacks[35];
extern struct atkfx poisonfx[4];
extern struct atkfx diseasefx[2];
extern struct atkfx cursefx[2];
extern struct atkfx paralysisfx[2];
extern struct atkfx sleepfx[2];
extern struct atkfx weakfx[2];
extern struct atkfx unconsciousfx[2];
extern struct atkfx stunfx[2];
extern struct atkfx blindfx[2];
extern struct atkfx deaffx[2];
extern struct atkfx drunkfx[2];
extern struct atkfx deathfx[2];
extern struct atkfx stonefx[3];
extern struct atkfx freezefx[2];
extern struct atkfx eradicatefx[2];
extern int fxspare[20];
extern struct chatter chatters[7];
extern struct npcgroup grouptbl[13];
extern struct itemtype items[136];
extern struct booktype books[2];
extern struct weaptype weapons[35];
extern struct armrtype armors[21];
extern struct bonus bonuses[2];
extern int regdemo;
extern int regedition;
void init__sas(void);
void startgame(void);
int loadtreasure(void);
void savetreasure(void);
int saslon(void);
void tidyinput(void);
int sassttrou(void);
void showintro(void);
void showhello(void);
void showprompt(int msg);
void setinputlen(int state);
void mainmenu(void);
int mayplay(void);
int sysopoption(int c);
void rankmenu(void);
char *topplayer(int cls);
void startranking(int cls);
int rankpage(void);
void destroychar(void);
void startgenerator(void);
int generatorkey(void);
void drawgenfield(int cursor,int field);
void endgenerator(void);
void entername(void);
int nametaken(void);
void startequipment(void);
void giveitem(int type,int qty,struct sasitem *item);
int hellodone(int flags);
void waittoenter(void);
void entergame(void);
void leavegame(void);
void dropcorpses(void);
void newplayer(void);
void rollstats(void);
int loaduser(void);
void saveuser(void);
void savemisc(void);
int isgameop(void);
int inmodule(int chan);
int setother(int who);
struct sasusr *usrof(int who);
struct sasplr *plrof(int who);
void pointother(int who);
void pointself(int who);
void sasstsrou(void);
int sasinjrou(void);
void eachsecond(void);
void growtreasure(void);
void growmushrooms(void);
int ismushroom(int type);
int wildmushrooms(int x,int y,int z);
void intropauses(void);
int whois(int n);
void ordercharacters(void);
void takeactions(void);
void endround(void);
void flushoutput(void);
int deathchecks(void);
void checksurcharge(void);
void applysurcharge(void);
int countplayers(void);
void sashuprou(void);
void sasfinrou(void);
void sasintu(void);
void findvdas(void);
char generatorinput(int chan,int c);
void wakestatus(void);
char gameinput(int chan,int c);
void echochar(char c);
void echostring(char *s);
void typecommand(char *s);
void sascmdh(void);
void resetinput(int chan);
void gotcommand(void);
void queuecommand(void);
void nextcommand(void);
int docommand(void);
int runcommand(void);
int findcommand(void);
int cmdinject(void);
int injhelp(void);
int injwhois(void);
int finduser(char *name);
int injrest(void);
int injinject(void);
int injfreeze(void);
int injgoto(void);
int injmake(void);
int injnoharm(void);
int whichstat(void);
int whichage(void);
int injreport(void);
int injsummon(void);
int cmdhelp(void);
int cmdexit(void);
int resurrect(void);
void revive(struct sasplr *plr);
int removecorpse(struct sasplr *plr,int whole);
int cmdredraw(void);
int cmdclimb(void);
int canclimb(void);
int cmdcolor(void);
int cmdverbose(void);
int cmdwear(void);
int wearitem(int hand,struct sasitem *place);
int talkto(void);
void talk(int chant);
int cmdhide(void);
void unhide(struct sasplr *plr);
int hidingplace(void);
int cmdlook(void);
void describechar(struct sasplr *plr);
void describeaura(struct sasplr *plr);
void describeclothes(struct sasplr *plr);
void lookinhand(int hand);
void lookinsack(void);
void lookaround(void);
int cmdsearch(void);
int cmdswap(void);
int cmdswim(void);
int cmddive(void);
int cmddrag(void);
int findtarget(int ranged);
int cmdattack(void);
void strikeweapon(struct sasplr *plr,int hand);
int fumble(int hand);
void strikehands(struct sasplr *plr);
int tohit(struct sasplr *plr,int weapon);
int damage(struct sasplr *plr,int points,int result);
void injure(struct sasplr *plr,int points,int result);
int checkslain(struct sasplr *plr);
int protection(struct sasplr *plr);
int cmdread(void);
void readscroll(struct sasitem *item);
void showpageof(int type,int page);
int numpages(int type);
int cmdturn(void);
int cmdbelt(void);
int arrowsonbelt(struct sasitem *item);
int cmddraw(void);
void drawfrombelt(int hand,int place);
int cmdshoot(void);
void shootat(struct sasplr *plr,int hand);
int cmdshow(void);
void showhealth(struct sasplr *plr);
int cmdsteal(void);
int cmdget(void);
void pickup(struct treasure *trs,int index,int x,int y,int z);
void notfound(int msg);
int cmdthrow(void);
void throwat(struct sasplr *plr,int hand);
int cmddrop(void);
int getquantity(void);
int checkquantity(int hand);
int cantake(struct sasitem *item);
int putdown(int hand,int qty,int x,int y,int z,int quiet);
int droponground(int hand,int qty,int x,int y,int z,int quiet);
int cmdeat(void);
int cmddrink(void);
void drinkfrom(struct sasitem *item);
void swim(int dir);
int cmdgo(void);
int go(int most);
int goupdown(int dir);
void walk(void);
void moveto(struct sasplr *plr,int dir,int x,int y,int z,int look);
int slips(int x,int y,int z,int step);
void carrycorpses(struct sasplr *plr);
void fall(int x,int y,int z);
int cmdnock(void);
void unnock(struct sasplr *plr);
int cmdopen(void);
int cmdclose(void);
int openclose(int open);
void openitem(int open,struct sasitem *item);
int opendoorat(int dir,int open);
int cmdput(void);
int whichinhand(char *start,int *hand);
int putinsack(int hand);
int putinlocker(int hand);
int cmdremove(void);
int takeoff(struct sasitem *place);
int cmdrest(void);
void restabit(void);
void sascsup(void);
int nextis(char *words);
char *peekword(void);
char *getword(void);
int endofcmd(void);
int anothercmd(void);
int skipto(char *word);
int skippast(char *word);
int nextisnum(void);
int getint(void);
long getlong(void);
int peekdir(void);
int skiptodir(void);
int getdir(void);
void clearroute(void);
int getroute(void);
void redraw(void);
void updateview(void);
char *iconpicture(int icon,int flags,int *color1,int *color2);
void updateseen(void);
int sameseen(struct seen *list,struct sasplr *plr);
int stillseen(struct seen *list,struct seen *line);
void drawseen(void);
void drawstars(struct seen *line);
char whomfights(struct seen *line);
int looksalike(struct seen *line,struct sasplr *plr);
int freeseen(void);
int freerow(void);
int rowused(int row);
char freeletter(void);
int letterused(char c);
int numstars(struct sasplr *plr);
void updatestatus(int all);
void drawcondition(void);
void drawpoints(int kind);
void intohand(struct sasplr *plr,int hand,struct sasitem *item,int qty);
void outofhand(struct sasplr *plr,int hand,int qty);
void drawhand(struct sasplr *plr,int hand);
void telldrop(struct sasplr *plr,int type,int x,int y,int z,int quiet);
void telltake(struct sasplr *plr,int type,int x,int y,int z);
int intosack(struct sasplr *plr,struct sasitem *item,int qty);
int intolocker(struct sasitem *item,int qty);
void gainlevels(struct sasplr *plr);
void sinkorfall(void);
int cantsink(void);
void gainexp(struct sasplr *plr,long points);
void burn(struct sasplr *plr);
void stun(struct sasplr *plr,int rounds);
void paralyze(struct sasplr *plr,int rounds,int always);
void poison(struct sasplr *plr,int amount,int rounds);
void infect(struct sasplr *plr,int amount,int rounds);
void kill(struct sasplr *plr,int how,int msg);
int scatter(struct sasplr *plr);
void dropfrom(struct sasplr *plr,struct sasitem *item);
void growolder(struct sasplr *plr,int rounds);
void passtime(void);
void telltime(void);
void telltimeto(int msg);
void describesky(struct sasplr *plr,int moon);
void hearvoice(struct sasplr *plr,char *text,int shout);
void hearnoise(int verbatim,struct sasplr *plr,int x,int y,int z,char *what,
          int nearby,int from,int to);
void describeplace(struct sasplr *plr);
int knowsplace(struct sasusr *usr,int icon);
int describeicon(int icon);
void describeitem(struct sasitem *item);
void describeinside(struct sasitem *item);
void itemdescr(int type);
void describeground(int x,int y,int z);
int gatheritems(int x,int y,int z);
int listitems(int exact,struct sasitem *item,int n,char *before,char *after);
int packitems(struct sasitem *item,int n);
void sasutil(void);
int usesmagic(struct sasplr *plr);
int isdead(struct sasplr *plr);
int enchantment(struct sasplr *plr,int what);
int itembonus(int type,int what,int held);
int itemsize(struct sasitem *item);
int itemweight(struct sasitem *item);
char *goldpieces(long gold);
long itemvalue(struct sasitem *item);
int whichhand(char *s);
int handholding(struct sasplr *plr,int type);
int findinhands(struct sasplr *plr,char *s);
int findinsack(struct sasplr *plr,char *s);
int findinlocker(char *s);
int findcorpse(struct sasplr *plr);
int findtype(int x,int y,int z,int type);
int findonground(int x,int y,int z,char *s);
int findnoun(int x,int y,int z,int wild);
void taketreasure(int index,int qty);
int dropat(struct sasplr *plr,int x,int y,int z,struct sasitem *item,int quiet);
void fillwith(struct sasitem *item,int icon);
int addtreasure(int x,int y,int z,struct sasitem *item);
int treasureplace(int x,int y,int z);
int stackable(struct sasitem *a,struct sasitem *b);
void clearitem(struct sasitem *item);
void makeitem(int type,int qty,struct sasitem *item);
void moveitem(struct sasitem *from,struct sasitem *to);
void copyitem(struct sasitem *from,struct sasitem *to);
int otherhand(int hand);
int freehand(struct sasplr *plr);
int handsfull(struct sasplr *plr);
int handsempty(struct sasplr *plr);
void setusrflags(struct sasplr *plr,long flags);
void clrusrflags(struct sasplr *plr,long flags);
void cure(struct sasplr *plr,int cond);
void cureall(struct sasplr *plr);
void endcond(struct sasplr *plr,int i);
void addcond(struct sasplr *plr,int cond,int delay,int rounds,int amount,int every);
void begincond(struct sasplr *plr,int cond);
int hasconds(struct sasplr *plr);
int hascond(struct sasplr *plr,int cond);
int findcond(struct sasplr *plr,int cond);
void runconds(struct sasplr *plr);
int ishelpless(struct sasplr *plr);
int resists(struct sasplr *plr,int plus);
int burden(struct sasplr *plr);
int maxload(struct sasplr *plr);
int curload(struct sasplr *plr);
int beltload(struct sasplr *plr);
int sackload(struct sasplr *plr);
long stackweight(struct sasitem *item);
int cansee(struct sasplr *plr,struct sasplr *other);
int cansquare(struct sasplr *plr,int x,int y,int z,int plane);
int blocked(int dx,int dy);
int charnamed(char *s,struct sasplr *plr);
int itemnamed(char *s,struct sasitem *item);
int typenamed(char *s,int type);
int singnamed(char *s,int type);
int plurnamed(char *s,int type);
int typebegins(char *s,int type);
int singbegins(char *s,int type);
int plurbegins(char *s,int type);
int isit(char *s);
char *itemname(int type,int qty,int plain);
char *singular(int type);
char *plural(int type);
char *anitem(int type);
int beginswith(char *s,char *name);
int samename(char *s,char *name);
void getname(char *from,char *to);
void parsenoun(char *s);
char *shortname(int type);
char *shorten(char *name);
char *nounpart(char *name);
char *adjpart(char *name);
char *takepart(int part,char *name);
char *plainname(char *name);
int startswith(char *word,char *s);
int harmlevel(struct sasplr *plr,int points);
int healthlevel(struct sasplr *plr);
int rollhits(struct sasplr *plr,int level);
int getstat(struct sasplr *plr,int stat);
int getpts(struct sasplr *plr,int kind,int max);
int setpts(struct sasplr *plr,int kind,int points,int absolute);
int losepts(struct sasplr *plr,int kind,int points);
int restorepts(struct sasplr *plr,int kind,int points);
void setstat(struct sasplr *plr,int stat,int points,int absolute);
int bodysize(struct sasplr *plr);
int isowner(struct sasitem *item);
int findbyid(long id);
char *hisher(struct sasplr *plr);
char *heshe(struct sasplr *plr);
int isunseen(struct sasplr *plr,struct sasplr *other);
int seesall(struct sasplr *plr);
int ischar(int who);
int findchar(char *s);
int findseen(char *s);
int findbeside(char *s);
char *charname(struct sasplr *plr);
char *charplural(struct sasplr *plr);
char *thechar(struct sasplr *plr);
char *achar(struct sasplr *plr);
char *nameto(struct sasplr *plr,struct sasplr *other);
char *pluralto(struct sasplr *plr,struct sasplr *other);
char *anameto(struct sasplr *plr,struct sasplr *other);
char *thenameto(struct sasplr *plr,struct sasplr *other);
int hasname(struct sasplr *plr,struct sasplr *other);
char *article(char *s);
int agegroup(struct sasplr *plr);
int outdoors(struct sasplr *plr);
int opensky(int x,int y,int z);
int turnto(struct sasplr *plr,int dir);
int whichway(struct sasplr *plr,int x,int y);
int mostlyy(int dx,int dy);
int mostlyx(int dx,int dy);
int leaveopen(int x,int y,int z,int icon);
void closedoors(void);
int isclear(int x,int y,int z);
int firsttreasure(int x,int y,int z,int wild);
int occupied(int x,int y,int z);
int playernear(int x,int y,int z);
int playersees(int x,int y,int z);
int canclimbup(int x,int y,int z);
int canclimbdown(int x,int y,int z);
int isupstairs(int icon);
int isdownstairs(int icon);
int isdoor(int icon);
int closedicon(int icon);
int openicon(int icon);
int findcounter(struct sasplr *plr,int *x,int *y);
int findaltar(struct sasplr *plr,int *x,int *y);
int findicon(struct sasplr *plr,int icon,int *x,int *y);
int isice(int x,int y,int z);
int iswater(int x,int y,int z);
int isunderwater(int x,int y,int z);
int issurface(int x,int y,int z);
int isbottom(int x,int y,int z);
int isopen(struct sasitem *item);
int contents(struct sasitem *item);
int spill(struct sasitem *item);
char *numword(int n);
char *hundreds(int n);
char *howmany(int n);
int standson(struct sasplr *plr);
int viewcol(struct sasplr *plr,int x);
int viewrow(struct sasplr *plr,int y);
int isat(struct sasplr *plr,int x,int y,int z);
int together(struct sasplr *plr,struct sasplr *other);
int onmap(int x,int y,int z);
int canstep(int dir,int x,int y,int z,int doors);
int passable(int x,int y,int z,int doors);
int atedge(int x,int y);
int routeblocked(int x,int y,int z,int steps,int flags);
int clearline(int x1,int y1,int x2,int y2,int z,int flags);
int stopssight(int x,int y,int z,int flags);
int hasflag(int x,int y,int z,int flags);
int seticonflags(int icon,int x,int y,int z);
void puticon(int x,int y,int z,int icon);
int readlegend(int icon);
int geticon(int load,int x,int y,int z);
int findmapbuf(int load,int x,int y,int z);
void nextmapbuf(void);
long celloffset(int x,int y,int z);
void savemap(void);
char *racename(struct sasplr *plr,int adj,int upper);
char *classname(struct sasplr *plr,int upper);
char *title(struct sasplr *plr);
long expvalue(struct sasplr *plr,struct sasplr *victim);
long totalexp(struct sasplr *plr);
int levelfor(struct sasplr *plr);
long expneeded(int level,long base);
int iscorpse(int type);
int isbow(int type);
int isranged(int type);
int isweapon(int type);
int isarmor(int type);
int isshield(int type);
int isbook(int type);
int shieldof(struct sasplr *plr,int *hand);
int armorof(struct sasplr *plr);
int bowof(struct sasplr *plr,int *hand);
int rangedof(struct sasplr *plr,int *hand);
int weaponof(struct sasplr *plr,int *hand);
int weaponin(struct sasplr *plr,int hand);
void tellbeside(struct sasplr *plr);
void tellbeside2(struct sasplr *plr,struct sasplr *other);
void tellroom(struct sasplr *plr);
void tellroom2(struct sasplr *plr,struct sasplr *other);
void tellall(struct sasplr *plr);
void notice(int msg,...);
void tellmsg(int msg,...);
void tellf(char *fmt,...);
void eraselines(struct sasplr *plr,int from,int to);
void resetlines(struct sasplr *plr);
void sendto(struct sasplr *plr);
void resetcolor(int chan);
void setcolor(int chan,int color);
void printat(int x,int y,char *fmt,...);
void printon(int chan,int x,int y,char *fmt,...);
void vprintat(int chan,int x,int y,char *fmt,char *ap);
void outprfbuf(int chan);
void outstr(int chan,char *s);
void outchars(int chan,int n,char *s);
int isplayer(struct sasplr *plr);
int isnpc(struct sasplr *plr);
int chance(int pct);
int dice(int n,int sides);
int distto(struct sasplr *plr);
int distance(int x1,int y1,int x2,int y2);
void initspells(void);
int numspells(void);
int findspell(char *name);
int mayknow(int spell);
int spellon(struct sasplr *plr,int spell);
int injcast(void);
int cmdcast(void);
int castspell(int spell);
void describespell(int msg,int spell);
int rightclass(struct sasplr *plr,int spell);
int spellonpage(int page);
void learnspell(struct sasplr *plr,int spell);
int numlearned(struct sasplr *plr);
int numready(struct sasplr *plr);
int chant(void);
void forgetready(struct sasplr *plr);
void unready(struct sasusr *usr,int spell);
int haslearned(struct sasplr *plr,int spell);
int isready(struct sasusr *usr,int spell);
int firstready(void);
int spellcost(void);
void spellround(void);
void endspells(struct sasplr *plr);
int enchant(int msg,int rounds);
int enchantchar(struct sasplr *plr,int rounds,int msg);
int freeactive(void);
void spellexp(void);
int transcribe(void);
int aurashield(void);
int firebolt(void);
int featherfall(void);
int spearofice(void);
int fireball(void);
int wallofflames(void);
int darkness(void);
int wakeoffear(void);
int coneofflames(void);
int flamecone(int dir);
int icestorm(void);
int wizardeye(void);
int cloakofinvis(void);
int fireblast(void);
int detectinvis(void);
int holyaura(void);
int curewounds(void);
int bless(void);
int curepoison(void);
int curedisease(void);
int cureparalysis(void);
int curespell(int cond);
int befriend(void);
int stonetoflesh(void);
int resurrectspl(void);
int raisecorpse(int type);
void fxsquare(int size,int stop,int strike);
void fxline(int x,int y,int dir,int n,int stop,int strike);
void fxspread(int x,int y,int dir,int n,int stop,int strike);
int fxcell(int x,int y,int stop,int strike);
void fxstrike(int x,int y,int z);
int startfx(int x,int y,int z,int stop);
int freefx(void);
void fxround(void);
int spelltarget(void);
void sasnpch(void);
void stockshops(int load);
void clearshops(void);
int loadshops(void);
void saveshops(void);
void startnpcs(void);
void loadgroups(void);
void allocnpcs(void);
void pointnpc(struct sasplr *plr);
void removedead(void);
void removenpc(int n);
int wanderdir(void);
int wantstosay(void);
int cantalk(struct chatter *chat);
int seesomebody(void);
int noharm(struct sasplr *plr);
void npcaction(void);
void dobusiness(struct sasplr *plr);
void idle(void);
void eatcorpse(struct sasplr *plr);
int smellcorpse(void);
int npcpickup(void);
int npcattack(struct sasplr *plr);
int inreach(struct sasplr *plr,long flags);
int hasattack(struct sasplr *plr,int n);
void naturalattack(struct sasplr *plr,int n);
int fxworks(struct sasplr *plr,int cond);
int getthrown(void);
void follow(struct sasplr *plr);
void fleefrom(int x,int y,int z);
int nextdir(int dir);
int npcwalk(int dir,int move);
int npcstep(int dir,int move);
void movegang(void);
int maystep(int dir);
int maystand(int x,int y,int z);
int likesicon(int icon,int x,int y,int z);
int inregion(int x,int y,int z);
int goto_char(struct sasplr *plr);
int goto_square(int x,int y,int z);
int dirto(struct sasplr *plr,struct sasplr *other);
int dirtosquare(struct sasplr *plr,int x,int y,int z);
void npctalk(void);
void npcsay(int msg,...);
void npcshout(int msg,...);
void npcspeak(int shout,int msg,char *ap);
void npcemote(int msg,...);
void npcnoise(int msg,int nearby,int from,int to);
void provoke(struct sasplr *plr,struct sasplr *other);
void provoked(struct sasplr *plr,struct sasplr *other);
int scared(struct sasplr *plr);
void settarget(struct sasplr *plr,int flags);
void cleartarget(struct sasplr *plr);
void hearcustomer(struct sasplr *plr,char *text);
void npcanswer(struct sasplr *plr,int which,int (*msgs)[3]);
void showprices(void);
int numinshop(int shop);
void sellto(void);
int findinshop(char *s);
void deliver(struct sasplr *plr,int x,int y,int z);
void buyfrom(int appraise);
void askhide(int appraise);
void skincorpse(struct sasplr *plr);
void summon(int type);
void spawnround(void);
void spawngroup(struct npcgroup *group,int most,int hidden);
void newnpc(struct npcgroup *group);
int npcweapon(int hand);
int hasinsack(int type);
int samekind(struct sasplr *plr,struct sasplr *other);
int gangsize(struct sasplr *plr);
int isleader(struct sasplr *plr);
struct sasplr *leaderof(struct sasplr *plr);
int mayact(struct sasplr *plr);
int isingang(struct sasplr *plr);
struct sasplr *nextingang(struct sasplr *plr);
int targethere(void);
int chartotarget(int who);
struct sasplr *npcchar(int who);
struct sasnpc *npcof(struct sasplr *plr);
void sasnpcs(void);
int numnpct(void);
int numgrpt(void);
int find_npc_type(char *name,int whole);
void sasitms(void);
int numitmt(void);
int find_item_type(char *name,int whole);
char *spaces(int n);
void msgreprompt(int msg,...);
void fatalmsg(char *fmt,...);
FILE *showopen(char *name);
int showpage(FILE **fpp);
void closefile(FILE **fpp);
int readline(char *buf,int size,FILE *fp);
int rndint(int lo,int hi);
long rndlong(long lo,long hi);
void rndnext(void);
void ansirstrxf(void);
char *spr2(char *fmt,...);
void uptext(char *s);
char *reglabel(void);
void xprfmsg(int msg,...);
void xprf(char *fmt,...);
void vprf(char *fmt,va_list ap);
void vprfmsg(int msg,va_list ap);
int demochk(int unum);
char *makekey(char *name,int edition,long reg);
long namehash(char *name);
int regcheck(char *name,int opt);
void regguard(void);
