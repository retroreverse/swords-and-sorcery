/***************************************************************************
 *                                                                         *
 *   SASUTIL.C                                                             *
 *                                                                         *
 *   Utilities: items, conditions, points and statistics, names, the       *
 *   weapons and armor in use, and access to the map.                      *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

int breakpct[6] = {0,1,5,30,75,99};
char brackets[2][2] = {
  "[]",
  "<>"
};
int conbonus[26] = {0,-3,-2,-2,-1,-1,-1,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2};
int fgtbonus[26] = {0,-3,-2,-2,-1,-1,-1,0,0,0,0,0,0,0,0,1,2,3,4,5,5,6,6,6,7,7};
struct sasplr *looker;
int lookx;
int looky;
int mirrorx;
int mirrory;
int swapxy;

void sasutil(void)
{
}

int usesmagic(struct sasplr *plr)
{
    switch (plr->class) {
    case CLS_MAGE:
    case CLS_CLERIC:
        return(1);
    default:
        return(0);
    }
}

int isdead(struct sasplr *plr)
{
    if (hascond(plr,CND_DEAD)) {
        return(12);
    }
    if (hascond(plr,CND_ERADICATED)) {
        return(15);
    }
    if (hascond(plr,CND_FROZEN)) {
        return(14);
    }
    if (hascond(plr,CND_PETRIFIED)) {
        return(13);
    }
    return(0);
}

int enchantment(struct sasplr *plr,int what)
{
    int n;
    int i;
    int j;

    n=0;
    if (plr->chan>=0) {
        for (j=0;j<=LEFTHAND;j++) {
            n+=itembonus(plr->hands[j].type,what,1);
            n+=itembonus(plr->worn[j].type,what,0);
        }
        n+=itembonus(plr->robe.type,what,0);
        n+=itembonus(plr->armor.type,what,0);
        n+=itembonus(plr->head.type,what,0);
        n+=itembonus(plr->neck.type,what,0);
        n+=itembonus(plr->feet.type,what,0);
        n+=itembonus(plr->gloves.type,what,0);
        for (i=0;i<NRINGS;i++) {
            n+=itembonus(plr->rings[i].type,what,0);
        }
        switch (what) {
        case 13:
            if (spellon(plr,SPL_BLESS)) {
                n+=3;
            }
            break;
        }
    }
    return(n);
}

int itembonus(int type,int what,int held)
{
    int i;

    if (type>0 && (!held || items[type].flags&ITF_HELD)) {
        for (i=0;i<NBONUS;i++) {
            if (bonuses[items[type].bonus].what[i]==what) {
                return(bonuses[items[type].bonus].amount[i]);
            }
        }
    }
    return(0);
}

int itemsize(struct sasitem *item)
{
    if (iscorpse(item->type)) {
        if (findbyid(item->owner)) {
            return(bodysize(othplr));
        }
        return(7);
    }
    return(items[item->type].size);
}

int itemweight(struct sasitem *item)
{
    int n;

    if (iscorpse(item->type)) {
        if (findbyid(item->owner)) {
            if (isnpc(othplr) && othplr->race<1) {
                n=othnpc->type->weight;
            } else {
                n=races[othplr->race-1].weight;
            }
            switch (item->type) {
            case ITM_STATUE:
                n*=10;
                break;
            case ITM_BONES:
                n/=10;
                break;
            }
            return(n*10);
        }
        return(32000);
    }
    return(items[item->type].weight);
}

char *goldpieces(long gold)
{
    return(spr2("%ld gold piece%c",gold,gold!=1 ? 115 : 0));
}

long itemvalue(struct sasitem *item)
{
    if (item->flags&ITF_WORTHLESS) {
        return(0L);
    }
    if (contents(item)) {
        return(items[item->inside].value);
    }
    return(items[item->type].value);
}

int whichhand(char *s)
{
    if (startswith("right",s)) {
        return(0);
    }
    if (startswith("left",s)) {
        return(1);
    }
    return(-1);
}

int handholding(struct sasplr *plr,int type)
{
    if (type>0) {
        if (plr->hands[0].type==type) {
            return(0);
        }
        if (plr->hands[1].type==type) {
            return(1);
        }
    }
    return(-1);
}

int findinhands(struct sasplr *plr,char *s)
{
    int i;
    int type;

    parsenoun(s);
    if ((i=whichhand(nounbuf))>=0) {
        if ((type=plr->hands[i].type)>0) {
            sasusr->lastitm=type;
            return(i);
        }
        return(-1);
    } else {
        if (itemnamed(nounbuf,plr->hands)) {
            return(0);
        }
        if (itemnamed(nounbuf,&plr->hands[1])) {
            return(1);
        }
    }
    return(-1);
}

int findinsack(struct sasplr *plr,char *s)
{
    int n;
    int i;

    n=0;
    parsenoun(s);
    for (i=0;i<NSACK;i++) {
        sackptr=&plr->sack[i];
        if (!itemnamed(nounbuf,sackptr)) {
            continue;
        }
        n+=sackptr->qty;
        if (whichone>n) {
            continue;
        }
        return(i);
    }
    return(-1);
}

int findinlocker(char *s)
{
    int n;
    int i;

    n=0;
    parsenoun(s);
    for (i=0;i<NLOCKER;i++) {
        lkrptr=&sasusr->locker[i];
        if (!itemnamed(nounbuf,lkrptr)) {
            continue;
        }
        n+=lkrptr->qty;
        if (whichone>n) {
            continue;
        }
        return(i);
    }
    return(-1);
}

int findcorpse(struct sasplr *plr)
{
    int x;
    int i;
    int y;
    int z;

    x=plr->x;
    y=plr->y;
    z=plr->z;
    if ((i=firsttreasure(x,y,z,1))>=0) {
        trsptr=treasures+i;
        while (trsptr->x==x && trsptr->y==y && trsptr->z==z) {
            if (iscorpse(trsptr->item.type) && plr->id==trsptr->item.owner) {
                return(i);
            }
            if (++i>=ntreasure) {
                break;
            }
            trsptr++;
        }
    }
    return(-1);
}

int findtype(int x,int y,int z,int type)
{
    int i;

    if ((i=firsttreasure(x,y,z,1))>=0) {
        trsptr=treasures+i;
        while (trsptr->x==x && trsptr->y==y && trsptr->z==z) {
            if (trsptr->item.type==type) {
                return(i);
            }
            if (++i>=ntreasure) {
                break;
            }
            trsptr++;
        }
    }
    return(-1);
}

int findonground(int x,int y,int z,char *s)
{
    int n;

    parsenoun(s);
    if ((n=findnoun(x,y,z,0))<0) {
        return(findnoun(x,y,z,1));
    }
    return(n);
}

int findnoun(int x,int y,int z,int wild)
{
    int n;
    int i;

    n=0;
    if ((i=firsttreasure(x,y,z,wild))>=0) {
        trsptr=treasures+i;
        while (trsptr->x==x && trsptr->y==y && trsptr->z==z) {
            if (wild!=0 || !(trsptr->item.flags&ITF_WILD)) {
                if (itemnamed(nounbuf,&trsptr->item)) {
                    n+=trsptr->item.qty;
                    if (whichone<=n) {
                        return(i);
                    }
                }
            }
            if (++i>=ntreasure) {
                break;
            }
            trsptr++;
        }
    }
    return(-1);
}

void taketreasure(int index,int qty)
{
    struct treasure *trs;

    trs=treasures+index;
    if (!(trs->item.flags&ITF_FIXED)) {
        if (qty==0 || trs->item.qty==qty) {
            if (--ntreasure>index) {
                movmem((char *)(trs+1),(char *)trs,(ntreasure-index)*sizeof(struct treasure));
            }
            setmem((char *)(treasures+ntreasure),sizeof(struct treasure),0);
        } else {
            trs->item.qty-=qty;
        }
    }
}

int dropat(struct sasplr *plr,int x,int y,int z,struct sasitem *item,int quiet)
{
    int icon;
    struct sasplr *who;

    if (item->type>0 && item->qty>0) {
        if (item->flags&ITF_LIQUID) {
            return(1);
        }
        while ((icon=geticon(0,x,y,z))==0) {
            z--;
        }
        if (icon==ICO_BEHINDCTR) {
            return(1);
        }
        if (plr!=NULL && issurface(x,y,z)) {
            hearnoise(0,NULL,x,y,z,"a splash",1,0,9);
        }
        if (iswater(x,y,z)) {
            quiet=1;
            while (!isbottom(x,y,z)) {
                z--;
            }
            if (isopen(item)) {
                fillwith(item,geticon(0,x,y,z));
            }
        }
        readlegend(geticon(0,x,y,z));
        if (quiet==0) {
            if (item->flags&ITF_GLASS) {
                if (max(0,breakpct[legend->hardness])>=rndint(1,100)) {
                    who=NULL;
                    if (isat(plr,x,y,z)) {
                        xprfmsg(ITBROK,singular(item->type),legend->ground);
                        sendto(who=plr);
                    }
                    hearnoise(0,who,x,y,z,"the sound of glass shattering",1,0,9);
                    return(1);
                }
            }
            if (spill(item) && isat(sasplr,x,y,z)) {
                xprfmsg(SPILLED,singular(item->type));
                sendto(plr);
            }
        }
        if (addtreasure(x,y,z,item)) {
            if (!iscorpse(item->type)) {
                return(1);
            }
            if (findbyid(item->owner)) {
                othplr->x=x;
                othplr->y=y;
                othplr->z=z;
            }
            return(1);
        }
    }
    return(0);
}

void fillwith(struct sasitem *item,int icon)
{
    switch (icon) {
    case ICO_OCEANBOTTOM:
        item->inside=ITM_SALTWATER;
        break;
    default:
        item->inside=ITM_WATER;
        break;
    }
}

int addtreasure(int x,int y,int z,struct sasitem *item)
{
    int i;
    int n;
    struct treasure *trs;

    if (ntreasure<maxtreasure) {
        i=treasureplace(x,y,z);
        trs=treasures+i;
        if (ntreasure>i) {
            n=0;
            while (trs->x==x && trs->y==y && trs->z==z) {
                if (stackable(item,&trs->item)) {
                    trs->item.qty+=item->qty;
                    return(1);
                }
                n++;
                i++;
                trs++;
            }
            if (n<20) {
                movmem((char *)trs,(char *)(trs+1),(ntreasure-i)*sizeof(struct treasure));
                copyitem(item,&trs->item);
                trs->x=x;
                trs->y=y;
                trs->z=z;
                ntreasure++;
                return(1);
            }
        } else {
            copyitem(item,&trs->item);
            trs->x=x;
            trs->y=y;
            trs->z=z;
            ntreasure++;
            return(1);
        }
    }
    return(0);
}

int treasureplace(int x,int y,int z)
{
    int i;
    int lo;
    int hi;
    struct treasure *trs;

    lo=0;
    i=ntreasure;
    hi=ntreasure-1;
    while (lo<=hi) {
        i=lo+(hi-lo)/2;
        trs=&treasures[i];
        if (trs->x>x) {
            if (i==lo) {
                break;
            }
            hi=i-1;
        } else if (trs->x<x) {
            if (i==hi) {
                i++;
                break;
            }
            lo=i+1;
        } else {
            while (i>0) {
                i--;
                if (treasures[i].x!=x) {
                    i++;
                    break;
                }
            }
            break;
        }
    }
    trs=&treasures[i];
    if (trs->x==x && trs->y<=y) {
        if (trs->y<y) {
            lo=i;
            while (lo<=hi) {
                i=lo+(hi-lo)/2;
                trs=&treasures[i];
                if (trs->x!=x || trs->y>y) {
                    if (i==lo) {
                        break;
                    }
                    hi=i-1;
                } else if (trs->y<y) {
                    if (i==hi) {
                        i++;
                        break;
                    }
                    lo=i+1;
                } else {
                    while (i>0) {
                        i--;
                        if (treasures[i].y!=y) {
                            i++;
                            break;
                        }
                    }
                    break;
                }
            }
        }
        trs=&treasures[i];
        if (trs->y==y && trs->z<=z) {
            if (trs->z<z) {
                lo=i;
                while (lo<=hi) {
                    i=lo+(hi-lo)/2;
                    trs=&treasures[i];
                    if (trs->y!=y || trs->z>z) {
                        if (i==lo) {
                            break;
                        }
                        hi=i-1;
                    } else if (trs->z<z) {
                        if (i==hi) {
                            i++;
                            break;
                        }
                        lo=i+1;
                    } else {
                        while (i>0) {
                            i--;
                            if (treasures[i].z!=z) {
                                i++;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return(i);
}

int stackable(struct sasitem *a,struct sasitem *b)
{
    if (a->type==b->type && a->value==b->value && a->spell==b->spell && a->owner==b->owner &&
            a->inside==b->inside && a->flags==b->flags && a->qty+b->qty>0) {
        return(1);
    }
    return(0);
}

void clearitem(struct sasitem *item)
{
    setmem((char *)item,sizeof(struct sasitem),0);
}

void makeitem(int type,int qty,struct sasitem *item)
{
    int vessel;
    int liquid;

    vessel=0;
    liquid=0;
    if (type>0 && qty>0) {
        clearitem(item);
        switch (type) {
        case ITM_ALE:
            vessel=ITM_MUG3;
            break;
        case ITM_WINE:
            vessel=ITM_MUG2;
            break;
        case ITM_WATER:
        case ITM_COFFEE:
            vessel=ITM_MUG1;
            break;
        case ITM_HEALING:
            vessel=ITM_BOTTLE1;
            break;
        case ITM_CUREPOISON:
            vessel=ITM_BOTTLE2;
            break;
        case ITM_CUREDISEASE:
            vessel=ITM_BOTTLE4;
            break;
        case ITM_STRENGTH:
            vessel=ITM_BOTTLE3;
            break;
        case ITM_SCROLL:
            item->spell=rndint(1,numspells());
            break;
        case ITM_RING1:
            item->spell=1;
            break;
        }
        if (vessel>0) {
            liquid=type;
            type=vessel;
        }
        item->type=type;
        item->value=items[type].value;
        item->flags=items[type].flags;
        item->qty=qty;
        item->inside=liquid;
        if (items[type].kind==ITK_GEM) {
            if (rndint(1,100)>50) {
                item->value+=(item->value*(rndint(1,6)*10)+50L)/100L;
            } else {
                item->value-=(item->value*(rndint(1,4)*10)+50L)/100L;
                if (item->value<1L) {
                    item->value=1L;
                }
            }
        }
    }
}

void moveitem(struct sasitem *from,struct sasitem *to)
{
    copyitem(from,to);
    clearitem(from);
}

void copyitem(struct sasitem *from,struct sasitem *to)
{
    movmem((char *)from,(char *)to,sizeof(struct sasitem));
}

int otherhand(int hand)
{
    if (hand==0) {
        return(1);
    }
    return(0);
}

int freehand(struct sasplr *plr)
{
    if (plr->hands[0].type==0) {
        return(0);
    }
    if (plr->hands[1].type==0) {
        return(1);
    }
    return(-1);
}

int handsfull(struct sasplr *plr)
{
    if (plr->hands[0].type>0 && plr->hands[1].type>0) {
        return(1);
    }
    return(0);
}

int handsempty(struct sasplr *plr)
{
    if (plr->hands[0].type==0 && plr->hands[1].type==0) {
        return(1);
    }
    return(0);
}

void setusrflags(struct sasplr *plr,long flags)
{
    struct sasusr *usr;

    if ((usr=usrof(plr->chan))!=NULL) {
        usr->flags|=flags;
    }
}

void clrusrflags(struct sasplr *plr,long flags)
{
    struct sasusr *usr;

    if ((usr=usrof(plr->chan))!=NULL) {
        usr->flags&=~flags;
    }
}

void cure(struct sasplr *plr,int cond)
{
    int i;

    for (i=0;i<NCONDS;i++) {
        if (plr->conds[i].cond!=cond) {
            continue;
        }
        endcond(plr,i);
    }
}

void cureall(struct sasplr *plr)
{
    int i;

    for (i=0;i<NCONDS;i++) {
        if (plr->conds[i].cond<=0) {
            continue;
        }
        endcond(plr,i);
    }
}

void endcond(struct sasplr *plr,int i)
{
    int cond;

    cond=plr->conds[i].cond;
    if (i<16) {
        movmem(&plr->conds[i+1].cond,&plr->conds[i].cond,(NCONDS-(i+1))*sizeof(struct sascond));
    }
    setmem(&plr->conds[NCONDS-1].cond,sizeof(struct sascond),0);
    switch (cond) {
    case CND_PARALYZED:
    case CND_STUNNED:
        resetinput(plr->chan);
        break;
    case CND_DEAD:
    case CND_PETRIFIED:
    case CND_FROZEN:
    case CND_ERADICATED:
        removecorpse(plr,1);
        break;
    }
}

void addcond(struct sasplr *plr,int cond,int delay,int rounds,int amount,int every)
{
    int i;

    if (delay>0) {
        delay++;
    }
    if ((i=findcond(plr,cond))>=0) {
        switch (cond) {
        case CND_PARALYZED:
        case CND_STUNNED:
            break;
        default:
            if (plr->conds[i].delay>0 && plr->conds[i].delay<delay) {
                plr->conds[i].delay=delay;
            }
            plr->conds[i].rounds+=rounds;
            if (plr->conds[i].amount<amount) {
                plr->conds[i].amount=amount;
            }
            break;
        }
    } else {
        if (delay==0) {
            begincond(plr,cond);
        }
        movmem((char *)&plr->conds[0].cond,(char *)&plr->conds[1].cond,
                (NCONDS-1)*sizeof(struct sascond));
        plr->conds[0].cond=cond;
        plr->conds[0].delay=delay;
        plr->conds[0].rounds=rounds;
        plr->conds[0].amount=amount;
        plr->conds[0].every=every;
        plr->conds[0].wait=0;
    }
}

void begincond(struct sasplr *plr,int cond)
{
    switch (cond) {
    case CND_PARALYZED:
    case CND_STUNNED:
        resetinput(plr->chan);
        setusrflags(plr,USF_WAKE);
        xprf("%s is %s.\r",thechar(plr),condnames[cond]);
        tellroom(plr);
        break;
    case CND_PETRIFIED:
        xprf("%s has turned to stone.\r",thechar(plr));
        tellroom(plr);
        xprfmsg(FSTIFF);
        sendto(plr);
        break;
    case CND_FROZEN:
    case CND_ERADICATED:
        xprf("%s has been %s.\r",thechar(plr),condnames[cond]);
        tellroom(plr);
        break;
    case CND_POISONED:
    case CND_DISEASED:
        xprfmsg(FLSICK);
        sendto(plr);
        break;
    }
}

int hasconds(struct sasplr *plr)
{
    int i;

    for (i=0;i<NCONDS;i++) {
        if (plr->conds[i].cond>0) {
            return(1);
        }
    }
    return(0);
}

int hascond(struct sasplr *plr,int cond)
{
    if (findcond(plr,cond)>=0) {
        return(1);
    }
    return(0);
}

int findcond(struct sasplr *plr,int cond)
{
    int i;

    for (i=0;i<NCONDS;i++) {
        if (plr->conds[i].cond!=cond || plr->conds[i].delay>0) {
            continue;
        }
        return(i);
    }
    return(-1);
}

void runconds(struct sasplr *plr)
{
    int i;
    struct sascond *cnd;

    for (i=0;i<NCONDS;i++) {
        cnd=&plr->conds[i];
        if (cnd->cond==0) {
            break;
        }
        if (cnd->delay>0) {
            if (cnd->delay-1==0) {
                begincond(plr,cnd->cond);
            }
            cnd->delay--;
            continue;
        }
        if (cnd->wait>0) {
            cnd->wait--;
            continue;
        }
        cnd->wait=cnd->every;
        switch (cnd->cond) {
        case CND_POISONED:
            losepts(plr,PTS_HIT,cnd->amount);
            if (--cnd->amount>0) {
                break;
            }
            cnd->rounds=0;
            break;
        case CND_DISEASED:
            losepts(plr,PTS_HIT,cnd->amount++);
            break;
        }
        if (cnd->rounds>0) {
            cnd->rounds--;
        }
        if (cnd->rounds==0) {
        } else {
            continue;
        }
        endcond(plr,i);
    }
}

int ishelpless(struct sasplr *plr)
{
    if (hascond(plr,CND_STUNNED)) {
        return(8);
    }
    if (hascond(plr,CND_PARALYZED)) {
        return(4);
    }
    return(0);
}

int resists(struct sasplr *plr,int plus)
{
    return(chance(getstat(plr,STA_LUCK)+plus));
}

int burden(struct sasplr *plr)
{
    int load;
    int most;

    if (plr->race>=1) {
        load=curload(plr);
        most=maxload(plr);
        if (percent(80,most)<load) {
            return(4);
        }
        if (percent(60,most)<load) {
            return(3);
        }
        if (percent(40,most)<load) {
            return(2);
        }
        if (percent(20,most)<load) {
            return(1);
        }
    }
    return(0);
}

int maxload(struct sasplr *plr)
{
    return(getstat(plr,STA_STR)*12);
}

int curload(struct sasplr *plr)
{
    long n;

    n=0L;
    n+=stackweight(plr->hands);
    n+=stackweight(&plr->hands[1]);
    n+=stackweight(plr->worn);
    n+=stackweight(&plr->worn[1]);
    n+=stackweight(&plr->robe);
    n+=stackweight(&plr->armor);
    n+=stackweight(&plr->head);
    n+=stackweight(&plr->neck);
    n+=stackweight(&plr->feet);
    n+=stackweight(&plr->gloves);
    n=n/10L;
    n+=sackload(plr);
    n+=beltload(plr);
    return(n);
}

int beltload(struct sasplr *plr)
{
    int i;
    long n;

    n=0L;
    for (i=0;i<NBELT;i++) {
        if (plr->belt[i].type!=0) {
            continue;
        }
        n+=stackweight(&plr->belt[i]);
    }
    return((int)(n/10L));
}

int sackload(struct sasplr *plr)
{
    int i;
    long n;

    n=0L;
    for (i=0;i<NSACK;i++) {
        if (plr->sack[i].type<=0) {
            continue;
        }
        n+=stackweight(&plr->sack[i]);
    }
    return((int)(n/10L));
}

long stackweight(struct sasitem *item)
{
    return(itemweight(item)*(long)item->qty);
}

int cansee(struct sasplr *plr,struct sasplr *other)
{
    if (!isunseen(plr,other) && cansquare(plr,other->x,other->y,other->z,other->plane)) {
        return(1);
    }
    return(0);
}

int cansquare(struct sasplr *plr,int x,int y,int z,int plane)
{
    int col;
    int row;
    int first;
    int last;
    int temp;

    if (plr->plane!=plane) {
        return(0);
    }
    col=viewcol(plr,x);
    row=viewrow(plr,y);
    if (misc->time>=4320) {
        first=3;
        last=7;
    } else if (misc->time>=3600) {
        first=2;
        last=8;
    } else {
        first=1;
        last=9;
    }
    if (plr->z!=z || col<first || col>last || row<first || row>last) {
        return(0);
    }
    if (spellon(plr,SPL_WIZARDEYE)) {
        return(1);
    }
    if (hasflag(plr->x,plr->y,plr->z,CEL_DARK)) {
        return(0);
    }
    looker=plr;
    lookx=x;
    looky=y;
    mirrorx=0;
    mirrory=0;
    swapxy=0;
    if (col>5) {
        col=5-(col-5);
        mirrorx=1;
    }
    if (row>5) {
        row=5-(row-5);
        mirrory=1;
    }
    if (col<row) {
        temp=col;
        col=row;
        row=temp;
        swapxy=1;
    }
    switch (row) {
    case 1:
        switch (col) {
        case 1:
            if (blocked(1,1)) {
                return(0);
            }
            if (blocked(2,2)) {
                return(0);
            }
            if (blocked(3,3)) {
                return(0);
            }
            break;
        case 2:
            if (blocked(1,1)) {
                return(0);
            }
            if (blocked(1,2)) {
                return(0);
            }
            if (blocked(2,2)) {
                return(0);
            }
            if (blocked(2,3)) {
                return(0);
            }
            break;
        case 3:
            if (blocked(1,1)) {
                return(0);
            }
            if (blocked(1,2)) {
                return(0);
            }
            if (blocked(1,3)) {
                return(0);
            }
            break;
        case 4:
            if (blocked(0,1) && blocked(1,1)) {
                return(0);
            }
            if (blocked(0,2) && blocked(1,2)) {
                return(0);
            }
            if (blocked(0,3) && blocked(1,3)) {
                return(0);
            }
            break;
        case 5:
            if (blocked(0,1)) {
                return(0);
            }
            if (blocked(0,2)) {
                return(0);
            }
            if (blocked(0,3)) {
                return(0);
            }
            break;
        }
        break;
    case 2:
        switch (col) {
        case 2:
            if (blocked(1,1)) {
                return(0);
            }
            if (blocked(2,2)) {
                return(0);
            }
            break;
        case 3:
            if (blocked(1,1)) {
                return(0);
            }
            if (blocked(1,2)) {
                return(0);
            }
            break;
        case 4:
            if (blocked(0,1) && blocked(1,1)) {
                return(0);
            }
            if (blocked(0,2) && blocked(1,2)) {
                return(0);
            }
            break;
        case 5:
            if (blocked(0,1)) {
                return(0);
            }
            if (blocked(0,2)) {
                return(0);
            }
            break;
        }
        break;
    case 3:
        switch (col) {
        case 3:
            if (blocked(1,1)) {
                return(0);
            }
            break;
        case 4:
            if (blocked(0,1) && blocked(1,1)) {
                return(0);
            }
            break;
        case 5:
            if (blocked(0,1)) {
                return(0);
            }
            break;
        }
        break;
    }
    return(!hasflag(x,y,z,CEL_DARK));
}

int blocked(int dx,int dy)
{
    int x;
    int y;
    int n;

    x=lookx;
    y=looky;
    if (swapxy!=0) {
        n=dx;
        dx=dy;
        dy=n;
    }
    if (mirrorx!=0) {
        dx=-dx;
    }
    if (mirrory!=0) {
        dy=-dy;
    }
    x+=dx;
    y+=dy;
    if (hasflag(x,y,looker->z,CEL_OPAQUE|CEL_DARK)) {
        return(1);
    }
    return(0);
}

int charnamed(char *s,struct sasplr *plr)
{
    if (samename(s,(char *)plr)) {
        return(1);
    }
    if (isnpc(plr) && samename(s,othnpc->type->plural)) {
        return(1);
    }
    return(0);
}

int itemnamed(char *s,struct sasitem *item)
{
    if (item->type>0) {
        if (typenamed(s,item->type)) {
            return(1);
        }
        if (contents(item) && typenamed(s,item->inside)) {
            return(1);
        }
    }
    return(0);
}

int typenamed(char *s,int type)
{
    if (singnamed(s,type) || plurnamed(s,type)) {
        sasusr->lastitm=type;
        return(1);
    }
    return(0);
}

int singnamed(char *s,int type)
{
    if (sasusr->lastitm>0 && isit(s)) {
        s=singular(sasusr->lastitm);
    }
    if (samename(s,items[type].name)) {
        return(1);
    }
    return(0);
}

int plurnamed(char *s,int type)
{
    if (sasusr->lastitm>0 && isit(s)) {
        s=plural(sasusr->lastitm);
    }
    if (samename(s,items[type].plural)) {
        return(1);
    }
    return(0);
}

int typebegins(char *s,int type)
{
    if (singbegins(s,type) || plurbegins(s,type)) {
        sasusr->lastitm=type;
        return(1);
    }
    return(0);
}

int singbegins(char *s,int type)
{
    if (sasusr->lastitm>0 && isit(s)) {
        s=singular(sasusr->lastitm);
    }
    if (beginswith(s,items[type].name)) {
        return(1);
    }
    return(0);
}

int plurbegins(char *s,int type)
{
    if (sasusr->lastitm>0 && isit(s)) {
        s=plural(sasusr->lastitm);
    }
    if (beginswith(s,items[type].plural)) {
        return(1);
    }
    return(0);
}

int isit(char *s)
{
    if (startswith("it",s) || startswith("them",s)) {
        return(1);
    }
    return(0);
}

char *itemname(int type,int qty,int plain)
{
    if (qty>1) {
        if (plain!=0) {
            return(plural(type));
        }
        return(items[type].plural);
    }
    if (plain!=0) {
        return(singular(type));
    }
    return(items[type].name);
}

char *singular(int type)
{
    return(plainname(items[type].name));
}

char *plural(int type)
{
    return(plainname(items[type].plural));
}

char *anitem(int type)
{
    if (items[type].flags&ITF_LIQUID) {
        return(singular(type));
    }
    return(article(singular(type)));
}

int beginswith(char *s,char *name)
{
    if (startswith(plainname(name),s)) {
        return(1);
    }
    if (startswith(nounpart(name),s)) {
        return(1);
    }
    if (startswith(adjpart(name),s)) {
        return(1);
    }
    return(0);
}

int samename(char *s,char *name)
{
    if (sameto(s,plainname(name))) {
        return(1);
    }
    if (sameto(s,nounpart(name))) {
        return(1);
    }
    if (sameto(s,adjpart(name))) {
        return(1);
    }
    return(0);
}

void getname(char *from,char *to)
{
    char *s;
    char *save;

    save=NULL;
    if (to==NULL) {
        save=nxtcmd;
        while (!endofcmd()) {
            getword();
        }
        to=nxtcmd;
    }
    while (from<to && *from==' ') {
        from++;
    }
    s=namebuf;
    while (*from!=0 && from<to) {
        if (*from==' ') {
            if (from[1]==' ' || from[1]==0 || from+1==to) {
                from++;
                continue;
            }
        }
        *s=*from;
        from++;
        s++;
    }
    *s=0;
    if (save!=NULL) {
        nxtcmd=save;
    }
}

void parsenoun(char *s)
{
    char *to;

    while (*s==' ') {
        s++;
    }
    to=nounbuf;
    while (isalpha(*s) || *s==' ') {
        if (*s==' ' && !isalpha(s[1])) {
            s++;
            continue;
        }
        *to=*s;
        s++;
        to++;
    }
    *to=0;
    numbered=0;
    if (*s++!='#') {
        whichone=1;
    } else if (!isdigit(*s)) {
        whichone=1;
    } else {
        whichone=atol(s);
        numbered=1;
    }
}

char *shortname(int type)
{
    return(shorten(items[type].name));
}

char *shorten(char *name)
{
    char *s;

    s=nounpart(name);
    if (sameas(s,plainname(name))) {
        return(adjpart(name));
    }
    return(s);
}

char *nounpart(char *name)
{
    return(takepart(0,name));
}

char *adjpart(char *name)
{
    return(takepart(1,name));
}

char *takepart(int part,char *name)
{
    int i;
    int j;
    char *s;
    char *buf;

    i=0;
    buf=spaces(79);
    s=name;
    while (*s!=0 && brackets[part][0]!=*s) {
        s++;
    }
    if (*s++==0) {
        s=name;
    }
    j=abs(part-1);
    for (;i<NAMELEN && *s!=0 && brackets[part][1]!=*s;s++) {
        if (brackets[j][0]==*s || brackets[j][1]==*s) {
            continue;
        }
        buf[i]=*s;
        i++;
    }
    return(buf);
}

char *plainname(char *name)
{
    int i;
    char *buf;

    i=0;
    buf=spaces(79);
    for (;i<NAMELEN && *name!=0;name++) {
        switch (*name) {
        case '<':
        case '>':
        case '[':
        case ']':
            break;
        default:
            buf[i]=*name;
            i++;
            break;
        }
    }
    return(buf);
}

int startswith(char *word,char *s)
{
    do {
        if (tolower(*word)!=tolower(*s)) {
            return(0);
        }
        word++;
        s++;
    } while (*word!=0);
    word--;
    if (isalpha(*word) && isalpha(*s)) {
        return(0);
    }
    if (isdigit(*word) && isdigit(*s)) {
        return(0);
    }
    return(1);
}

int harmlevel(struct sasplr *plr,int points)
{
    int n;

    n=getpts(plr,PTS_HIT,0);
    if (points>0) {
        if (percent(20,n)>points) {
            return(1);
        }
        if (percent(40,n)>points) {
            return(2);
        }
        if (percent(60,n)>points) {
            return(3);
        }
        if (percent(80,n)>points) {
            return(4);
        }
        if (points<n) {
            return(5);
        }
        return(6);
    }
    return(0);
}

int healthlevel(struct sasplr *plr)
{
    int points;
    int n;

    n=getpts(plr,PTS_HIT,0);
    points=getpts(plr,PTS_HIT,1);
    if (n>=points) {
        return(0);
    }
    if (percent(80,points)<n) {
        return(1);
    }
    if (percent(60,points)<n) {
        return(2);
    }
    if (percent(40,points)<n) {
        return(3);
    }
    if (percent(20,points)<n) {
        return(4);
    }
    if (n>0) {
        return(5);
    }
    return(6);
}

int rollhits(struct sasplr *plr,int level)
{
    int i;
    int n;

    n=classes[plr->class-1].hitdie;
    if (level>1) {
        n=rndint(1,n);
    }
    i=getstat(plr,STA_CON);
    i=max(0,i);
    i=min(25,i);
    if (plr->class==CLS_FIGHTER) {
        n+=fgtbonus[i];
    } else {
        n+=conbonus[i];
    }
    if (n<1) {
        return(1);
    }
    return(n);
}

int getstat(struct sasplr *plr,int stat)
{
    int n;

    n=plr->stats[stat];
    n+=enchantment(plr,stat+BON_STATS);
    return(n);
}

int getpts(struct sasplr *plr,int kind,int max)
{
    int n;

    n=plr->pts[kind][max];
    n+=enchantment(plr,kind+BON_POINTS);
    if (n<0) {
        n=0;
    } else if (n>999) {
        n=999;
    }
    return(n);
}

int setpts(struct sasplr *plr,int kind,int points,int absolute)
{
    if (points!=0) {
        if (kind!=1 || usesmagic(plr)) {
            if (absolute!=0) {
                points-=getpts(plr,kind,1);
                plr->pts[kind][1]+=points;
                plr->pts[kind][0]=plr->pts[kind][1];
            } else {
                plr->pts[kind][1]+=points;
                plr->pts[kind][0]+=points;
            }
            return(1);
        }
    }
    return(0);
}

int losepts(struct sasplr *plr,int kind,int points)
{
    int n;

    if ((n=getpts(plr,kind,0))>0) {
        if (points==0 || points>n) {
            plr->pts[kind][0]-=n;
        } else if (points<0) {
            if (-points<n) {
                plr->pts[kind][0]-=n+points;
            }
        } else {
            plr->pts[kind][0]-=points;
        }
        return(1);
    }
    return(0);
}

int restorepts(struct sasplr *plr,int kind,int points)
{
    int most;
    int now;
    int total;

    now=getpts(plr,kind,0);
    most=getpts(plr,kind,1);
    if (points!=0 && now<most) {
        if (points<0) {
            plr->pts[kind][0]+=most-now;
        } else {
            if ((total=now+points)>most) {
                points-=total-most;
            }
            plr->pts[kind][0]+=points;
        }
        return(1);
    }
    return(0);
}

void setstat(struct sasplr *plr,int stat,int points,int absolute)
{
    if (points!=0) {
        if (absolute!=0) {
            points-=getstat(plr,stat);
        }
        plr->stats[stat]+=points;
    }
}

int bodysize(struct sasplr *plr)
{
    if (isnpc(plr) && plr->race<1) {
        return(othnpc->type->size);
    }
    return(races[plr->race-1].size);
}

int isowner(struct sasitem *item)
{
    if (item->owner==0L || sasplr->id==item->owner) {
        return(1);
    }
    return(0);
}

int findbyid(long id)
{
    int i;

    if (id<0L) {
        if (nnpcs>(id<0L ? -id : id)) {
            pointother((int)id);
            return(1);
        }
    } else if (id>0L) {
        for (i=0;nplayers>i;i++) {
            pointother(whois(i));
            if (othplr->id==id) {
                return(1);
            }
        }
    }
    return(0);
}

char *hisher(struct sasplr *plr)
{
    if (plr->race<1) {
        return("its");
    }
    if (plr->sex==SEX_MALE) {
        return("his");
    }
    return("her");
}

char *heshe(struct sasplr *plr)
{
    if (plr->race<1) {
        return("it");
    }
    if (plr->sex==SEX_MALE) {
        return("he");
    }
    return("she");
}

int isunseen(struct sasplr *plr,struct sasplr *other)
{
    if (isdead(other)) {
        return(1);
    }
    if (other->flags&PLF_HIDDEN) {
        return(1);
    }
    if (spellon(other,SPL_CLOAKOFINVISIBILITY)) {
        return(!seesall(plr));
    }
    return(0);
}

int seesall(struct sasplr *plr)
{
    if (spellon(plr,SPL_DETECTINVISIBILITY)) {
        return(1);
    }
    return(0);
}

int ischar(int who)
{
    if (sasplr->chan!=who) {
        pointother(who);
        if (!isunseen(sasplr,othplr) && charnamed(nounbuf,othplr)) {
            return(1);
        }
    }
    return(0);
}

int findchar(char *s)
{
    int n;
    int i;

    n=0;
    parsenoun(s);
    for (i=nnpcs,i=-i;nplayers>i;i++) {
        if (!ischar(whois(i)) || ++n!=whichone) {
            continue;
        }
        return(1);
    }
    return(0);
}

int findseen(char *s)
{
    int i;
    int n;
    struct seen *line;

    n=0;
    parsenoun(s);
    i=0;
    line=sasusr->seen;
    for (;i<NSEEN;i++,line++) {
        if (isalpha(line->letter) && ischar(line->plr->chan)) {
            n+=line->count;
            if (whichone<=n) {
                return(1);
            }
        }
    }
    return(0);
}

int findbeside(char *s)
{
    int n;
    struct seen *line;

    parsenoun(s);
    if (numbered!=0) {
        return(findseen(s) && together(sasplr,othplr));
    }
    n=0;
    line=sasusr->seen;
    for (;n<NSEEN;n++,line++) {
        if (isalpha(line->letter) && ischar(line->plr->chan) && together(sasplr,othplr)) {
            return(1);
        }
    }
    return(0);
}

char *charname(struct sasplr *plr)
{
    return(nameto(sasplr,plr));
}

char *charplural(struct sasplr *plr)
{
    return(pluralto(sasplr,plr));
}

char *thechar(struct sasplr *plr)
{
    return(thenameto(sasplr,plr));
}

char *achar(struct sasplr *plr)
{
    return(anameto(sasplr,plr));
}

char *nameto(struct sasplr *plr,struct sasplr *other)
{
    if (isdead(other)) {
        return(spr2("disembodied soul"));
    }
    if (isunseen(plr,other)) {
        return(spr2("unseen force"));
    }
    return(other->name);
}

char *pluralto(struct sasplr *plr,struct sasplr *other)
{
    if (isdead(other)) {
        return(spr2("disembodied souls"));
    }
    if (isunseen(plr,other)) {
        return(spr2("unseen forces"));
    }
    if (isnpc(other)) {
        return(plainname(othnpc->type->plural));
    }
    return(nameto(plr,other));
}

char *anameto(struct sasplr *plr,struct sasplr *other)
{
    if (hasname(plr,other)) {
        return(nameto(plr,other));
    }
    return(article(nameto(plr,other)));
}

char *thenameto(struct sasplr *plr,struct sasplr *other)
{
    if (hasname(plr,other)) {
        return(nameto(plr,other));
    }
    return(spr2("the %s",nameto(plr,other)));
}

int hasname(struct sasplr *plr,struct sasplr *other)
{
    if (isunseen(plr,other)) {
        return(0);
    }
    if (isnpc(other) && !(othnpc->type->flags&NTF_NAMED)) {
        return(0);
    }
    return(1);
}

char *article(char *s)
{
    switch (tolower(*s)) {
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
        return(spr2("an %s",s));
    default:
        return(spr2("a %s",s));
    }
}

int agegroup(struct sasplr *plr)
{
    if (plr->age<250000L) {
        return(0);
    }
    if (plr->age<500000L) {
        return(1);
    }
    if (plr->age<750000L) {
        return(2);
    }
    if (plr->age<1000000L) {
        return(3);
    }
    return(4);
}

int outdoors(struct sasplr *plr)
{
    return(opensky(plr->x,plr->y,plr->z));
}

int opensky(int x,int y,int z)
{
    int n;

    n=maphdr->levels-1-maphdr->below;
    while (z<n && !geticon(0,x,y,z+1)) {
        z++;
    }
    if (z==n) {
        return(1);
    }
    return(0);
}

int turnto(struct sasplr *plr,int dir)
{
    int n;

    n=plr->facing;
    switch (dir) {
    case DIR_NORTH:
    case DIR_SOUTH:
    case DIR_EAST:
    case DIR_WEST:
        n=dir;
        break;
    case DIR_NORTHEAST:
        switch (n) {
        case DIR_SOUTH:
            n=DIR_EAST;
            break;
        case DIR_WEST:
            n=DIR_NORTH;
            break;
        }
        break;
    case DIR_NORTHWEST:
        switch (n) {
        case DIR_SOUTH:
            n=DIR_WEST;
            break;
        case DIR_EAST:
            n=DIR_NORTH;
            break;
        }
        break;
    case DIR_SOUTHEAST:
        switch (n) {
        case DIR_NORTH:
            n=DIR_EAST;
            break;
        case DIR_WEST:
            n=DIR_SOUTH;
            break;
        }
        break;
    case DIR_SOUTHWEST:
        switch (n) {
        case DIR_NORTH:
            n=DIR_WEST;
            break;
        case DIR_EAST:
            n=DIR_SOUTH;
            break;
        }
        break;
    }
    return(n);
}

int whichway(struct sasplr *plr,int x,int y)
{
    int dx;
    int dy;

    dx=abs(plr->x-x);
    dy=abs(plr->y-y);
    if (plr->x==x) {
        if (plr->y==y) {
            return(0);
        }
        if (plr->y<y) {
            return(DIR_NORTH);
        }
        return(DIR_SOUTH);
    }
    if (plr->y==y) {
        if (plr->x<x) {
            return(DIR_EAST);
        }
        return(DIR_WEST);
    }
    if (plr->x<x) {
        if (plr->y<y) {
            if (mostlyy(dx,dy)) {
                return(DIR_NORTH);
            }
            if (mostlyx(dx,dy)) {
                return(DIR_EAST);
            }
            return(DIR_NORTHEAST);
        }
        if (mostlyy(dx,dy)) {
            return(DIR_SOUTH);
        }
        if (mostlyx(dx,dy)) {
            return(DIR_EAST);
        }
        return(DIR_SOUTHEAST);
    }
    if (plr->y<y) {
        if (mostlyy(dx,dy)) {
            return(DIR_NORTH);
        }
        if (mostlyx(dx,dy)) {
            return(DIR_WEST);
        }
        return(DIR_NORTHWEST);
    }
    if (mostlyy(dx,dy)) {
        return(DIR_SOUTH);
    }
    if (mostlyx(dx,dy)) {
        return(DIR_WEST);
    }
    return(DIR_SOUTHWEST);
}

int mostlyy(int dx,int dy)
{
    if (dx<dy && dy/dx>3) {
        return(1);
    }
    return(0);
}

int mostlyx(int dx,int dy)
{
    if (dy<dx && dx/dy>3) {
        return(1);
    }
    return(0);
}

int leaveopen(int x,int y,int z,int icon)
{
    int i;

    for (i=0;i<NDOORS;i++) {
        if (opendoors[i].icon<=0 || opendoors[i].x!=x || opendoors[i].y!=y ||
                opendoors[i].z!=z) {
            continue;
        }
        return(0);
    }
    for (i=0;i<NDOORS;i++) {
        if (opendoors[i].icon==0) {
            opendoors[i].icon=icon;
            opendoors[i].x=x;
            opendoors[i].y=y;
            opendoors[i].z=z;
            opendoors[i].rounds=30;
            return(1);
        }
    }
    return(0);
}

void closedoors(void)
{
    int icon;
    int i;
    struct opendoor *door;

    for (i=0;i<NDOORS;i++) {
        door=opendoors+i;
        if (door->icon<=0 || --door->rounds>0) {
            continue;
        }
        icon=closedicon(door->icon);
        door->icon=0;
        if (icon<=0) {
            continue;
        }
        if ((icon!=ICO_SECRETDOOR && playernear(door->x,door->y,door->z)) ||
                !isclear(door->x,door->y,door->z)) {
            continue;
        }
        puticon(door->x,door->y,door->z,icon);
    }
}

int isclear(int x,int y,int z)
{
    if (occupied(x,y,z) || firsttreasure(x,y,z,0)>=0) {
        return(0);
    }
    return(1);
}

int firsttreasure(int x,int y,int z,int wild)
{
    int n;
    int i;
    struct treasure *trs;

    if ((n=treasureplace(x,y,z))<ntreasure) {
        i=n;
        trs=treasures+i;
        while (trs->x==x && trs->y==y && trs->z==z) {
            if (wild!=0 || !(trs->item.flags&ITF_WILD)) {
                return(n);
            }
            if (++i>=ntreasure) {
                break;
            }
            trs++;
        }
    }
    return(-1);
}

int occupied(int x,int y,int z)
{
    int n;

    n=nnpcs;
    n=-n;
    while (nplayers>n) {
        pointother(whois(n));
        if (isat(othplr,x,y,z)) {
            return(1);
        }
        n++;
    }
    return(0);
}

int playernear(int x,int y,int z)
{
    int n;

    for (n=0;nplayers>n;n++) {
        pointother(whois(n));
        if (othplr->z!=z || distance(othplr->x,othplr->y,x,y)>4) {
            continue;
        }
        return(1);
    }
    return(0);
}

int playersees(int x,int y,int z)
{
    int n;

    n=0;
    while (nplayers>n) {
        pointother(whois(n));
        if (cansquare(othplr,x,y,z,othplr->plane)) {
            return(1);
        }
        n++;
    }
    return(0);
}

int canclimbup(int x,int y,int z)
{
    if (iswater(x,y,z)) {
        if (!isunderwater(x,y,z)) {
            return(0);
        }
    } else if (!isupstairs(geticon(0,x,y,z))) {
        return(0);
    }
    return(1);
}

int canclimbdown(int x,int y,int z)
{
    if (isbottom(x,y,z)) {
        return(0);
    }
    if (!isdownstairs(geticon(0,x,y,z))) {
        return(0);
    }
    return(1);
}

int isupstairs(int icon)
{
    switch (icon) {
    case ICO_STAIRSUP:
        return(1);
    default:
        return(0);
    }
}

int isdownstairs(int icon)
{
    switch (icon) {
    case ICO_STAIRSDN:
        return(1);
    default:
        return(0);
    }
}

int isdoor(int icon)
{
    if (closedicon(icon) || openicon(icon)) {
        return(1);
    }
    return(0);
}

int closedicon(int icon)
{
    switch (icon) {
    case ICO_OPENDOOR1:
        return(ICO_SHUTDOOR1);
    case ICO_OPENDOOR2:
        return(ICO_SHUTDOOR2);
    case ICO_OPENDOOR3:
        return(ICO_SHUTDOOR3);
    case ICO_OPENDOOR4:
        return(ICO_SHUTDOOR4);
    case ICO_OPENDOOR5:
        return(ICO_SHUTDOOR5);
    case ICO_OPENDOOR6:
        return(ICO_SHUTDOOR6);
    case ICO_SECRETOPEN:
        return(ICO_SECRETDOOR);
    default:
        return(0);
    }
}

int openicon(int icon)
{
    switch (icon) {
    case ICO_SHUTDOOR1:
        return(ICO_OPENDOOR1);
    case ICO_SHUTDOOR2:
        return(ICO_OPENDOOR2);
    case ICO_SHUTDOOR3:
        return(ICO_OPENDOOR3);
    case ICO_SHUTDOOR4:
        return(ICO_OPENDOOR4);
    case ICO_SHUTDOOR5:
        return(ICO_OPENDOOR5);
    case ICO_SHUTDOOR6:
        return(ICO_OPENDOOR6);
    default:
        return(0);
    }
}

int findcounter(struct sasplr *plr,int *x,int *y)
{
    if (findicon(plr,ICO_COUNTER1,x,y) || findicon(plr,ICO_COUNTER2,x,y)) {
        return(1);
    }
    return(0);
}

int findaltar(struct sasplr *plr,int *x,int *y)
{
    if (findicon(plr,ICO_ALTAR1,x,y) || findicon(plr,ICO_ALTAR2,x,y)) {
        return(1);
    }
    return(0);
}

int findicon(struct sasplr *plr,int icon,int *x,int *y)
{
    int i;

    i=1;
    while (i<=4) {
        *x=plr->x+dirx[i];
        *y=plr->y+diry[i];
        if (geticon(0,*x,*y,plr->z)==icon) {
            return(1);
        }
        i++;
    }
    return(0);
}

int isice(int x,int y,int z)
{
    if (geticon(0,x,y,z) && cellflags&CEL_ICE) {
        return(1);
    }
    return(0);
}

int iswater(int x,int y,int z)
{
    if (geticon(0,x,y,z) && cellflags&CEL_WATER) {
        return(1);
    }
    return(0);
}

int isunderwater(int x,int y,int z)
{
    if (iswater(x,y,z) && !issurface(x,y,z)) {
        return(1);
    }
    return(0);
}

int issurface(int x,int y,int z)
{
    if (iswater(x,y,z) && !geticon(0,x,y,z+1)) {
        return(1);
    }
    return(0);
}

int isbottom(int x,int y,int z)
{
    if (iswater(x,y,z) && !iswater(x,y,z-1)) {
        return(1);
    }
    return(0);
}

int isopen(struct sasitem *item)
{
    if (item->flags&ITF_VESSEL && item->flags&ITF_OPEN) {
        return(1);
    }
    return(0);
}

int contents(struct sasitem *item)
{
    return(items[item->inside].flags&ITF_LIQUID ? item->inside : 0);
}

int spill(struct sasitem *item)
{
    if (isopen(item) && contents(item)) {
        item->inside=0;
        return(1);
    }
    return(0);
}

char *numword(int n)
{
    char *buf=spaces(81);

    if (n>999) {
        strcpy(buf,hundreds(n/1000));
        strcat(buf," thousand");
        if ((n%=1000)>0) {
            strcat(buf,", ");
        }
    }
    strcat(buf,hundreds(n));
    return(buf);
}

char *digitnames[10] = {
  "zero",
  "one",
  "two",
  "three",
  "four",
  "five",
  "six",
  "seven",
  "eight",
  "nine"
};
char *teennames[10] = {
  "ten",
  "eleven",
  "twelve",
  "thirteen",
  "fourteen",
  "fifteen",
  "sixteen",
  "seventeen",
  "eighteen",
  "nineteen"
};
char *tennames[8] = {
  "twenty",
  "thirty",
  "fourty",
  "fifty",
  "sixty",
  "seventy",
  "eighty",
  "ninety"
};
int newx = 0;
int newy = 0;
int newz = 0;
int firststep[11] = {0,1,2,3,4,1,1,2,2,9,10};
int nextstep[11] = {0,0,0,0,0,3,4,3,4};
int titlelvl[12] = {1,2,3,5,10,25,50,100,250,500,750,999};
long xpvalue = 0;
int xpbase[20] = {5,10,20,35,60,90,150,225,375,600,900,1000,1300,1500,1800,2100,2400,3000,4000,
  5000};
int xpperhp[20] = {1,2,3,4,5,6,7,8,10,12,14,15,16,17,18,20,22,25,30,35};
int xpgood[20] = {2,4,8,15,25,40,75,125,175,300,450,575,700,800,950,1100,1250,1550,2100,2600};
int xpgreat[20] = {25,35,45,55,65,75,125,175,275,400,600,725,850,1025,1200,1400,1600,2000,2500,
  3000};

char *hundreds(int n)
{
    char *buf;

    buf=spaces(40);
    if (n>99) {
        strcat(buf,digitnames[n/100]);
        strcat(buf," hundred");
        if ((n%=100)!=0) {
            strcat(buf," and");
        }
    }
    if (n>9) {
        if (n<20) {
            strcat(buf,teennames[n%10]);
            n=0;
        } else {
            strcat(buf,tennames[n/10-2]);
        }
        if ((n%=10)!=0) {
            strcat(buf,"-");
        }
    }
    if (n>0) {
        strcat(buf,digitnames[n]);
    }
    return(buf);
}

char *howmany(int n)
{
    switch (n) {
    case 2:
        return("a couple of");
    case 3:
        return("several");
    default:
        return("many");
    }
}

int standson(struct sasplr *plr)
{
    return(geticon(1,plr->x,plr->y,plr->z));
}

int viewcol(struct sasplr *plr,int x)
{
    return(x-plr->x+5);
}

int viewrow(struct sasplr *plr,int y)
{
    return(y-plr->y+5);
}

int isat(struct sasplr *plr,int x,int y,int z)
{
    if (plr->x==x && plr->y==y && plr->z==z) {
        return(1);
    }
    return(0);
}

int together(struct sasplr *plr,struct sasplr *other)
{
    return(isat(plr,other->x,other->y,other->z));
}

int onmap(int x,int y,int z)
{
    if (x<1 || maphdr->width<x || y<1 || maphdr->height<y || 0-maphdr->below>z ||
            maphdr->levels-maphdr->below<=z) {
        return(0);
    }
    return(1);
}

int canstep(int dir,int x,int y,int z,int doors)
{
    int j;
    int i;

    if (dir>=1 && dir<=10) {
        j=firststep[dir];
        i=nextstep[dir];
        if ((j!=9 || canclimbup(x,y,z)) && (j!=10 || canclimbdown(x,y,z))) {
            newx=x+dirx[j];
            newy=y+diry[j];
            newz=z+dirz[j];
            if (passable(newx,newy,newz,doors)) {
                if (i>0) {
                    newx+=dirx[i];
                    newy+=diry[i];
                    newz+=dirz[i];
                    if (!passable(newx,newy,newz,doors)) {
                        return(0);
                    }
                }
                return(1);
            }
            if (i>0) {
                newx=x+dirx[i];
                newy=y+diry[i];
                newz=z+dirz[i];
                if (passable(newx,newy,newz,doors)) {
                    newx+=dirx[j];
                    newy+=diry[j];
                    newz+=dirz[j];
                    if (passable(newx,newy,newz,doors)) {
                        return(1);
                    }
                }
            }
        }
    }
    return(0);
}

int passable(int x,int y,int z,int doors)
{
    int icon;

    if (!onmap(x,y,z) || atedge(x,y)) {
        return(0);
    }
    if ((icon=geticon(0,x,y,z))>0 && cellflags&CEL_WALL) {
        if (openicon(icon) && doors!=0) {
            return(1);
        }
        return(0);
    } else {
        return(1);
    }
    return(0);
}

int atedge(int x,int y)
{
    if (x<5 || maphdr->width-4<x) {
        return(1);
    }
    if (y<5) {
        return(1);
    }
    if (maphdr->height-4<y) {
        return(1);
    }
    return(0);
}

int routeblocked(int x,int y,int z,int steps,int flags)
{
    int i;

    walkx=x;
    walky=y;
    for (i=0;i<steps;i++) {
        walkx+=dirx[route[i]];
        walky+=diry[route[i]];
        if (stopssight(walkx,walky,z,flags)) {
            return(0);
        }
    }
    return(1);
}

int clearline(int x1,int y1,int x2,int y2,int z,int flags)
{
    int dx;
    int sum;
    int dy;
    int xstep;
    int ystep;

    walkx=x1;
    walky=y1;
    if (walkx==x2 && walky==y2) {
        return(1);
    }
    xstep=1;
    if ((dx=x2-x1)<0) {
        dx=-dx;
        xstep=-xstep;
    }
    dx++;
    ystep=1;
    if ((dy=y2-y1)<0) {
        dy=-dy;
        ystep=-ystep;
    }
    dy++;
    sum=0;
    if (dx>dy) {
        while (walkx!=x2) {
            walkx+=xstep;
            sum+=dy;
            if (sum>=dx) {
                walky+=ystep;
                sum-=dx;
            }
            if (stopssight(walkx,walky,z,flags)) {
                return(0);
            }
        }
    } else {
        while (walky!=y2) {
            walky+=ystep;
            sum+=dx;
            if (sum>=dy) {
                walkx+=xstep;
                sum-=dy;
            }
            if (stopssight(walkx,walky,z,flags)) {
                return(0);
            }
        }
    }
    return(1);
}

int stopssight(int x,int y,int z,int flags)
{
    if (!geticon(0,x,y,z) || cellflags&flags) {
        return(1);
    }
    return(0);
}

int hasflag(int x,int y,int z,int flags)
{
    if (geticon(0,x,y,z)>0 && cellflags&flags) {
        return(1);
    }
    return(0);
}

int seticonflags(int icon,int x,int y,int z)
{
    int i;
    struct mapfx *fx;

    cellflags=0;
    if (icon>0) {
        cellflags=icons[icon-1].flags;
        for (i=0,fx=mapfxs;i<NMAPFX;i++,fx++) {
            if (fx->rounds>0 && fx->z==z && fx->x-3<=x && fx->x+3>=x && fx->y-3<=y &&
                    fx->y+3>=y && fx->rows[fx->y+3-y]&(1<<(fx->x+3-x+1))) {
                if (fx->flags&CEL_FIRE) {
                    cellflags|=CEL_FIRE;
                } else if (fx->flags&CEL_ICE) {
                    cellflags|=CEL_ICE;
                } else if (fx->flags&CEL_DARK) {
                    cellflags|=CEL_DARK;
                }
                break;
            }
        }
    }
    return(icon);
}

void puticon(int x,int y,int z,int icon)
{
    int i;

    if (onmap(x,y,z)) {
        if ((i=findmapbuf(1,x,y,z))>=0) {
            mapbufs[i]->cells[y-((mapbufs[i]->row-1)*32+1)][x-((mapbufs[i]->col-1)*32+1)]=icon;
            mapbufs[i]->changed=1;
        } else if (!fseek(mapfp,celloffset(x,y,z),0)) {
            fwrite((char *)&icon,1,1,mapfp);
        }
    }
}

int readlegend(int icon)
{
    long n;

    if (icon>0) {
        n=((icon-1L)<<10)+256L;
        if (!fseek(mapfp,n,0) && fread((char *)legend,sizeof(struct legend),1,mapfp)==1) {
            return(1);
        }
    }
    return(0);
}

int geticon(int load,int x,int y,int z)
{
    int i;
    char c;

    if (onmap(x,y,z)) {
        if ((i=findmapbuf(load,x,y,z))>=0) {
            c=mapbufs[i]->cells[y-((mapbufs[i]->row-1)*32+1)][x-((mapbufs[i]->col-1)*32+1)];
            return(seticonflags(c,x,y,z));
        }
        if (!fseek(mapfp,celloffset(x,y,z),0) && fread(&c,1,1,mapfp)==1) {
            return(seticonflags(c,x,y,z));
        }
    }
    return(0);
}

int findmapbuf(int load,int x,int y,int z)
{
    int n;
    int i;
    int row;
    int width;
    struct mapbuf *buf;

    if (nbufrs>0) {
        n=(x-1)/32+1;
        row=(y-1)/32+1;
        for (i=0;nbufrs>i;i++) {
            buf=mapbufs[i];
            if (buf->z!=z || buf->col!=n || buf->row!=row) {
                continue;
            }
            return(i);
        }
        if (load!=0) {
            nextmapbuf();
            buf=mapbufs[curbuf];
            buf->col=n;
            buf->row=row;
            buf->z=z;
            width=n=32;
            if (((mapbufs[curbuf]->col-1)<<5)+width>maphdr->width) {
                width=((mapbufs[curbuf]->col-1)<<5)+width-maphdr->width;
            }
            if (((mapbufs[curbuf]->row-1)<<5)+n>maphdr->height) {
                n=((mapbufs[curbuf]->row-1)<<5)+n-maphdr->height;
            }
            buf->width=width;
            buf->height=n;
            for (i=0;i<n;i++) {
                if (fseek(mapfp,
                        celloffset(((mapbufs[curbuf]->col-1)<<5)+1,
                                ((mapbufs[curbuf]->row-1)<<5)+i+1,z),0)) {
                    continue;
                }
                fread(buf->cells[i],width,1,mapfp);
            }
            return(curbuf);
        }
    }
    return(-1);
}

void nextmapbuf(void)
{
    int i;
    struct mapbuf *buf;

    if (++curbuf>nbufrs-1) {
        curbuf=0;
    }
    buf=mapbufs[curbuf];
    if (buf->changed) {
        buf->changed=0;
        for (i=0;i<buf->height;i++) {
            if (!fseek(mapfp,
                    celloffset(((mapbufs[curbuf]->col-1)<<5)+1,
                            ((mapbufs[curbuf]->row-1)<<5)+i+1,buf->z),0)) {
                fwrite(buf->cells[i],buf->width,1,mapfp);
            }
        }
    }
    setmem(buf,sizeof(struct mapbuf),0);
}

long celloffset(int x,int y,int z)
{
    long offset;

    offset=cellbase+(long)maphdr->width*maphdr->height*(z+maphdr->below);
    offset+=x+(y-1L)*maphdr->width-1L;
    return(offset);
}

void savemap(void)
{
    int n;

    n=0;
    while (nbufrs>n) {
        nextmapbuf();
        n++;
    }
}

char *racename(struct sasplr *plr,int adj,int upper)
{
    char *s;

    if (adj!=0) {
        s=spr2(races[plr->race-1].adj);
    } else {
        s=spr2(races[plr->race-1].name);
    }
    if (upper==0) {
        return(s);
    }
    *s=toupper(*s);
    return(s);
}

char *classname(struct sasplr *plr,int upper)
{
    char *s;

    s=spr2(classes[plr->class-1].name);
    if (upper!=0) {
        *s=toupper(*s);
    }
    return(s);
}

char *title(struct sasplr *plr)
{
    int i;
    int j;

    i=0;
    for (j=0;j<NTITLES;j++) {
        if (plr->level<titlelvl[j]) {
            continue;
        }
        i++;
    }
    return(classes[plr->class-1].titles[i-1]);
}

long expvalue(struct sasplr *plr,struct sasplr *victim)
{
    int level;
    int n;
    int i;
    struct npctype *type;
    struct attack *atk;

    if (isplayer(victim)) {
        return(0L);
    }
    if (plr!=NULL && plr->align==ALN_GOOD && victim->align==ALN_GOOD) {
        return(0L);
    }
    type=npcof(victim)->type;
    if ((level=victim->level)>19) {
        level=19;
    }
    xpvalue=xpbase[level];
    xpvalue+=getpts(victim,PTS_HIT,1)*(long)xpperhp[level];
    if (type->nattack>3) {
        xpvalue+=xpgood[level];
    }
    if (type->prot>60) {
        xpvalue+=xpgood[level];
    }
    atk=&attacks[type->attack];
    for (i=0;i<NATTACKS;i++) {
        if (hasattack(victim,i)) {
            xpvalue+=xpgood[level];
            break;
        }
        if (atk->flags[i]>0L) {
            xpvalue+=xpgreat[level];
        }
    }
    if (type->nattack>1) {
        n=0;
        for (i=0;i<type->nattack;i++) {
            n+=atk->high[i];
        }
        switch (type->nattack) {
        case 2:
            if (n>30) {
                xpvalue+=xpgreat[level];
            }
            break;
        case 3:
            if (n>36) {
                xpvalue+=xpgreat[level];
            }
            break;
        default:
            if (n>42) {
                xpvalue+=xpgreat[level];
            }
            break;
        }
    } else {
        for (i=0;i<NATTACKS;i++) {
            if (atk->high[i]>24) {
                xpvalue+=xpgreat[level];
                break;
            }
        }
    }
    return(xpvalue);
}

long totalexp(struct sasplr *plr)
{
    long n;

    n=0L;
    if (plr->race>=1) {
        n=expneeded(plr->level,classes[plr->class-1].expbase);
        n+=plr->exp;
    }
    return(n);
}

int levelfor(struct sasplr *plr)
{
    int level;
    long exp;
    long base;

    level=1;
    base=classes[plr->class-1].expbase;
    exp=totalexp(plr);
    while (expneeded(level+1,base)<=exp) {
        level++;
    }
    if (level>999) {
        return(999);
    }
    return(level);
}

long expneeded(int level,long base)
{
    int n=1;
    long step;
    long total;

    step=base;
    total=0L;
    while (n<level) {
        total+=step;
        switch (++n) {
        case 10:
        case 25:
        case 50:
        case 100:
        case 250:
        case 500:
            step*=2;
            break;
        }
    }
    return(total);
}

int iscorpse(int type)
{
    if (items[type].kind==ITK_CORPSE) {
        return(1);
    }
    return(0);
}

int isbow(int type)
{
    if (items[type].kind==ITK_BOW) {
        return(1);
    }
    return(0);
}

int isranged(int type)
{
    if (isweapon(type)) {
        if (weapons[items[type].sub].flags&WPF_THROW || isbow(type)) {
            return(1);
        }
    }
    return(0);
}

int isweapon(int type)
{
    if (type>0) {
        switch (items[type].kind) {
        case ITK_WEAPON:
        case ITK_BOW:
            return(1);
        }
    }
    return(0);
}

int isarmor(int type)
{
    if (items[type].kind==ITK_ARMOR) {
        return(1);
    }
    return(0);
}

int isshield(int type)
{
    if (items[type].kind==ITK_SHIELD) {
        return(1);
    }
    return(0);
}

int isbook(int type)
{
    if (items[type].kind==ITK_BOOK) {
        return(1);
    }
    return(0);
}

int shieldof(struct sasplr *plr,int *hand)
{
    int n;
    int type;

    if ((type=plr->hands[0].type)>0 && isshield(type)) {
        n=0;
    } else if ((type=plr->hands[1].type)>0 && isshield(type)) {
        n=1;
    } else {
        type=0;
        n=-1;
    }
    if (hand!=NULL) {
        *hand=n;
    }
    return(type);
}

int armorof(struct sasplr *plr)
{
    int type;

    if ((type=plr->armor.type)>0 && isarmor(type)) {
        return(type);
    }
    if ((type=plr->robe.type)>0 && isarmor(type)) {
        return(type);
    }
    return(0);
}

int bowof(struct sasplr *plr,int *hand)
{
    int n;
    int type;

    if ((type=plr->hands[0].type)>0 && isbow(type)) {
        n=0;
    } else if ((type=plr->hands[1].type)>0 && isbow(type)) {
        n=1;
    } else {
        type=0;
        n=-1;
    }
    if (hand!=NULL) {
        *hand=n;
    }
    return(type);
}

int rangedof(struct sasplr *plr,int *hand)
{
    int type;
    int n;

    if ((type=weaponof(plr,&n))>0 && isranged(type)) {
        if (hand!=NULL) {
            *hand=n;
        }
        return(type);
    }
    return(0);
}

int weaponof(struct sasplr *plr,int *hand)
{
    int type;
    int n;
    int other;
    int which;

    n=0;
    if ((type=weaponin(plr,0))>0) {
        n=type;
        which=0;
    }
    if ((other=weaponin(plr,1))>0) {
        if (type==0 || (isranged(type) && !isranged(other))) {
            n=other;
            which=1;
        }
    }
    if (hand!=NULL) {
        *hand=which;
    }
    return(n);
}

int weaponin(struct sasplr *plr,int hand)
{
    int type;

    if ((type=plr->hands[hand].type)>0 && isweapon(type)) {
        return(type);
    }
    return(0);
}

void tellbeside(struct sasplr *plr)
{
    int n;
    int who;

    for (n=0;nplayers>n;n++) {
        if ((who=whois(n))==plr->chan) {
            continue;
        }
        pointother(who);
        if (!together(plr,othplr)) {
            continue;
        }
        sendto(othplr);
    }
    clrprf();
}

void tellbeside2(struct sasplr *plr,struct sasplr *other)
{
    int who;
    int n;

    for (n=0;nplayers>n;n++) {
        if ((who=whois(n))==plr->chan || other->chan==who) {
            continue;
        }
        pointother(who);
        if (!together(plr,othplr)) {
            continue;
        }
        sendto(othplr);
    }
    clrprf();
}

void tellroom(struct sasplr *plr)
{
    int n;
    int who;

    for (n=0;nplayers>n;n++) {
        if ((who=whois(n))==plr->chan) {
            continue;
        }
        pointother(who);
        if (!cansquare(othplr,plr->x,plr->y,plr->z,plr->plane)) {
            continue;
        }
        sendto(othplr);
    }
    clrprf();
}

void tellroom2(struct sasplr *plr,struct sasplr *other)
{
    int who;
    int n;

    for (n=0;nplayers>n;n++) {
        if ((who=whois(n))==plr->chan || other->chan==who) {
            continue;
        }
        pointother(who);
        if (!cansquare(othplr,plr->x,plr->y,plr->z,plr->plane)) {
            continue;
        }
        sendto(othplr);
    }
    clrprf();
}

void tellall(struct sasplr *plr)
{
    int who;
    int n;

    for (n=0;nplayers>n;n++) {
        who=whois(n);
        if (plr!=NULL && plr->chan==who) {
            continue;
        }
        sendto(plrof(who));
    }
    clrprf();
}

void notice(int msg,...)
{
    char *ap;

    va_start(ap,msg);
    vprfmsg(msg,ap);
    sendto(sasplr);
    resetcolor(usrnum);
    setcolor(usrnum,gtxcol);
}

void tellmsg(int msg,...)
{
    char *ap;

    va_start(ap,msg);
    vprfmsg(msg,ap);
    sendto(sasplr);
}

void tellf(char *fmt,...)
{
    char *ap;

    va_start(ap,fmt);
    vprf(fmt,ap);
    sendto(sasplr);
}

void eraselines(struct sasplr *plr,int from,int to)
{
    if (to>=from) {
        outstr(plr->chan,spr("\x1b[%d;%dH",from+1,31));
        outstr(plr->chan,"\x1b[K");
        while (++from<=to) {
            outstr(plr->chan,spr("\x1b[%dB",1));
            outstr(plr->chan,"\x1b[K");
        }
    }
}

void resetlines(struct sasplr *plr)
{
    usrof(plr->chan)->msgtime=0;
    usrof(plr->chan)->msgrow=0;
    usrof(plr->chan)->flags&=~USF_NEWMSG;
}

void sendto(struct sasplr *plr)
{
    char last;
    int space;
    int i;
    int eol;
    int joining;
    int erase;
    int to;
    char c;
    char *s;
    char *end;
    struct sasusr *usr;

    if (plr!=NULL && (usr=usrof(plr->chan))!=NULL) {
        joining=erase=0;
        to=usr->msgrow-1;
        if (!(usr->flags&USF_MSG) && usr->flags&USF_NEWMSG) {
            erase=1;
            resetlines(plr);
        } else if (usr->flags&USF_PAGED && *prfbuf!=0) {
            erase=1;
        }
        usr->flags&=~USF_NEWMSG;
        if (*(s=prfbuf)!=0) {
            setcolor(plr->chan,gtxcol);
            *s=toupper(*s);
            while (*s!=0) {
                if (joining) {
                    while (*s==' ') {
                        s++;
                    }
                    if (*s==0) {
                        break;
                    }
                }
                end=s;
                last=0;
                space=eol=i=0;
                while (i<50) {
                    if (*end=='\x1b') {
                        while (!isalpha(*end) && *end!=0) {
                            end++;
                        }
                    }
                    if (*end==0 || *end=='\r') {
                        space=0;
                        eol=1;
                        break;
                    }
                    if (*end=='\n') {
                        if (joining) {
                            joining=0;
                            *end=' ';
                            switch (last) {
                            case '!':
                            case '.':
                            case '?':
                                if (strlen(prfbuf)<outbsz-1) {
                                    movmem(end,end+1,strlen(end)+1);
                                    *end=' ';
                                    i++;
                                }
                                break;
                            }
                        } else {
                            space=0;
                            eol=1;
                            break;
                        }
                    }
                    i++;
                    if ((last=*end)==' ') {
                        space=1;
                    }
                    end++;
                }
                joining=!eol;
                if (*end!=0 && space) {
                    do {
                        end--;
                    } while (*end!=' ');
                }
                c=*end;
                *end=0;
                outstr(plr->chan,spr("\x1b[%d;%dH",usr->msgrow+1,31));
                outstr(plr->chan,"\x1b[K");
                outstr(plr->chan,s);
                *end=c;
                if (++usr->msgrow==19) {
                    usr->msgrow=0;
                    usr->flags|=USF_PAGED;
                    erase=0;
                }
                if (*end==0) {
                    break;
                }
                s=end+1;
            }
            usr->msgtime=msgtim;
            usr->flags|=USF_MSG;
        }
        if (erase) {
            if (usr->flags&USF_PAGED) {
                usr->flags&=~USF_PAGED;
                to=18;
            }
            if (usr->msgrow<=to) {
                eraselines(plr,usr->msgrow,to);
            }
        }
    }
    prfptr=prfbuf;
}

void resetcolor(int chan)
{
    struct sasusr *usr;

    if ((usr=usrof(chan))!=NULL) {
        outstr(chan,"\x1b[0m");
        usr->color=-1;
    }
}

void setcolor(int chan,int color)
{
    int low;
    int high;
    struct sasusr *usr;
    int blink;

    if ((usr=usrof(chan))!=NULL && usr->opts&OPT_COLOR && usr->color!=color) {
        low=color&0xf;
        high=(color>>4)&7;
        blink=color&0x80;
        outstr(chan,"\x1b[0");
        if (low>7) {
            outstr(chan,";1");
        }
        if (blink) {
            outstr(chan,";5");
        }
        outstr(chan,spr2(";%d;%dm",high+40,low%8+30));
        usr->color=(high<<4)+low+blink;
    }
}

void printat(int x,int y,char *fmt,...)
{
    char *ap;

    va_start(ap,fmt);
    vprintat(usrnum,x,y,fmt,ap);
}

void printon(int chan,int x,int y,char *fmt,...)
{
    char *ap;

    va_start(ap,fmt);
    vprintat(chan,x,y,fmt,ap);
}

void vprintat(int chan,int x,int y,char *fmt,char *ap)
{
    outstr(chan,spr("\x1b[%d;%dH",y,x));
    vprf(fmt,ap);
    outprfbuf(chan);
}

void outprfbuf(int chan)
{
    outstr(chan,prfbuf);
    prfptr=prfbuf;
}

void outstr(int chan,char *s)
{
    outchars(chan,strlen(s),s);
}

void outchars(int chan,int n,char *s)
{
    int len;
    struct sasusr *usr;

    if ((usr=usrof(chan))!=NULL) {
        if ((len=strlen(usr->out)+n)>2047) {
            n-=len-2047;
        }
        if (n>0) {
            strncat(usr->out,s,n);
        }
    }
}

int isplayer(struct sasplr *plr)
{
    return(!isnpc(plr));
}

int isnpc(struct sasplr *plr)
{
    if (plr->chan<0) {
        othnpc=npcof(plr);
        return(1);
    }
    return(0);
}

int chance(int pct)
{
    int hi;

    switch (dice(2,6)) {
    case 2:
        return(0);
    case 12:
        return(1);
    default:
        pct=max(0,pct);
        hi=pct+100;
        return(rndint(1,hi)<=pct);
    }
}

int dice(int n,int sides)
{
    int total;

    total=0;
    while (n-->0) {
        total+=rndint(1,sides);
    }
    return(total);
}

int distto(struct sasplr *plr)
{
    return(distance(sasplr->x,sasplr->y,plr->x,plr->y));
}

int distance(int x1,int y1,int x2,int y2)
{
    int n;

    return(abs(n=x2-x1)>abs(y2-y1) ? abs(n) : abs(y2-y1));
}
