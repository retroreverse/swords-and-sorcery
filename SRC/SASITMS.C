/***************************************************************************
 *                                                                         *
 *   SASITMS.C                                                             *
 *                                                                         *
 *   The tables of the items: their names, prices and weights, and what    *
 *   books, weapons, armor and enchanted items do.                         *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "logsas.h"
#include "sas.h"

struct itemtype items[136] = {
  {"",""},
  {"[silver] <nugget>","[silver] <nuggets>",IDSILVN,0,1,1,10,3},
  {"[gold] <nugget>","[gold] <nuggets>",IDGOLDN,0,1,1,50,3},
  {"banded [agate]","banded [agates]",IDGEM01,0,1,1,10,3,8},
  {"eye [agate]","eye [agates]",IDGEM02,0,1,1,10,3,8},
  {"moss [agate]","moss [agates]",IDGEM03,0,1,1,10,3,8},
  {"amber","ambers",IDGEM04,0,1,1,100,3,8},
  {"amethyst","amethysts",IDGEM05,0,1,1,100,3,8},
  {"oriental [amethyst]","oriental [amethysts]",IDGEM06,0,1,1,1000,3,8},
  {"aquamarine","aquamarines",IDGEM07,0,1,1,500,3,8},
  {"azurite","azurites",IDGEM08,0,1,1,10,3,8},
  {"bloodstone","bloodstones",IDGEM09,0,1,1,50,3,8},
  {"carnelian","carnelians",IDGEM10,0,1,1,50,3,8},
  {"diamond","diamonds",IDGEM11,0,1,1,5000,3,8},
  {"emerald","emeralds",IDGEM12,0,1,1,1000,3,8},
  {"oriental [emerald]","oriental [emeralds]",IDGEM13,0,1,1,5000,3,8},
  {"red [garnet]","red [garnets]",IDGEM14,0,1,1,100,3,8},
  {"brown [garnet]","brown [garnets]",IDGEM15,0,1,1,100,3,8},
  {"violet [garnet]","violet [garnets]",IDGEM16,0,1,1,500,3,8},
  {"green [jade]","green [jades]",IDGEM17,0,1,1,100,3,8},
  {"white [jade]","white [jades]",IDGEM18,0,1,1,120,3,8},
  {"moonstone","moonstones",IDGEM19,0,1,1,50,3,8},
  {"obsidian","obsidians",IDGEM20,0,1,1,10,3,8},
  {"black [onyx]","black [onyxes]",IDGEM20,0,1,1,50,3,8},
  {"white [onyx]","white [onyxes]",IDGEM21,0,1,1,50,3,8},
  {"banded [onyx]","banded [onyxes]",IDGEM22,0,1,1,50,3,8},
  {"black [opal]","black [opals]",IDGEM23,0,1,1,1000,3,8},
  {"opal","opals",IDGEM24,0,1,1,1200,3,8},
  {"fire [opal]","fire [opals]",IDGEM25,0,1,1,1500,3,8},
  {"white [pearl]","white [pearls]",IDGEM26,0,1,1,100,3,8},
  {"pink [pearl]","pink [pearls]",IDGEM27,0,1,1,120,3,8},
  {"black [pearl]","black [pearls]",IDGEM28,0,1,1,500,3,8},
  {"peridot","peridots",IDGEM29,0,1,1,500,3,8},
  {"blue [quartz]","blue [quartzes]",IDGEM30,0,1,1,10,3,8},
  {"star rose [quartz]","star rose [quartzes]",IDGEM31,0,1,1,50,3,8},
  {"rock crystal","rock crystals",IDGEM32,0,1,1,50,3,8},
  {"ruby","rubies",IDGEM33,0,1,1,1000,3,8},
  {"star [ruby]","star [rubies]",IDGEM34,0,1,1,1800,3,8},
  {"sapphire","sapphires",IDGEM35,0,1,1,1000,3,8},
  {"star [sapphire]","star [sapphires]",IDGEM36,0,1,1,1500,3,8},
  {"black [sapphire]","black [sapphires]",IDGEM37,0,1,1,5000,3,8},
  {"tiger eye","tiger eyes",IDGEM38,0,1,1,10,3,8},
  {"topaz","topazes",IDGEM39,0,1,1,500,3,8},
  {"oriental [topaz]","oriental [topazes]",IDGEM40,0,1,1,1000,3,8},
  {"turquoise","turquoises",IDGEM41,0,1,1,10,3,8},
  {"zircon","zircons",IDGEM42,0,1,1,50,3,8},
  {"bottle","bottles",IDBOT01,0,2,3,1,1,0,0,0,ITF_GLASS|ITF_VESSEL|ITF_LID},
  {"bottle","bottles",IDBOT02,0,2,3,1,1,0,0,0,
    ITF_GLASS|ITF_VESSEL|ITF_LID|ITF_CLEAR},
  {"bottle","bottles",IDBOT03,0,2,3,1,1,0,0,0,ITF_GLASS|ITF_VESSEL|ITF_LID},
  {"bottle","bottles",IDBOT04,0,2,3,1,1,0,0,0,ITF_GLASS|ITF_VESSEL|ITF_LID},
  {"mug","mugs",IDMUG01,0,2,5,1,1,0,0,0,ITF_GLASS|ITF_VESSEL|ITF_OPEN},
  {"mug","mugs",IDMUG02,0,2,5,1,1,0,0,0,ITF_GLASS|ITF_VESSEL|ITF_OPEN},
  {"mug","mugs",IDMUG03,0,2,5,1,1,0,0,0,ITF_VESSEL|ITF_OPEN},
  {"book","book",IDSPBOOK,0,2,20,50,1,6,0,0,ITF_WORTHLESS|ITF_LID},
  {"booklet","booklets",IDBOOKLT,0,2,2,1,1,6,1,0,ITF_LID},
  {"scroll","scrolls",IDSCROLL,0,2,1,0,1,7,0,0,ITF_LID},
  {"water","water",IDWATER,0,0,0,1,0,0,0,0,ITF_LIQUID},
  {"water","water",IDWATER,0,0,0,1,0,0,0,0,ITF_LIQUID},
  {"ale","ale",IDALE,0,0,0,5,0,0,0,0,ITF_LIQUID},
  {"wine","wine",IDWINE,0,0,0,3,0,0,0,0,ITF_LIQUID},
  {"coffee","coffee",IDCOFFEE,0,0,0,2,0,0,0,0,ITF_LIQUID},
  {"healing <potion>","healing <potion>",IDHEALP,0,0,0,100,0,9,0,0,ITF_LIQUID},
  {"strength <potion>","strength <potion>",IDSTRNP,0,0,0,250,0,9,0,0,ITF_LIQUID},
  {"<cure> for poison","<cure> for poison",IDPCURE,0,0,0,35,0,9,0,0,ITF_LIQUID},
  {"<cure> for disease","<cure> for disease",IDDCURE,0,0,0,35,0,9,0,0,
    ITF_LIQUID},
  {"mushroom","mushrooms",IDMUSH01,0,0,1,0,3,0,0,0,ITF_MUSHROOM},
  {"mushroom","mushrooms",IDMUSH02,0,0,1,0,3,0,0,0,ITF_MUSHROOM},
  {"mushroom","mushrooms",IDMUSH03,0,0,1,0,3,0,0,0,ITF_MUSHROOM},
  {"mushroom","mushrooms",IDMUSH04,0,0,1,0,3,0,0,0,ITF_MUSHROOM},
  {"mushroom","mushrooms",IDMUSH05,0,0,1,0,3,0,0,0,ITF_MUSHROOM},
  {"tattered [robe]","tattered [robes]",IDTROBE,0,4,20,0,1,5,0,0,ITF_SUIT},
  {"robe","robes",IDROBE,0,4,20,5,1,5,0,0,ITF_SUIT},
  {"suit of [padded <armor>]","suits of [padded <armor>]",0,0,4,100,15,1,3,1,0,
    ITF_SUIT},
  {"suit of [leather <armor>]","suits of [leather <armor>]",0,0,4,150,35,1,3,2,
    0,ITF_SUIT},
  {"suit of [studded leather <armor>]","suits of [studded leather <armor>]",0,0,
    4,250,50,1,3,3,0,ITF_SUIT},
  {"suit of [spiked leather <armor>]","suits of [spiked leather <armor>]",0,0,4,
    250,75,1,3,4,0,ITF_SUIT},
  {"suit of [ring mail <armor>]","suits of [ring mail <armor>]",0,0,4,300,250,1,
    3,5,0,ITF_SUIT},
  {"suit of [scale mail <armor>]","suits of [scale mail <armor>]",0,0,4,400,315,
    1,3,6,0,ITF_SUIT},
  {"suit of [brigandine <armor>]","suits of [brigandine <armor>]",0,0,4,350,325,
    1,3,7,0,ITF_SUIT},
  {"suit of [chain mail <armor>]","suits of [chain mail <armor>]",0,0,4,400,185,
    1,3,8,0,ITF_SUIT},
  {"suit of [banded <armor>]","suits of [banded <armor>]",0,0,4,350,500,1,3,9,0,
    ITF_SUIT},
  {"suit of [splint mail <armor>]","suits of [splint mail <armor>]",0,0,4,400,
    230,1,3,10,0,ITF_SUIT},
  {"suit of [bronze plate mail <armor>]","suits of [bronze plate mail <armor>]",
    0,0,4,450,925,1,3,11,0,ITF_SUIT},
  {"suit of [plate mail <armor>]","suits of [plate mail <armor>]",0,0,4,500,
    1250,1,3,12,0,ITF_SUIT},
  {"suit of [field plate <armor>]","suits of [field plate <armor>]",0,0,4,600,
    2500,1,3,13,0,ITF_SUIT},
  {"suit of [full plate <armor>]","suits of [full plate <armor>]",0,0,4,700,
    5000,1,3,14,0,ITF_SUIT},
  {"suit of [hide <armor>]","suits of [hide <armor>]",0,0,4,275,1500,1,3,15,0,
    ITF_SUIT},
  {"suit of [bearskin <armor>]","suits of [bearskin <armor>]",0,0,4,350,150,1,3,
    16,0,ITF_SUIT},
  {"suit of [dragonscale <armor>]","suits of [dragonscale <armor>]",0,0,4,400,
    8000,1,3,17,0,ITF_SUIT},
  {"shield","shields",IDWOODSH,0,3,20,25,1,4,18},
  {"shield","shields",IDBANDSH,0,3,30,50,1,4,19},
  {"shield","shields",IDPLATSH,0,3,50,75,1,4,20},
  {"bardiche","bardiches",0,0,4,120,275,1,1,1},
  {"battle <axe>","battle <axes>",0,0,3,70,300,1,1,2},
  {"broad<sword>","broad<swords>",0,0,4,150,750,1,1,3},
  {"chain","chains",0,0,4,30,5,1,1,4},
  {"club","clubs",IDCLUB,0,3,30,2,1,1,5},
  {"club","clubs",IDGCLUB,0,4,100,0,1,1,6},
  {"spiked club","spiked clubs",IDGSCLUB,0,4,120,0,1,1,7},
  {"dagger","daggers",IDDAGGR,0,2,10,15,1,1,8,0,ITF_HELD},
  {"dart","darts",0,0,2,3,3,3,1,9},
  {"dirk","dirks",0,0,3,15,35,1,1,10},
  {"fauchard","fauchards",0,0,4,70,75,1,1,11},
  {"flail","flails",0,0,3,150,95,1,1,12},
  {"glaive","glaives",0,0,4,80,50,1,1,13},
  {"great <axe>","great <axes>",0,0,4,150,500,1,1,14},
  {"great<sword>","great<swords>",0,0,4,150,900,1,1,15},
  {"halberd","halberds",0,0,4,150,350,1,1,16},
  {"hammer","hammers",0,0,3,15,10,1,1,17},
  {"hand <axe>","hand <axes>",0,0,3,50,15,1,1,18},
  {"javelin","javelins",0,0,4,20,45,1,1,19},
  {"knife","knives",0,0,2,5,5,1,1,20},
  {"long<sword>","long<swords>",0,0,3,40,250,1,1,21},
  {"mace","maces",0,0,3,100,30,1,1,22},
  {"morning star","morning stars",0,0,3,120,175,1,1,23},
  {"rapier","rapiers",0,0,3,40,60,1,1,24},
  {"sabre","sabres",0,0,3,50,65,1,1,25},
  {"rusty [short<sword>]","rusty [short<swords>]",0,0,3,30,0,1,1,26},
  {"short<sword>","short<swords>",0,0,3,30,50,1,1,26},
  {"rusty [spear]","rusty [spears]",IDRUSTSP,0,3,50,0,1,1,27},
  {"spear","spears",IDSPEAR,0,3,50,15,1,1,27},
  {"staff","staffs",0,0,4,40,20,1,1,28},
  {"trident","tridents",0,0,4,50,125,1,1,29},
  {"war<hammer>","war<hammers>",0,0,3,20,150,1,1,30},
  {"whip","whips",0,0,3,20,8,1,1,31},
  {"short<bow>","short<bows>",0,0,3,20,225,1,2,32},
  {"long<bow>","long<bows>",0,0,4,30,375,1,2,33},
  {"great <bow>","great <bows>",0,0,4,70,725,1,2,34},
  {"arrow","arrows",IDARROW,0,3,6,0,12,0,0,0,ITF_ARROW},
  {"dozen [arrows]","dozen [arrows]",IDARROW,0,3,6,24,12},
  {"corpse","corpses",IDCORP,0,0,0,0,1,10},
  {"stone [figure]","stone [figures]",IDSTNF,0,0,0,0,1,10},
  {"frozen [corpse]","frozen [corpses]",IDFRZC,0,0,0,0,1,10},
  {"pile of [bones]","piles of [bones]",IDPOFB,0,0,0,0,1,10},
  {"ring","rings",IDRING01,0,0,5,50,10,0,0,0,ITF_RING},
  {"ring","rings",IDRING02,0,0,5,1250,10,0,0,1,ITF_RING}
};
struct booktype books[2] = {
  {BOOK0001},
  {BOOK0101,BOOK0103}
};
struct weaptype weapons[35] = {
  {0},
  {2,4,0,1,0,WPF_TWOHAND},
  {4,2,0,1},
  {3,4,0,3,0,WPF_TWOHAND},
  {2,2,0,4},
  {1,3,0,4},
  {3,9,0,4},
  {3,12,0,4},
  {1,4,0,2,0,WPF_THROW},
  {1,2,0,2,0,WPF_THROW},
  {1,6,0,2},
  {1,6,0,3,0,WPF_TWOHAND},
  {2,3,0,4},
  {1,6,0,1,0,WPF_TWOHAND},
  {5,2,0,1,0,WPF_TWOHAND},
  {4,3,0,1,0,WPF_TWOHAND},
  {2,5,0,3,0,WPF_TWOHAND},
  {1,4,0,4,0,WPF_THROW},
  {1,6,0,1,0,WPF_THROW},
  {1,6,0,2,0,WPF_THROW|WPF_TWOHAND},
  {1,3,0,3,0,WPF_THROW},
  {1,8,0,1},
  {1,6,0,4},
  {2,4,0,4},
  {1,6,0,2},
  {1,6,0,1},
  {1,6,0,2},
  {1,6,0,2,0,WPF_THROW|WPF_TWOHAND},
  {2,2,0,4,0,WPF_TWOHAND},
  {3,2,0,2,0,WPF_THROW|WPF_TWOHAND},
  {2,3,0,4,0,WPF_THROW},
  {1,4,0,4},
  {1,6,0,2,0,WPF_NOSTRIKE},
  {3,2,0,2,0,WPF_NOSTRIKE},
  {3,4,0,2,0,WPF_NOSTRIKE}
};
struct armrtype armors[21] = {
  {0},
  {5},
  {10},
  {15},
  {15},
  {20},
  {25},
  {25},
  {30},
  {35},
  {35},
  {35},
  {40},
  {50},
  {60},
  {45},
  {30},
  {80},
  {15},
  {25},
  {35}
};
struct bonus bonuses[2] = {
  {{0}},
  {{9},{100}}
};

/*
Keeps the linker from leaving this file out.
Original address: 9:00FC.
*/
void sasitms(void)
{
}

/*
Number of the last kind of item (kind 0 is not used).
Original address: 9:0104.
*/
int numitmt(void)
{
    return(sizeof(items)/sizeof(struct itemtype)-1);
}

/*
Finds a kind of item by its name; with whole at 0 the name must be
complete, else its beginning is enough.  A number before the name picks
one of several that fit.  Returns the kind, or 0.
Original address: 9:010F.
*/
int find_item_type(char *name,int whole)
{
    int n;
    int i;

    n=0;
    parsenoun(name);
    for (i=1;numitmt()>=i;i++) {
        if (whole) {
            if (typebegins(nounbuf,i)) {
                if (++n==whichone) {
                    return(i);
                }
            }
        } else if (typenamed(nounbuf,i)) {
            if (++n==whichone) {
                return(i);
            }
        }
    }
    return(0);
}
