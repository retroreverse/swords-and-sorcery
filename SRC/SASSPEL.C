/***************************************************************************
 *                                                                         *
 *   SASSPEL.C                                                             *
 *                                                                         *
 *   The spells: the table, learning and casting them, and their effects   *
 *   on characters and on the map.                                         *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

struct sasspell spells[25] = {
  {"transcribe","edis narum flor",SPDXSC,1,1,transcribe,20},
  {"firebolt","flamus et tinu",SPDFBT,1,2,firebolt,75,SPF_MAGE|SPF_BYLEVEL},
  {"aura shield","epsnum tras fibnar",SPDAUR,1,6,aurashield,100,
    SPF_MAGE|SPF_BYLEVEL},
  {"feather fall","abnos larem weer",SPDFFL,2,3,featherfall,125,
    SPF_MAGE|SPF_BYLEVEL},
  {"spear of ice","frez orrun shardu",SPDSIC,2,5,spearofice,200,
    SPF_MAGE|SPF_BYLEVEL},
  {"fireball","vniros alreh lem",SPDFBL,2,5,fireball,250,SPF_MAGE|SPF_BYLEVEL},
  {"wall of flames","druun fasrew etnir",SPDWOF,3,8,wallofflames,400,
    SPF_MAGE|SPF_BYLEVEL},
  {"darkness","jiniir asfer lexr",SPDDRK,3,8,darkness,425,SPF_MAGE|SPF_BYLEVEL},
  {"wake of fear","abnus trezbid adra",SPDWFR,5,15,wakeoffear,500,
    SPF_MAGE|SPF_BYLEVEL},
  {"cone of flames","aste conus erripa",SPDCOF,7,25,coneofflames,1000,SPF_MAGE},
  {"ice storm","krul ofris admend",SPDICS,8,35,icestorm,1000,
    SPF_MAGE|SPF_BYLEVEL},
  {"wizard eye","vistorri mednem apir",SPDWZE,10,15,wizardeye,1200,
    SPF_MAGE|SPF_BYLEVEL},
  {"detect invisibility","eyagor pagen lom",SPDDIV,10,20,detectinvis,1800,
    SPF_MAGE|SPF_BYLEVEL},
  {"fireblast","exurtu imporr ashe",SPDFBS,12,40,fireblast,2400,
    SPF_MAGE|SPF_BYLEVEL},
  {"cloak of invisibility","parsu imoor vashin",SPDCOI,12,30,cloakofinvis,3000,
    SPF_MAGE|SPF_BYLEVEL},
  {"holy aura","specrul femr arus",SPDHAU,1,3,holyaura,75,
    SPF_CLERIC|SPF_BYLEVEL},
  {"cure wounds","besnir kama vortic",SPDCUR,2,8,curewounds,200,
    SPF_CLERIC|SPF_BYLEVEL},
  {"bless","nira onh arerrh",SPDBLS,3,10,bless,250,SPF_CLERIC|SPF_BYLEVEL},
  {"cure poison","neval opuri ket",SPDCPO,3,12,curepoison,300,SPF_CLERIC},
  {"cure disease","zebrum aknur giro",SPDCDS,3,12,curedisease,300,SPF_CLERIC},
  {"cloak of darkness","fasso blakda xa",SPDCOD,5,15,darkness,275,
    SPF_CLERIC|SPF_BYLEVEL},
  {"cure paralysis","tembra azre wixt",SPDCPZ,5,20,cureparalysis,350,SPF_CLERIC},
  {"befriend","ner turtun werig",SPDBEF,5,25,befriend,750,
    SPF_CLERIC|SPF_BYLEVEL},
  {"stone to flesh","aspir tinj grevet",SPDSTF,8,40,stonetoflesh,1500,
    SPF_CLERIC},
  {"resurrect","adlopis covnuur atu",SPDRES,10,50,resurrectspl,3500,SPF_CLERIC}
};
int chanting;
struct sasspell *curspell;
int spellnum;
struct activspl *actptr;
struct activspl *activspls;

void initspells(void)
{
    activspls=(struct activspl *)alczer(NACTIVE*sizeof(struct activspl));
}

int numspells(void)
{
    return(25);
}

int findspell(char *name)
{
    int n;

    n=0;
    while (numspells()>n) {
        if (sameas(name,curspell->name)) {
            return(n);
        }
        n++;
    }
    return(-1);
}

int mayknow(int spell)
{
    if (rightclass(sasplr,spell) && spells[spell].level<sasplr->level+3) {
        return(1);
    }
    return(0);
}

int spellon(struct sasplr *plr,int spell)
{
    int n;

    n=0;
    actptr=activspls;
    for (;n<NACTIVE;n++,actptr++) {
        if (actptr->plr!=plr || actptr->spell!=spell) {
            continue;
        }
        return(1);
    }
    return(0);
}

int injcast(void)
{
    int n;

    if (!endofcmd()) {
        spellnum=0;
        curspell=spells;
        while (numspells()>spellnum) {
            if (nextis(curspell->name)) {
                if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
                    tellmsg(SPFAIL);
                    return(1);
                }
                chanting=1;
                n=(*curspell->rou)();
                chanting=0;
                return(n);
            }
            spellnum++;
            curspell++;
        }
    }
    return(0);
}

int cmdcast(void)
{
    int spell;

    if (usesmagic(sasplr)) {
        if (endofcmd()) {
            if ((spell=firstready())>=0) {
                return(castspell(spell));
            }
            tellmsg(NOSPWM);
            return(1);
        }
        spell=0;
        curspell=spells;
        while (numspells()>spell) {
            if (nextis(curspell->name)) {
                if (isready(sasusr,spell)) {
                    return(castspell(spell));
                }
                tellmsg(WSPFST);
                return(1);
            }
            spell++;
            curspell++;
        }
    }
    return(0);
}

int castspell(int spell)
{
    int n;

    if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
        tellmsg(SPFAIL);
        return(1);
    }
    spellnum=spell;
    curspell=&spells[spell];
    unready(sasusr,spell);
    if ((n=(*curspell->rou)())>0) {
        spellexp();
    }
    return(n);
}

void describespell(int msg,int spell)
{
    char *s;

    curspell=&spells[spell];
    s=spr2(curspell->name);
    uptext(s);
    xprfmsg(msg,s,curspell->words,spellcost());
    xprfmsg(curspell->descr);
    sendto(sasplr);
}

int rightclass(struct sasplr *plr,int spell)
{
    if (spells[spell].flags&SPF_MAGE) {
        return(plr->class==CLS_MAGE);
    }
    if (spells[spell].flags&SPF_CLERIC) {
        return(plr->class==CLS_CLERIC);
    }
    return(1);
}

int spellonpage(int page)
{
    int n;
    int spell;

    n=0;
    if (usesmagic(sasplr)) {
        for (spell=0;numspells()>spell;spell++) {
            if (!haslearned(sasplr,spell)) {
                continue;
            }
            if (page-2==n) {
                return(spell);
            }
            n++;
        }
    }
    return(-1);
}

void learnspell(struct sasplr *plr,int spell)
{
    plr->spells[spell/8]|=1<<(spell%8);
}

int numlearned(struct sasplr *plr)
{
    int n;
    int spell;

    n=0;
    if (usesmagic(plr)) {
        for (spell=0;numspells()>spell;spell++) {
            if (!haslearned(plr,spell)) {
                continue;
            }
            n++;
        }
    }
    return(n);
}

int numready(struct sasplr *plr)
{
    int n;
    int spell;
    struct sasusr *usr;

    n=0;
    if (usesmagic(plr) && (usr=usrof(plr->chan))!=NULL) {
        for (spell=0;numspells()>spell;spell++) {
            if (!(usr->ready[spell/8]&(1<<(spell%8)))) {
                continue;
            }
            n++;
        }
    }
    return(n);
}

int chant(void)
{
    int spell;

    if (usesmagic(sasplr)) {
        curspell=spells;
        for (spell=0;numspells()>spell;spell++,curspell++) {
            if (!haslearned(sasplr,spell) || !nextis(curspell->words)) {
                continue;
            }
            sasusr->ready[spell/8]|=1<<(spell%8);
            losepts(sasplr,PTS_MAGIC,spellcost());
            return(1);
        }
    }
    return(0);
}

void forgetready(struct sasplr *plr)
{
    int spell;
    struct sasusr *usr;

    if (usesmagic(plr) && (usr=usrof(plr->chan))!=NULL) {
        spell=0;
        while (numspells()>spell) {
            unready(usr,spell);
            spell++;
        }
    }
}

void unready(struct sasusr *usr,int spell)
{
    usr->ready[spell/8]&=~(1<<(spell%8));
}

int haslearned(struct sasplr *plr,int spell)
{
    if (plr->spells[spell/8]&(1<<(spell%8))) {
        return(1);
    }
    return(0);
}

int isready(struct sasusr *usr,int spell)
{
    if (usr->ready[spell/8]&(1<<(spell%8))) {
        return(1);
    }
    return(0);
}

int firstready(void)
{
    int spell;

    spell=0;
    while (numspells()>spell) {
        if (isready(sasusr,spell)) {
            return(spell);
        }
        spell++;
    }
    return(-1);
}

int spellcost(void)
{
    int n;

    n=curspell->points;
    if (curspell->flags&SPF_BYLEVEL) {
        n+=sasplr->level/4;
    }
    return(n);
}

void spellround(void)
{
    int n;

    n=0;
    actptr=activspls;
    for (;n<NACTIVE;n++,actptr++) {
        if (actptr->plr==NULL || --actptr->rounds>0) {
            continue;
        }
        xprfmsg(SPLWOF,spells[actptr->spell].name);
        sendto(actptr->plr);
        setmem((char *)actptr,sizeof(struct activspl),0);
    }
}

void endspells(struct sasplr *plr)
{
    int n;

    n=0;
    actptr=activspls;
    for (;n<NACTIVE;n++,actptr++) {
        if (actptr->plr!=plr) {
            continue;
        }
        setmem((char *)actptr,sizeof(struct activspl),0);
    }
}

int enchant(int msg,int rounds)
{
    if (rounds<0) {
        rounds=(((sasplr->level+2)/3)<<1)+8;
    }
    if (spelltarget()) {
        if (enchantchar(othplr,rounds,msg)) {
            return(1);
        }
    } else if (enchantchar(sasplr,rounds,msg)) {
        return(1);
    }
    return(-1);
}

int enchantchar(struct sasplr *plr,int rounds,int msg)
{
    othplr=plr;
    if (rounds==0 || spellon(plr,spellnum) || freeactive()) {
        if (rounds>0) {
            actptr->spell=spellnum;
            actptr->rounds=rounds;
            actptr->level=sasplr->level;
            actptr->plr=plr;
        }
        if (msg!=0) {
            xprfmsg(msg);
        } else {
            xprfmsg(SPLACT,curspell->name);
        }
        sendto(plr);
        return(1);
    }
    tellmsg(SPFAIL);
    return(0);
}

int freeactive(void)
{
    int n;

    n=0;
    actptr=activspls;
    while (n<NACTIVE) {
        if (actptr->spell==0) {
            return(1);
        }
        n++;
        actptr++;
    }
    return(0);
}

void spellexp(void)
{
    gainexp(sasplr,10L*spellcost());
}

int transcribe(void)
{
    int type;
    int other;
    int spell;
    int hand;

    if (endofcmd()) {
        xprfmsg(POOFOSO,thechar(sasplr));
        tellbeside(sasplr);
        if ((other=handholding(sasplr,ITM_SPELLBOOK))>=0) {
            hand=otherhand(other);
            if ((type=sasplr->hands[hand].type)==ITM_SCROLL) {
                spell=sasplr->hands[hand].spell;
                if ((spell=spell-1)>=0 && mayknow(spell)) {
                    learnspell(sasplr,spell);
                }
            }
            if (type>0) {
                tellmsg(POOFOS,shortname(type));
                outofhand(sasplr,hand,0);
            } else {
                tellmsg(POOFOOP);
                losepts(sasplr,PTS_HIT,1);
            }
        } else if (handsempty(sasplr)) {
            tellmsg(POOFOOP);
            losepts(sasplr,PTS_HIT,1);
        } else {
            other=otherhand(freehand(sasplr));
            type=sasplr->hands[other].type;
            tellmsg(POOFOS,shortname(type));
            outofhand(sasplr,other,0);
        }
        return(-1);
    }
    return(0);
}

int aurashield(void)
{
    return(enchant(REDAUR,-1));
}

int firebolt(void)
{
    int points;
    struct sasplr *plr;

    hearnoise(0,sasplr,sasplr->x,sasplr->y,sasplr->z,"a fiery hiss",1,0,9);
    if (spelltarget()) {
        plr=othplr;
        provoke(sasplr,plr);
        points=rndint(2,5)*((sasplr->level+2)/3);
        points=damage(plr,points,7);
        xprfmsg(FBTHITO,thechar(sasplr),thechar(plr));
        tellroom2(sasplr,plr);
        xprfmsg(FBTHITO,thechar(sasplr),"you");
        sendto(plr);
        tellmsg(FBTHIT,thechar(plr),harmnames[harmlevel(plr,points)]);
        injure(plr,points,7);
        return(1);
    }
    losepts(sasplr,PTS_HIT,rndint(2,5));
    tellmsg(FBTBKF);
    return(-1);
}

int featherfall(void)
{
    return(enchant(0,-1));
}

int spearofice(void)
{
    int points;
    struct sasplr *plr;

    if (spelltarget()) {
        plr=othplr;
        provoke(sasplr,plr);
        points=rndint(1,10)+(((sasplr->level+2)/3)<<1);
        points=damage(plr,points,7);
        xprfmsg(SICHITO,thechar(sasplr),thechar(plr));
        tellroom2(sasplr,plr);
        xprfmsg(SICHITO,thechar(sasplr),"you");
        sendto(plr);
        tellmsg(SICHIT,thechar(plr),harmnames[harmlevel(plr,points)]);
        injure(plr,points,7);
        return(1);
    }
    hearnoise(0,sasplr,sasplr->x,sasplr->y,sasplr->z,"a sharp explosion",1,0,9);
    losepts(sasplr,PTS_HIT,rndint(1,10));
    tellmsg(SICBKF);
    return(-1);
}

int fireball(void)
{
    int x;
    int y;
    int steps;

    x=sasplr->x;
    y=sasplr->y;
    if ((steps=getroute())<=4 && endofcmd()) {
        routeblocked(x,y,sasplr->z,min(4,steps),CEL_OPAQUE);
        x=walkx;
        y=walky;
    }
    if (startfx(x,y,sasplr->z,CEL_WALL|CEL_WATER)) {
        fxptr->flags|=CEL_FIRE;
        fxcell(x,y,0,1);
        hearnoise(0,NULL,x,y,sasplr->z,"the roar of a fire",1,0,9);
        return(1);
    }
    return(-1);
}

int wallofflames(void)
{
    int dir;
    int y;
    int x;
    int stop;

    x=sasplr->x;
    y=sasplr->y;
    if ((dir=getdir())>=1 && dir<=8 && endofcmd()) {
        x=sasplr->x+dirx[dir];
        y=sasplr->y+diry[dir];
    } else {
        dir=rndint(1,8);
    }
    stop=65;
    if (startfx(x,y,sasplr->z,CEL_WALL|CEL_WATER)) {
        fxptr->flags|=CEL_FIRE;
        fxspread(x,y,dir,1,stop,1);
        hearnoise(0,NULL,x,y,sasplr->z,"the roar of a fire",1,0,9);
        return(1);
    }
    return(-1);
}

int darkness(void)
{
    int x;
    int y;
    int steps;

    x=sasplr->x;
    y=sasplr->y;
    if ((steps=getroute())<=4 && endofcmd()) {
        routeblocked(x,y,sasplr->z,min(4,steps),CEL_OPAQUE);
        x=walkx;
        y=walky;
    }
    if (startfx(x,y,sasplr->z,CEL_WALL)) {
        fxptr->flags|=CEL_OPAQUE|CEL_DARK;
        fxsquare((sasplr->level+2)/3-1,1,0);
        return(1);
    }
    return(-1);
}

int wakeoffear(void)
{
    int n;

    if (endofcmd()) {
        for (n=nnpcs,n=-n;n<0;n++) {
            pointother(whois(n));
            if (isdead(othplr) || !cansee(sasplr,othplr)) {
                continue;
            }
            pointnpc(othplr);
            settarget(sasplr,NPF_FLEE);
        }
        return(1);
    }
    return(0);
}

int coneofflames(void)
{
    int dir;

    if ((dir=getdir())<1 || dir>8 || !endofcmd()) {
        dir=0;
    }
    return(flamecone(dir));
}

int flamecone(int dir)
{
    int y;
    int n;
    int x;
    int z;
    int stop;
    int size;

    x=sasplr->x;
    y=sasplr->y;
    if (dir!=0) {
        x+=dirx[dir];
        y+=diry[dir];
    }
    z=sasplr->z;
    stop=CEL_WALL|CEL_WATER;
    if (startfx(x,y,z,CEL_WALL|CEL_WATER)) {
        fxptr->flags|=CEL_FIRE;
        fxptr->rounds=1;
        size=5;
        n=0;
        do {
            switch (dir) {
            case DIR_EAST:
            case DIR_WEST:
                fxspread(x,y,dir,n,stop,1);
                x+=dirx[dir];
                break;
            case DIR_NORTHWEST:
            case DIR_SOUTHWEST:
                fxline(x,y,4,size-n,stop,1);
                y+=diry[dir];
                break;
            case DIR_NORTHEAST:
            case DIR_SOUTHEAST:
                fxline(x,y,3,size-n,stop,1);
                y+=diry[dir];
                break;
            default:
                fxspread(x,y,dir,n,stop,1);
                y+=diry[dir];
                break;
            }
        } while (++n<size);
        hearnoise(0,sasplr,sasplr->x,sasplr->y,sasplr->z,"the roar of a fire",1,0,9);
        return(1);
    }
    return(-1);
}

int icestorm(void)
{
    int x;
    int y;
    int steps;
    int stop;

    x=sasplr->x;
    y=sasplr->y;
    if ((steps=getroute())<=4 && endofcmd()) {
        routeblocked(x,y,sasplr->z,min(4,steps),CEL_OPAQUE);
        x=walkx;
        y=walky;
    }
    stop=65;
    if (startfx(x,y,sasplr->z,CEL_WALL|CEL_WATER)) {
        fxptr->flags|=CEL_ICE;
        fxsquare((sasplr->level+2)/3-1,stop,0);
        return(1);
    }
    return(-1);
}

int wizardeye(void)
{
    if (endofcmd()) {
        if (spellon(sasplr,spellnum) || freeactive()) {
            actptr->spell=spellnum;
            actptr->rounds=(((sasplr->level+2)/3)<<1)+8;
            actptr->level=sasplr->level;
            actptr->plr=sasplr;
            return(1);
        }
        tellmsg(SPFAIL);
        return(-1);
    }
    return(0);
}

int cloakofinvis(void)
{
    return(enchant(0,-1));
}

int fireblast(void)
{
    int x;
    int y;
    int steps;
    int stop;

    x=sasplr->x;
    y=sasplr->y;
    if ((steps=getroute())<=4 && endofcmd()) {
        routeblocked(x,y,sasplr->z,min(4,steps),CEL_OPAQUE);
        x=walkx;
        y=walky;
    }
    stop=65;
    if (startfx(x,y,sasplr->z,CEL_WALL|CEL_WATER)) {
        fxptr->flags|=CEL_FIRE;
        fxsquare((sasplr->level+2)/3-1,stop,1);
        hearnoise(0,NULL,x,y,sasplr->z,"the roar of a fire",1,0,9);
        return(1);
    }
    return(-1);
}

int detectinvis(void)
{
    return(enchant(0,-1));
}

int holyaura(void)
{
    return(enchant(WHIAUR,-1));
}

int curewounds(void)
{
    int n;

    if ((n=enchant(URCURD,0))>0) {
        restorepts(othplr,PTS_HIT,sasplr->level*5);
    }
    return(n);
}

int bless(void)
{
    return(enchant(URBLSD,-1));
}

int curepoison(void)
{
    return(curespell(CND_POISONED));
}

int curedisease(void)
{
    return(curespell(CND_DISEASED));
}

int cureparalysis(void)
{
    return(curespell(CND_PARALYZED));
}

int curespell(int cond)
{
    int n;

    if ((n=enchant(URCURD,0))>0) {
        cure(othplr,cond);
    }
    return(n);
}

int befriend(void)
{
    return(enchant(0,-1));
}

int stonetoflesh(void)
{
    return(raisecorpse(ITM_STATUE));
}

int resurrectspl(void)
{
    return(raisecorpse(ITM_CORPSE));
}

int raisecorpse(int type)
{
    int n;
    struct sasplr *plr;

    if (endofcmd()) {
        for (n=nnpcs,n=-n;nplayers>n;n++) {
            pointother(whois(n));
            plr=othplr;
            if (!isdead(plr) || !together(sasplr,plr) || findcorpse(plr)<0 ||
                    trsptr->item.type!=type) {
                continue;
            }
            revive(plr);
            return(1);
        }
        return(-1);
    }
    return(0);
}

void fxsquare(int size,int stop,int strike)
{
    int x;
    int y;

    if (size<0) {
        size=0;
    } else if (size>3) {
        size=3;
    }
    y=fxptr->y-size;
    while (fxptr->y+size>=y) {
        x=fxptr->x;
        x-=size;
        while (fxptr->x+size>=x) {
            fxcell(x,y,stop,strike);
            x++;
        }
        y++;
    }
}

void fxline(int x,int y,int dir,int n,int stop,int strike)
{
    int i;

    for (i=0;i<n;x+=dirx[dir],y+=diry[dir],i++) {
        fxcell(x,y,stop,strike);
    }
}

void fxspread(int x,int y,int dir,int n,int stop,int strike)
{
    int i;

    fxcell(x,y,stop,strike);
    i=1;
    while (i<=n) {
        switch (dir) {
        case DIR_EAST:
        case DIR_WEST:
            fxcell(x,y+i,stop,strike);
            fxcell(x,y-i,stop,strike);
            i++;
            break;
        case DIR_NORTHEAST:
        case DIR_SOUTHWEST:
            fxcell(x-i,y+i,stop,strike);
            fxcell(x+i,y-i,stop,strike);
            i++;
            break;
        case DIR_NORTHWEST:
        case DIR_SOUTHEAST:
            fxcell(x-i,y-i,stop,strike);
            fxcell(x+i,y+i,stop,strike);
            i++;
            break;
        default:
            fxcell(x-i,y,stop,strike);
            fxcell(x+i,y,stop,strike);
            i++;
            break;
        }
    }
}

int fxcell(int x,int y,int stop,int strike)
{
    int row;
    int col;
    int flags;

    if ((row=fxptr->y+3-y)>=0 && row<=7 && (col=fxptr->x+3-x)>=0 && col<=7 &&
            geticon(0,x,y,fxptr->z)) {
        flags=cellflags;
        if (clearline(x,y,fxptr->x,fxptr->y,fxptr->z,stop) && !(flags&stop)) {
            fxptr->rows[row]|=1<<(col+1);
            if (strike!=0) {
                fxstrike(x,y,fxptr->z);
            }
            return(1);
        }
    }
    return(0);
}

void fxstrike(int x,int y,int z)
{
    int n;

    for (n=nnpcs,n=-n;nplayers>n;n++) {
        pointother(whois(n));
        if (isdead(othplr) || !isat(othplr,x,y,z)) {
            continue;
        }
        if (fxptr->flags&CEL_FIRE) {
            burn(othplr);
        }
        provoke(sasplr,othplr);
    }
}

int startfx(int x,int y,int z,int stop)
{
    int icon;

    if ((icon=geticon(0,x,y,z))>0 && !(cellflags&stop) && freefx()) {
        fxptr->oldicon=(fxptr->icon=icon,icon);
        fxptr->x=x;
        fxptr->y=y;
        fxptr->z=z;
        fxptr->rounds=(sasplr->level<<1)+10;
        fxptr->level=sasplr->level;
        fxptr->flags=icons[icon-1].flags;
        return(1);
    }
    tellmsg(SPFAIL);
    return(0);
}

int freefx(void)
{
    int n;

    n=0;
    fxptr=mapfxs;
    while (n<NMAPFX) {
        if (fxptr->rounds==0) {
            return(1);
        }
        n++;
        fxptr++;
    }
    return(0);
}

void fxround(void)
{
    int i;

    for (i=0;i<NMAPFX;i++) {
        fxptr=mapfxs+i;
        if (fxptr->rounds<=0 || --fxptr->rounds>0) {
            continue;
        }
        setmem((char *)fxptr,sizeof(struct mapfx),0);
    }
}

int spelltarget(void)
{
    if ((nextis("at") || nextis("on")) && !endofcmd()) {
        getname(nxtcmd,NULL);
        if (findseen(namebuf) &&
                clearline(sasplr->x,sasplr->y,othplr->x,othplr->y,sasplr->z,CEL_OPAQUE)) {
            return(1);
        }
    }
    return(0);
}
