/***************************************************************************
 *                                                                         *
 *   SASNPCH.C                                                             *
 *                                                                         *
 *   The characters the game itself plays: what they decide, how they      *
 *   walk, talk, trade and fight, and the shops.                           *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

int hostility[4][4] = {
  {0,100,100,100},
  {50,0,50,50},
  {95,75,50,95},
  {100,100,100,25}
};
int hellomsgs[1][3] = {
  {HLORSP01,HLORSP02,HLORSP03}
};
int buymsgs[1][3] = {
  {BUYRSP01,BUYRSP02,BUYRSP03}
};
int sellmsgs[1][3] = {
  {SELRSP01,SELRSP02,SELRSP03}
};
int nodealmsgs[1][3] = {
  {NODRSP01,NODRSP02,NODRSP03}
};
int unknownmsgs[1][3] = {
  {UNKRSP01,UNKRSP02,UNKRSP03}
};
int shopstock[NSHOPS][NSTOCK] = {
  {58,59,60,56},
  {94,96,99,125,126,129,107,108,109,111,112,113,115,118,120,121},
  {71,72,73,74,77,79,81,80,82,83,84,85},
  {0},
  {13,7,29,23,38,3,10},
  {61,63,64,62},
  {0}
};
struct atkfx *atkfxs[16] = {
  poisonfx,
  diseasefx,
  cursefx,
  paralysisfx,
  sleepfx,
  weakfx,
  unconsciousfx,
  stunfx,
  blindfx,
  deaffx,
  drunkfx,
  deathfx,
  stonefx,
  freezefx,
  eradicatefx,
  NULL
};
struct sasitem shopitems[8][16];
int bestpath[12];
int path[12];
long npcserial;
struct atkfx *fxkind;
struct sasitem *shopitem;
struct npcgroup *npcgroup;
struct npctype *npctype;
struct sasnpc *npc;
struct sasnpc *npcs;
struct sasplr *npcplr;
int ngroups;
struct npcgroup *npcgroups;
struct sasnpc *othnpc;
int maxnpcs;
int nnpcs;

void sasnpch(void)
{
}

void stockshops(int load)
{
    int j;
    int i;
    int type;

    if (load==0 || !loadshops()) {
        clearshops();
        for (i=1;i<=NSHOPS;i++) {
            for (j=0;j<NSTOCK;j++) {
                if ((type=shopstock[i-1][j])>0) {
                    makeitem(type,1,&shopitems[i][j]);
                }
            }
        }
    }
}

void clearshops(void)
{
    setmem((char *)shopitems,sizeof(shopitems),0);
}

int loadshops(void)
{
    int ok;
    int i;
    int shop;
    int count;
    FILE *fp;

    ok=0;
    clearshops();
    if (strlen(shpfnm) && (fp=fopen(shpfnm,"rb"))!=NULL) {
        ok=1;
        while (ok==1) {
            if (fread(&shop,2,1,fp)!=1) {
                ok=0;
                break;
            }
            if (shop==0) {
                break;
            }
            if (shop<0 || shop>NSHOPS) {
                ok=0;
                break;
            }
            if (fread(&count,2,1,fp)!=1 || count>NSTOCK) {
                ok=0;
                break;
            }
            for (i=0;i<count;i++) {
                if (fread((char *)&shopitems[shop][i].type,sizeof(struct sasitem),1,fp)!=1) {
                    ok=0;
                    break;
                }
            }
        }
        fclose(fp);
    }
    return(ok);
}

void saveshops(void)
{
    int i;
    int c;
    int ch;
    FILE *fp;

    if (strlen(shpfnm) && (fp=fopen(shpfnm,"wb"))!=NULL) {
        ch=NSTOCK;
        c=1;
        while (c<=NSHOPS) {
            fwrite(&c,2,1,fp);
            fwrite(&ch,2,1,fp);
            for (i=0;i<NSTOCK;i++) {
                fwrite((char *)&shopitems[c][i].type,sizeof(struct sasitem),1,fp);
            }
            c++;
        }
        c=0;
        fwrite(&c,2,1,fp);
        fclose(fp);
    }
}

void startnpcs(void)
{
    int i;

    npcfrozen=0;
    nnpcs=0;
    npcserial=0L;
    allocnpcs();
    for (i=0;i<ngroups;i++) {
        npcgroup=npcgroups+i;
        npcgroup->count=0;
        if (npcgroup->flags&NGF_ATSTART) {
            spawngroup(npcgroup,0,0);
        }
    }
    shopitem=(struct sasitem *)alcmem(20);
}

void loadgroups(void)
{
    int value;
    int n;
    int nmore;
    int c;
    int len;
    int negative;
    int state;
    int digits;
    FILE *fp;
    char name[22];

    ngroups=numgrpt();
    if ((fp=fopen("LOGSAS.CFG","rb"))==NULL) {
        fatalmsg("Unable to read NPC configuration file");
    }
    nmore=0;
    while ((c=fgetc(fp))!=-1) {
        if (c=='[') {
            nmore++;
        }
    }
    npcgroups=(struct npcgroup *)alczer((nmore+ngroups)*sizeof(struct npcgroup));
    for (n=0;n<ngroups;n++) {
        movmem((char *)&grouptbl[n].type,(char *)(npcgroups+n),sizeof(struct npcgroup));
    }
    if (fseek(fp,0L,0)) {
        fatalmsg("Seek error reading NPC configuration file");
    }
    n=ngroups;
    state=0;
    while ((c=fgetc(fp))!=-1) {
        switch (state) {
        case 0:
            if (c=='[') {
                state++;
                setmem(name,NAMSIZ,0);
                len=0;
            }
            break;
        case 1:
            if (c==']' || len>=21) {
                if ((value=find_npc_type(name,1))>0) {
                    npcgroups[n].type=value;
                    value=0;
                    negative=0;
                    digits=0;
                    state++;
                } else {
                    state=0;
                }
            } else {
                name[len]=c;
                len++;
            }
            break;
        default:
            if (isdigit(c)) {
                digits=1;
                value=c+value*10-'0';
            } else if (digits==0 && c=='-') {
                digits=1;
                negative=1;
            } else if (digits!=0) {
                if (negative) {
                    value=-value;
                }
                switch (state) {
                case 2:
                    npcgroups[n].max=value;
                    break;
                case 3:
                    npcgroups[n].pct=value;
                    break;
                case 4:
                    npcgroups[n].bunch=value;
                    break;
                case 5:
                    npcgroups[n].count=value;
                    break;
                case 6:
                    npcgroups[n].x=value;
                    break;
                case 7:
                    npcgroups[n].y=value;
                    break;
                case 8:
                    npcgroups[n].z=value;
                    break;
                case 9:
                    npcgroups[n].xlow=value;
                    break;
                case 10:
                    npcgroups[n].xhigh=value;
                    break;
                case 11:
                    npcgroups[n].ylow=value;
                    break;
                case 12:
                    npcgroups[n].yhigh=value;
                    break;
                case 13:
                    npcgroups[n].zlow=value;
                    break;
                case 14:
                    npcgroups[n].zhigh=value;
                    break;
                case 25:
                    npcgroups[n].dead=value;
                    break;
                case 26:
                    npcgroups[n].flags=value;
                    n++;
                    state=-1;
                    break;
                default:
                    if (value<1 || value>maphdr->nicons) {
                        value=0;
                    }
                    npcgroups[n].ground[state-15]=value;
                    break;
                }
                state++;
                value=0;
                negative=0;
                digits=0;
            }
            break;
        }
    }
    ngroups=n;
    fclose(fp);
}

void allocnpcs(void)
{
    int n;
    int i;
    long room;
    long count;

    room=(farcoreleft()/1024L-rsvmem)<<10;
    count=room/1199L;
    maxnpcs=count>2520L ? 2520 : count;
    for (i=0,n=0;i<ngroups;i++) {
        n+=npcgroups[i].max;
    }
    maxnpcs=n<count ? n : count;
    npcs=(struct sasnpc *)alczer(maxnpcs*sizeof(struct sasnpc));
    for (i=0;i<maxnpcs;i++) {
        npcs[i].plr=(struct sasplr *)alczer(sizeof(struct sasplr));
    }
}

void pointnpc(struct sasplr *plr)
{
    npcplr=plr;
    npc=npcof(plr);
    npctype=npc->type;
    npcgroup=npc->group;
}

void removedead(void)
{
    int n;

    for (n=0;n<nnpcs;n++) {
        npcplr=npcs[n].plr;
        if (!isdead(npcplr) || npcplr->dead!=0) {
            continue;
        }
        removecorpse(npcplr,0);
        removenpc(n);
        break;
    }
}

void removenpc(int n)
{
    int last;
    int i;

    last=0;
    nnpcs--;
    npcs[n].group->count--;
    if (npcs[n].flags&NPF_LAST) {
        last=1;
    }
    if (n<nnpcs) {
        movmem((char *)&npcs[n+1],(char *)&npcs[n],(nnpcs-n)*sizeof(struct sasnpc));
        if (last) {
            npcs[n].flags|=NPF_LAST;
        }
    }
    setmem((char *)&npcs[nnpcs],sizeof(struct sasnpc),0);
    npcs[nnpcs].plr=npcplr;
    for (i=n;i<nnpcs;i++) {
        npcs[i].plr->chan++;
    }
    for (i=0;i<nnpcs;i++) {
        if (npcs[i].target==npcplr->chan) {
            cleartarget(npcs[i].plr);
        } else if (npcs[i].target<npcplr->chan) {
            npcs[i].target++;
        }
    }
}

int wanderdir(void)
{
    if (npcplr->facing==0) {
        if (rndint(1,100)<=max(0,npctype->walkpct)) {
            npcplr->facing=rndint(1,10);
        }
    } else if (rndint(1,100)>max(0,npctype->walkpct)) {
        npcplr->facing=0;
    }
    return(npcplr->facing);
}

int wantstosay(void)
{
    int i;
    int say;
    int noise;
    struct chatter *chat;

    chat=&chatters[npctype->chatter];
    if (cantalk(chat) && (npc->say>=0 || ++npc->say>=0) &&
            (npc->nextsay>0 || rndint(1,100)<=max(0,chat->pct))) {
        if (chat->random) {
            i=rndint(1,6)-1;
        } else {
            i=npc->nextsay;
            if (++npc->nextsay>=6) {
                npc->nextsay=0;
            }
        }
        say=chat->say[i];
        noise=chat->noise[i];
        if (say==0 && noise==0 && chat->random==0) {
            npc->nextsay=0;
        } else if (say<0 || noise<0) {
            npc->say=min(say,noise)+1;
        } else {
            npc->say=i;
            return(1);
        }
    }
    return(0);
}

int cantalk(struct chatter *chat)
{
    int i;

    for (i=0;i<NSAYINGS;i++) {
        if (chat->say[i]>0 || chat->noise[i]>0) {
            return(1);
        }
    }
    return(0);
}

int seesomebody(void)
{
    int hi;
    int who;
    int i;
    int seen[7];

    if (npc->flags&NPF_SEEN) {
        i=-nnpcs;
        hi=0;
        for (;nplayers>i && hi<NSEEN;i++) {
            if ((who=whois(i))!=npcplr->chan) {
                pointother(who);
                if (!noharm(othplr) && npcplr->class!=othplr->class &&
                        rndint(1,100)<=max(0,hostility[npcplr->align][othplr->align]) &&
                                cansee(npcplr,othplr) &&
                                        maystand(othplr->x,othplr->y,othplr->z)) {
                    seen[hi]=othplr->chan;
                    hi++;
                }
            }
        }
        if (hi>0) {
            who=seen[rndint(1,hi)-1];
            othplr=plrof(who);
            if (isnpc(othplr)) {
                npcof(othplr)->alone=0;
            }
            npc->alone=0;
            provoke(npcplr,othplr);
            npcplr->facing=dirto(npcplr,othplr);
            return(1);
        }
    }
    return(0);
}

int noharm(struct sasplr *plr)
{
    if (plr->flags&PLF_NOHARM) {
        return(1);
    }
    if (spellon(plr,SPL_BEFRIEND)) {
        return(1);
    }
    return(0);
}

void npcaction(void)
{
    struct sasplr *plr;

    if (!isdead(sasplr)) {
        pointnpc(sasplr);
        if (npc->alone>=15) {
            npc->alone=4;
            if (npc->flags&NPF_RIGHTHAND && npcplr->hands[0].type==0) {
                npcweapon(0);
            }
            if (npc->flags&NPF_LEFTHAND && npcplr->hands[1].type==0) {
                npcweapon(1);
            }
            npc->threw=0;
        }
        if (npc->spcwait>0) {
            npc->spcwait--;
        }
        if (npc->alone<5 && !ishelpless(npcplr)) {
            if (hasflag(npcplr->x,npcplr->y,npcplr->z,CEL_FIRE) &&
                    !(npctype->flags&NTF_FIREPROOF)) {
                fleefrom(npcplr->x,npcplr->y,npcplr->z);
            } else if (getthrown()) {
                npc->threw=0;
            } else if (targethere()) {
                plr=othplr;
                if (scared(plr)) {
                    fleefrom(plr->x,plr->y,plr->z);
                } else if (!npcattack(plr) && mayact(npcplr)) {
                    if (npc->flags&NPF_BUSINESS) {
                        dobusiness(plr);
                    } else {
                        idle();
                    }
                }
            } else if (mayact(npcplr)) {
                idle();
            }
        }
        npc->alone++;
        npc->flags&=~NPF_SEEN;
    }
}

void dobusiness(struct sasplr *plr)
{
    if (together(npcplr,plr)) {
        if (npc->flags&NPF_SELL) {
            makeitem(npctype->sells,1,shopitem);
            deliver(plr,npcplr->x,npcplr->y,npcplr->z);
        } else if (npc->flags&NPF_EAT) {
            eatcorpse(plr);
        } else if (npc->flags&NPF_SKIN) {
            skincorpse(plr);
        }
        cleartarget(npcplr);
        return;
    }
    follow(plr);
}

void idle(void)
{
    if (!seesomebody() && !smellcorpse() && !npcpickup()) {
        if (wanderdir()) {
            npcwalk(npcplr->facing,1);
        }
        if (wantstosay()) {
            npctalk();
        }
    }
}

void eatcorpse(struct sasplr *plr)
{
    if (isdead(plr) && findcorpse(plr)>=0) {
        trsptr->item.owner=0L;
        if (isplayer(plr)) {
            plr->flags|=PLF_DELETE;
        }
        scatter(plr);
        readlegend(geticon(0,plr->x,plr->y,plr->z));
        xprfmsg(ATECPS,thechar(npcplr),singular(trsptr->item.type),legend->ground);
        tellroom2(npcplr,plr);
        xprfmsg(ATEYOU,thechar(npcplr));
        sendto(plr);
    }
}

int smellcorpse(void)
{
    int n;

    if (npctype->flags&NTF_EATSDEAD && rndint(1,100)<=25) {
        for (n=0;nplayers>n;n++) {
            pointother(whois(n));
            if (!isdead(othplr) || findcorpse(othplr)<0 || trsptr->item.type!=ITM_CORPSE ||
                    !maystand(othplr->x,othplr->y,othplr->z)) {
                continue;
            }
            settarget(othplr,NPF_EAT|NPF_BUSINESS);
            return(1);
        }
    }
    return(0);
}

int npcpickup(void)
{
    int type;
    int qty;
    int i;
    struct treasure *trs;

    if (npctype->flags&NTF_GREEDY && npcplr->align!=ALN_GOOD && rndint(1,100)<=75 &&
            (i=firsttreasure(npcplr->x,npcplr->y,npcplr->z,0))>=0) {
        trs=treasures+i;
        while (npcplr->x==trs->x && npcplr->y==trs->y && npcplr->z==trs->z) {
            if ((type=trs->item.type)>0) {
                if (type==ITM_CORPSE && findbyid(trs->item.owner) && scatter(othplr)) {
                    return(1);
                }
                if (itemvalue(&trs->item)>0L && itemsize(&trs->item)<=2) {
                    if (items[type].maxqty<(qty=trs->item.qty)) {
                        qty=items[type].maxqty;
                    }
                    if (intosack(npcplr,&trs->item,qty)) {
                        telltake(npcplr,type,npcplr->x,npcplr->y,npcplr->z);
                        taketreasure(i,qty);
                    }
                    return(1);
                }
            }
            if (++i>=ntreasure) {
                break;
            }
            trs++;
        }
    }
    return(0);
}

int npcattack(struct sasplr *plr)
{
    int type;
    int i;
    int which;
    int hand;
    int ranged;
    int most;
    int one;
    int struck;
    int n;
    struct attack *atk;
    int list[6];

    if (!(npc->flags&NPF_ATTACK) || noharm(plr)) {
        return(0);
    }
    if ((type=weaponof(npcplr,&hand))>0) {
        if (!together(npcplr,plr) || isranged(type)) {
            if ((ranged=rangedof(npcplr,&hand))>0 && cansee(npcplr,plr)) {
                type=ranged;
                if (together(npcplr,plr)) {
                    fleefrom(plr->x,plr->y,plr->z);
                    return(1);
                }
            } else {
                return(0);
            }
        }
        if (isranged(type)) {
            if (isbow(type)) {
                makeitem(ITM_ARROW,1,&npcplr->hands[otherhand(hand)]);
                npcplr->flags|=PLF_NOCKED;
                shootat(plr,hand);
            } else {
                npc->threw=type;
                throwat(plr,hand);
            }
        } else {
            strikeweapon(plr,hand);
        }
    } else if (npcplr->race<1 && npctype->attack>0) {
        atk=&attacks[npctype->attack];
        most=min(5,npctype->nattack);
        one=0;
        if (rndint(1,100)<=max(0,npctype->mixpct)) {
            one=1;
            most=rndint(1,most);
        }
        n=0;
        setmem(list,sizeof(list),0);
        for (i=0;i<NATTACKS;i++) {
            if (hasattack(npcplr,i)) {
                if (i<5 || rndint(1,100)<=max(0,npctype->spcpct)) {
                    list[n]=i;
                    n++;
                    if (!one && i==5) {
                        most++;
                    }
                }
            }
        }
        if (n==0) {
            return(0);
        }
        struck=0;
        for (i=0;i<most && !isdead(plr);i++) {
            if (one) {
                do {
                    if ((which=list[rndint(1,n)-1])==5 && npc->spcwait>0) {
                        which=-1;
                    }
                } while (which<0);
            } else if ((which=list[i])==5 && npc->spcwait>0) {
                which=-1;
            }
            if (which>=0 && inreach(plr,atk->flags[which])) {
                naturalattack(plr,which);
                struck=1;
                if (which==5) {
                    npc->spcwait=npctype->spcwait;
                }
            }
            i++;
        }
        if (!struck) {
            return(0);
        }
    } else if (!handsfull(npcplr)) {
        if (!together(npcplr,plr)) {
            return(0);
        }
        strikehands(plr);
    }
    if (npcplr->align==ALN_GOOD && plr->align==ALN_GOOD && healthlevel(plr)>1) {
        cleartarget(npcplr);
    }
    return(1);
}

int inreach(struct sasplr *plr,long flags)
{
    if (together(npcplr,plr)) {
        if (!(flags&4L)) {
            return(1);
        }
    } else if (flags&6L && cansee(npcplr,plr)) {
        return(1);
    }
    return(0);
}

int hasattack(struct sasplr *plr,int n)
{
    int i;
    struct attack *atk;

    if (n>=0 && n<=5 && (i=npcof(plr)->type->attack)>0) {
        atk=&attacks[i];
        if (atk->high[n]>0 || atk->hitmsg[n]>0 || atk->flags[n]>0L) {
            return(1);
        }
    }
    return(0);
}

void naturalattack(struct sasplr *plr,int n)
{
    int result;
    char *s;
    int points;
    int msg;
    long flags;
    struct attack *atk;

    atk=&attacks[npctype->attack];
    flags=atk->flags[n];
    if (flags&1L) {
        result=dice(2,6)==12 ? 8 : 7;
        if (flags&ATF_BURN) {
            flamecone(dirto(npcplr,plr));
        }
    } else {
        result=tohit(plr,0);
    }
    switch (result) {
    case RES_HIT:
    case RES_DOUBLE:
        if ((msg=atk->hitmsg[n])>0) {
            s=prfptr;
            xprfmsg(msg,thechar(npcplr),thechar(plr));
            if (prfptr!=s) {
                tellroom2(npcplr,plr);
                xprfmsg(msg,thechar(npcplr),"you");
                sendto(plr);
            }
        }
        if (atk->low[n]>0) {
            points=rndint(atk->low[n],atk->high[n]);
            points=damage(plr,points,result);
            losepts(plr,PTS_HIT,points);
        }
        if (checkslain(plr)) {
            break;
        }
        if (flags&8L && fxworks(plr,CND_POISONED)) {
            poison(plr,fxkind->amount,rndint(fxkind->low,fxkind->high));
        }
        if (flags&ATF_DISEASE && fxworks(plr,CND_DISEASED)) {
            infect(plr,fxkind->amount,rndint(fxkind->low,fxkind->high));
        }
        if ((flags&(ATF_PARALYZE|ATF_PARALYZE2))!=0L && fxworks(plr,CND_PARALYZED)) {
            paralyze(plr,rndint(fxkind->low,fxkind->high),flags&ATF_PARALYZE2 ? 1 : 0);
        }
        if (flags&ATF_PETRIFY && fxworks(plr,CND_PETRIFIED)) {
            kill(plr,CND_PETRIFIED,0);
        }
        if (flags&ATF_STUN && fxworks(plr,CND_STUNNED)) {
            stun(plr,rndint(fxkind->low,fxkind->high));
        }
        if (!(flags&ATF_KILL) || !fxworks(plr,CND_DEAD)) {
            break;
        }
        kill(plr,CND_DEAD,0);
        break;
    default:
        s=prfptr;
        if ((n=atk->missmsg[n])>0) {
            xprfmsg(n,thechar(npcplr),thechar(plr));
        }
        if (prfptr==s) {
            break;
        }
        switch (result) {
        case RES_PARRIED:
            xprfmsg(SPCLBBWO,thechar(plr),anitem(weaponof(plr,NULL)));
            tellroom2(npcplr,plr);
            xprfmsg(n,thechar(npcplr),"you");
            xprfmsg(SPCLBBWP,shortname(weaponof(plr,NULL)));
            break;
        case RES_AURA:
            xprfmsg(SPCLBBMO,thechar(plr));
            tellroom2(npcplr,plr);
            xprfmsg(n,thechar(npcplr),"you");
            xprfmsg(SPCLBBMP);
            break;
        case RES_SHIELD:
            xprfmsg(SPCLBBSO,thechar(plr));
            tellroom2(npcplr,plr);
            xprfmsg(n,thechar(npcplr),"you");
            xprfmsg(SPCLBBSP);
            break;
        case RES_DODGED:
            xprfmsg(SPCLBBDO,thechar(plr));
            tellroom2(npcplr,plr);
            xprfmsg(n,thechar(npcplr),"you");
            xprfmsg(SPCLBBDP);
            break;
        default:
            xprfmsg(SPCLMISS);
            tellroom2(npcplr,plr);
            xprfmsg(n,thechar(npcplr),"you");
            xprfmsg(SPCLMISS);
            break;
        }
        sendto(plr);
        break;
    }
}

int fxworks(struct sasplr *plr,int cond)
{
    int i;

    if ((i=attacks[npctype->attack].effect[cond-1])>0) {
        fxkind=atkfxs[cond-1]+i;
        if (rndint(1,100)<=max(0,fxkind->pct)) {
            if (fxkind->flags&1 || !resists(plr,0)) {
                return(1);
            }
        }
    }
    return(0);
}

int getthrown(void)
{
    int n;
    int hand;

    if (npc->threw>0 && (hand=freehand(npcplr))>=0 &&
            (n=findtype(npcplr->x,npcplr->y,npcplr->z,npc->threw))>=0) {
        intohand(npcplr,hand,&trsptr->item,1);
        telltake(npcplr,trsptr->item.type,npcplr->x,npcplr->y,npcplr->z);
        taketreasure(n,1);
        return(1);
    }
    return(0);
}

void follow(struct sasplr *plr)
{
    if (cansee(npcplr,plr)) {
        if (!goto_char(plr)) {
        } else {
            return;
        }
    } else {
        if (npctype->flags&NTF_TRACKS) {
            npcplr->facing=dirto(npcplr,plr);
        }
        if (npcwalk(npcplr->facing,1)) {
            return;
        }
    }
    cleartarget(npcplr);
}

void fleefrom(int x,int y,int z)
{
    int dir;
    int j;
    int i;
    int best;
    int left;
    int x2;
    int y2;
    int z2;
    int first;
    int level;

    dir=0;
    i=0;
    level=0;
    left=min(npctype->moves,12);
    do {
        if (dir==0) {
            for (j=0;j<i;j++) {
                npcstep(path[j],1);
            }
            best=0;
            x2=npcplr->x;
            y2=npcplr->y;
            z2=npcplr->z;
            first=rndint(1,10);
            dir=first;
            left-=i;
        } else {
            if (distance(x,y,npcplr->x,npcplr->y)>distance(x,y,x2,y2)) {
                movmem((char *)path,(char *)bestpath,sizeof(path));
                best=i;
            }
            npcplr->x=x2;
            npcplr->y=y2;
            npcplr->z=z2;
            if ((dir=nextdir(dir))==first) {
                break;
            }
        }
        i=0;
        setmem((char *)path,sizeof(path),0);
        if (i>=left) {
            continue;
        }
        do {
            if (level!=10 && npcstep(DIR_UP,0) && !isat(npcplr,x,y,z)) {
                if (abs(npcplr->z-z)>abs(z2-z)) {
                    path[i]=9;
                    i++;
                    level=9;
                    dir=0;
                    break;
                }
                npcplr->z=z2;
            }
            if (level!=9 && npcstep(DIR_DOWN,0) && !isat(npcplr,x,y,z)) {
                if (abs(npcplr->z-z)>abs(z2-z)) {
                    path[i]=10;
                    i++;
                    level=10;
                    dir=0;
                    break;
                }
                npcplr->z=z2;
            }
            if (!npcstep(dir,0) || isat(npcplr,x,y,z)) {
                break;
            }
            path[i]=dir;
            i++;
        } while (i<left);
    } while (left>0);
    if (best!=0) {
        for (j=0;j<best;j++) {
            npcstep(bestpath[j],1);
        }
    }
    movegang();
}

int nextdir(int dir)
{
    int n;

    if ((n=dir+1)>10) {
        n=1;
    }
    return(n);
}

int npcwalk(int dir,int move)
{
    if (npcstep(dir,move)) {
        movegang();
        return(1);
    }
    return(0);
}

int npcstep(int dir,int move)
{
    int icon;
    int n;

    if (npcfrozen==0 && (icon=maystep(dir))>0 && !slips(npcplr->x,npcplr->y,npcplr->z,1)) {
        npcplr->x+=dirx[dir];
        npcplr->y+=diry[dir];
        npcplr->z+=dirz[dir];
        npcplr->facing=dir;
        if (move!=0) {
            if ((n=openicon(icon))>0) {
                icon=n;
                puticon(npcplr->x,npcplr->y,npcplr->z,icon);
            }
            if (closedicon(icon)) {
                leaveopen(npcplr->x,npcplr->y,npcplr->z,icon);
            }
        }
        return(1);
    }
    npcplr->facing=0;
    return(0);
}

void movegang(void)
{
    struct sasplr *plr;

    plr=npcplr;
    if (isleader(npcplr)) {
        while ((plr=nextingang(plr))!=NULL) {
            plr->x=npcplr->x;
            plr->y=npcplr->y;
            plr->z=npcplr->z;
            plr->facing=npcplr->facing;
        }
    }
}

int maystep(int dir)
{
    int x;
    int y;
    int z;

    if (!canstep(dir,npcplr->x,npcplr->y,npcplr->z,npctype->flags&NTF_DOORS ? 1 : 0)) {
        return(0);
    }
    x=npcplr->x+dirx[dir];
    y=npcplr->y+diry[dir];
    z=npcplr->z+dirz[dir];
    return(maystand(x,y,z));
}

int maystand(int x,int y,int z)
{
    int icon;

    if (!inregion(x,y,z)) {
        return(0);
    }
    if ((icon=geticon(0,x,y,z))==0) {
        return(0);
    }
    if (!likesicon(icon,x,y,z)) {
        return(0);
    }
    return(icon);
}

int likesicon(int icon,int x,int y,int z)
{
    int i;
    int n;

    if (iswater(x,y,z) || !(npctype->flags&NTF_SWIMS)) {
        if (!iswater(x,y,z) || npctype->flags&(NTF_SWIMS|NTF_INWATER)) {
            if (hasflag(npcplr->x,npcplr->y,npcplr->z,CEL_FIRE) || !hasflag(x,y,z,CEL_FIRE) ||
                    npctype->flags&NTF_FIREPROOF) {
                if (npc->flags&NPF_SUMMONED) {
                    return(1);
                }
                i=0;
                while (i<NGROUNDS && (n=npcgroup->ground[i])>0) {
                    if (icon==n) {
                        return(npcgroup->flags&NGF_AVOID ? 0 : 1);
                    }
                    i++;
                }
                if (i==0) {
                    return(1);
                }
                if (npcgroup->flags&NGF_AVOID) {
                    return(1);
                }
            }
        }
    }
    return(0);
}

int inregion(int x,int y,int z)
{
    if (!(npc->flags&NPF_SUMMONED)) {
        if (npcgroup->xlow!=0 && npcgroup->xlow>x) {
            return(0);
        }
        if (npcgroup->xhigh!=0 && npcgroup->xhigh<x) {
            return(0);
        }
        if (npcgroup->ylow!=0 && npcgroup->ylow>y) {
            return(0);
        }
        if (npcgroup->yhigh!=0 && npcgroup->yhigh<y) {
            return(0);
        }
        if (npcgroup->zlow!=0 && npcgroup->zlow>z) {
            return(0);
        }
        if (npcgroup->zhigh!=0 && npcgroup->zhigh<z) {
            return(0);
        }
    }
    return(1);
}

int goto_char(struct sasplr *plr)
{
    if (goto_square(plr->x,plr->y,plr->z)) {
        movegang();
        if (npc->flags&NPF_LEFT && leaderof(npcplr)==plr && together(npcplr,plr)) {
            npc->flags&=~(NPF_LEFT|NPF_SUMMONED);
            cleartarget(npcplr);
        }
        return(1);
    }
    return(0);
}

int goto_square(int x,int y,int z)
{
    int n;
    int dir;
    int left;

    if (isat(npcplr,x,y,z)) {
        return(1);
    }
    if (!maystand(x,y,z)) {
        return(0);
    }
    for (n=0,left=npctype->moves;left>0 && !isat(npcplr,x,y,z);n++,left--) {
        if (!npcstep(dir=dirtosquare(npcplr,x,y,z),1)) {
            switch (dir) {
            case DIR_NORTH:
                if (!npcstep(DIR_NORTHEAST,1) && !npcstep(DIR_NORTHWEST,1) &&
                        !npcstep(DIR_EAST,1) && !npcstep(DIR_WEST,1)) {
                    return(n);
                }
                break;
            case DIR_SOUTH:
                if (!npcstep(DIR_SOUTHEAST,1) && !npcstep(DIR_SOUTHWEST,1) &&
                        !npcstep(DIR_EAST,1) && !npcstep(DIR_WEST,1)) {
                    return(n);
                }
                break;
            case DIR_EAST:
                if (!npcstep(DIR_NORTHEAST,1) && !npcstep(DIR_SOUTHEAST,1) &&
                        !npcstep(DIR_NORTH,1) && !npcstep(DIR_SOUTH,1)) {
                    return(n);
                }
                break;
            case DIR_WEST:
                if (!npcstep(DIR_NORTHWEST,1) && !npcstep(DIR_SOUTHWEST,1) &&
                        !npcstep(DIR_NORTH,1) && !npcstep(DIR_SOUTH,1)) {
                    return(n);
                }
                break;
            case DIR_NORTHEAST:
                if (abs(npcplr->x-x)<abs(npcplr->y-y)) {
                    if (!npcstep(DIR_EAST,1) && !npcstep(DIR_NORTH,1)) {
                        return(n);
                    }
                } else if (!npcstep(DIR_NORTH,1) && !npcstep(DIR_EAST,1)) {
                    return(n);
                }
                break;
            case DIR_NORTHWEST:
                if (abs(npcplr->x-x)<abs(npcplr->y-y)) {
                    if (!npcstep(DIR_NORTH,1) && !npcstep(DIR_WEST,1)) {
                        return(n);
                    }
                } else if (!npcstep(DIR_WEST,1) && !npcstep(DIR_NORTH,1)) {
                    return(n);
                }
                break;
            case DIR_SOUTHEAST:
                if (abs(npcplr->x-x)<abs(npcplr->y-y)) {
                    if (!npcstep(DIR_EAST,1) && !npcstep(DIR_SOUTH,1)) {
                        return(n);
                    }
                } else if (!npcstep(DIR_SOUTH,1) && !npcstep(DIR_EAST,1)) {
                    return(n);
                }
                break;
            case DIR_SOUTHWEST:
                if (abs(npcplr->x-x)<abs(npcplr->y-y)) {
                    if (!npcstep(DIR_SOUTH,1) && !npcstep(DIR_WEST,1)) {
                        return(n);
                    }
                } else if (!npcstep(DIR_WEST,1) && !npcstep(DIR_SOUTH,1)) {
                    return(n);
                }
                break;
            }
        }
    }
    return(n);
}

int dirto(struct sasplr *plr,struct sasplr *other)
{
    return(dirtosquare(plr,other->x,other->y,other->z));
}

int dirtosquare(struct sasplr *plr,int x,int y,int z)
{
    if (plr->z<z && canclimbup(plr->x,plr->y,plr->z)) {
        return(9);
    }
    if (plr->z>z && canclimbdown(plr->x,plr->y,plr->z)) {
        return(10);
    }
    return(whichway(plr,x,y));
}

void npctalk(void)
{
    int text;
    int msg;
    int nearby;
    int i;
    struct chatter *chat=&chatters[npctype->chatter];

    i=npc->say;
    text=chat->say[i];
    msg=chat->noise[i];
    if (text>0) {
        if (chat->flags[i]&CHF_EMOTE) {
            npcemote(text);
        } else if (chat->flags[i]&CHF_SHOUT) {
            npcshout(text);
        } else {
            npcsay(text);
        }
    }
    if (msg>0) {
        nearby=0;
        if (chat->flags[i]&CHF_VERBATIM) {
            nearby=1;
        }
        npcnoise(msg,nearby,chat->from[i],chat->to[i]);
    }
}

void npcsay(int msg,...)
{
    char *ap;

    va_start(ap,msg);
    npcspeak(0,msg,ap);
}

void npcshout(int msg,...)
{
    char *ap;

    va_start(ap,msg);
    npcspeak(1,msg,ap);
}

void npcspeak(int shout,int msg,char *ap)
{
    char *s;
    char *fmt;

    if (shout!=0) {
        xprf("%s shouts: ",thechar(npcplr));
    } else {
        xprf("%s says: ",thechar(npcplr));
    }
    fmt=prfptr;
    xprf("\"");
    vprfmsg(msg,ap);
    xprf("\"");
    if (shout!=0) {
        uptext(fmt);
    }
    s=spr2(fmt);
    xprf("\r");
    tellroom(npcplr);
    hearvoice(npcplr,s,shout);
}

void npcemote(int msg,...)
{
    char *ap;

    xprf("%s: \"",charname(npcplr));
    va_start(ap,msg);
    vprfmsg(msg,ap);
    xprf("\"\r");
    tellroom(npcplr);
}

void npcnoise(int msg,int nearby,int from,int to)
{
    hearnoise(0,npcplr,npcplr->x,npcplr->y,npcplr->z,rawmsg(msg),nearby,from,to);
}

void provoke(struct sasplr *plr,struct sasplr *other)
{
    provoked(plr,other);
    provoked(other,plr);
}

void provoked(struct sasplr *plr,struct sasplr *other)
{
    struct sasplr *saved;

    if (isnpc(other)) {
        saved=npcplr;
        pointnpc(other);
        if (!scared(plr)) {
            settarget(plr,NPF_ATTACK|NPF_BUSINESS);
            npcplr->facing=dirto(npcplr,plr);
        }
        pointnpc(saved);
    } else {
        usrof(other->chan)->fought=atxtim;
    }
}

int scared(struct sasplr *plr)
{
    if (cansee(npcplr,plr)) {
        if (npc->flags&NPF_FLEE) {
            return(1);
        }
        if (healthlevel(npcplr)>=npctype->fleewhen) {
            if (rndint(1,100)<=max(0,npctype->fleepct)) {
                settarget(plr,NPF_FLEE);
                return(1);
            }
        }
        if (npcplr->class==-1 && spellon(plr,SPL_HOLYAURA)) {
            settarget(plr,NPF_FLEE);
            return(1);
        }
    }
    return(0);
}

void settarget(struct sasplr *plr,int flags)
{
    struct sasplr *chief;

    if ((npc->flags&flags)!=flags) {
        if (isingang(npcplr) && (chief=leaderof(npcplr))!=NULL) {
            do {
                cleartarget(chief);
                npcof(chief)->target=chartotarget(plr->chan);
                npcof(chief)->flags|=flags;
            } while ((chief=nextingang(chief))!=NULL);
        } else {
            cleartarget(npcplr);
            npc->target=chartotarget(plr->chan);
            npc->flags|=flags;
        }
    }
}

void cleartarget(struct sasplr *plr)
{
    npcof(plr)->target=0;
    npcof(plr)->flags&=~(NPF_ATTACK|NPF_FLEE|NPF_EAT|NPF_BUSINESS|NPF_SELL|NPF_APPRAISE);
}

void hearcustomer(struct sasplr *plr,char *text)
{
    pointnpc(plr);
    nxtcmd=text;
    if (nextis("hi") || nextis("hello")) {
        npcanswer(sasplr,0,hellomsgs);
    } else if (nextis("show")) {
        if (nextis("prices")) {
            showprices();
        } else {
            npcanswer(sasplr,4,unknownmsgs);
        }
    } else if (nextis("buy") && !endofcmd()) {
        buyfrom(0);
    } else if (nextis("sell") && !endofcmd()) {
        sellto();
    } else if (nextis("appraise") && !endofcmd()) {
        if (nextis("hide")) {
            askhide(1);
        } else {
            buyfrom(1);
        }
    } else if (nextis("remove hide") && endofcmd()) {
        askhide(0);
    } else {
        npcanswer(sasplr,4,unknownmsgs);
    }
}

void npcanswer(struct sasplr *plr,int which,int (*msgs)[3])
{
    int i;
    int msg;

    if ((i=npctype->answers[which])>0 && (msg=msgs[i-1][rndint(1,3)-1])>0) {
        npcsay(msg,plr);
    }
}

void showprices(void)
{
    int type;
    int i;
    int x;
    int y;
    int count;
    int shop;
    long price;
    struct sasitem *item;

    if ((shop=npctype->shop)==0) {
        npcanswer(sasplr,3,nodealmsgs);
    } else if (findcounter(sasplr,&x,&y)) {
        if ((count=numinshop(shop))>0) {
            xprf("ITEM..................................  PRICE\r");
            for (i=0;i<count;i++) {
                item=&shopitems[shop][i];
                if ((type=item->type)>0) {
                    if (contents(item)) {
                        type=item->inside;
                    }
                    price=itemvalue(item);
                    xprf("%-38.38s  %5ld gp\r",singular(type),price);
                }
            }
            sendto(sasplr);
        } else {
            npcsay(NTHFOS);
        }
    } else {
        npcsay(COVCTR);
    }
}

int numinshop(int shop)
{
    int n;
    int i;

    n=0;
    for (i=0;i<NSTOCK;i++) {
        if (shopitems[shop][i].type<=0) {
            continue;
        }
        n++;
    }
    return(n);
}

void sellto(void)
{
    int x;
    int y;

    getname(nxtcmd,NULL);
    if (findinshop(namebuf)) {
        if (npctype->shop!=0) {
            if (findcounter(sasplr,&x,&y)) {
                deliver(sasplr,x,y,sasplr->z);
            }
        } else if (npc->target==0) {
            if (together(sasplr,npcplr)) {
                deliver(sasplr,npcplr->x,npcplr->y,npcplr->z);
            } else if (maystand(sasplr->x,sasplr->y,sasplr->z)) {
                settarget(sasplr,NPF_BUSINESS|NPF_SELL);
                npcsay(BEWTHU,sasplr);
            } else {
                npcsay(COVHRE);
            }
        } else {
            npcsay(BSYNOW,sasplr);
        }
    } else {
        npcanswer(sasplr,3,nodealmsgs);
    }
}

int findinshop(char *s)
{
    int i;
    int shop;
    struct sasitem *item;
    int type;

    if ((shop=npctype->shop)>0) {
        for (i=0;i<NSTOCK;i++) {
            item=&shopitems[shop][i];
            if ((type=item->type)>0 && itemnamed(s,item)) {
                copyitem(item,shopitem);
                return(1);
            }
        }
    } else if ((type=npctype->sells)>0 && typenamed(s,type)) {
        makeitem(type,1,shopitem);
        return(1);
    }
    return(0);
}

void deliver(struct sasplr *plr,int x,int y,int z)
{
    long price;

    price=itemvalue(shopitem);
    if (plr->gold>=price) {
        switch (shopitem->type) {
        case ITM_DOZENARROWS:
            shopitem->type=ITM_ARROW;
            shopitem->qty=12;
            break;
        default:
            shopitem->qty=1;
            break;
        }
        dropat(npcplr,x,y,z,shopitem,1);
        telldrop(npcplr,shopitem->type,x,y,z,1);
        plr->gold-=price;
        npcanswer(plr,2,sellmsgs);
        return;
    }
    x=shopitem->type;
    if (contents(shopitem)) {
        x=shopitem->inside;
    }
    npcsay(COSTIS,singular(x),goldpieces(price));
}

void buyfrom(int appraise)
{
    int type;
    int shop;
    int x;
    int y;
    int n;
    long price;

    if ((shop=npctype->shop)>0) {
        if (findcounter(sasplr,&x,&y)) {
            getname(nxtcmd,NULL);
            if ((n=findonground(x,y,sasplr->z,namebuf))>=0) {
                type=trsptr->item.type;
                if (contents(&trsptr->item)) {
                    type=trsptr->item.inside;
                }
                price=-1L;
                if (shop==SHP_POTIONS && items[type].kind==ITK_POTION) {
                    price=(40L*itemvalue(&trsptr->item)+50L)/100L;
                } else if (shop==SHP_GEMS && items[type].kind==ITK_GEM) {
                    price=(95L*itemvalue(&trsptr->item)+50L)/100L;
                } else if (shop==SHP_WEAPONS && isweapon(type)) {
                    price=(40L*itemvalue(&trsptr->item)+50L)/100L;
                } else if (shop==SHP_ARMOR && isarmor(type)) {
                    price=(40L*itemvalue(&trsptr->item)+50L)/100L;
                } else if (shop==SHP_GENERAL) {
                    price=itemvalue(&trsptr->item);
                    if (!(trsptr->item.flags&ITF_FOOD)) {
                        price=(30L*price+50L)/100L;
                    }
                }
                if (price>0L) {
                    if (appraise!=0) {
                        npcsay(ISWRTH,singular(type),goldpieces(price));
                    } else {
                        if (shop==SHP_GENERAL && !(trsptr->item.flags&ITF_FOOD)) {
                            movmem((char *)&shopitems[shop][0].type,
                                    (char *)&shopitems[shop][1].type,
                                    (NSTOCK-1)*sizeof(struct sasitem));
                            copyitem(&trsptr->item,shopitems[shop]);
                            shopitems[shop][0].owner=0L;
                        }
                        taketreasure(n,1);
                        sasplr->gold+=price;
                        npcanswer(sasplr,1,buymsgs);
                    }
                } else if (price<0L) {
                    npcsay(appraise!=0 ? NOAPPR : NOINTR,plural(type));
                } else {
                    npcsay(WRTHLS,singular(type));
                }
            } else {
                npcsay(PUTONC);
            }
        } else {
            npcsay(COVCTR);
        }
    } else {
        npcanswer(sasplr,3,nodealmsgs);
    }
}

void askhide(int appraise)
{
    int flags;

    if (npctype->shop==SHP_HIDES) {
        if (npc->target==0) {
            flags=NPF_BUSINESS|NPF_SKIN;
            if (appraise) {
                flags|=NPF_APPRAISE;
            }
            settarget(sasplr,flags);
            if (together(npcplr,sasplr)) {
                skincorpse(sasplr);
                cleartarget(npcplr);
            } else if (maystand(sasplr->x,sasplr->y,sasplr->z)) {
                npcsay(BEWTHU,sasplr);
            } else {
                npcsay(COVHRE);
                cleartarget(npcplr);
            }
        } else {
            npcsay(BSYNOW,sasplr);
        }
    } else {
        npcanswer(sasplr,3,nodealmsgs);
    }
}

void skincorpse(struct sasplr *plr)
{
    int type;
    long gold;

    if (findtype(npcplr->x,npcplr->y,npcplr->z,ITM_CORPSE)>=0) {
        if (findbyid(trsptr->item.owner) && isnpc(othplr) && (type=othnpc->type->hide)>0) {
            gold=items[type].value/3L;
            if (npc->flags&NPF_APPRAISE) {
                npcsay(HIDMAK,singular(type),goldpieces(gold),plr);
            } else if (plr->gold>=gold) {
                makeitem(type,1,&trsptr->item);
                plr->gold-=gold;
                npcanswer(plr,2,sellmsgs);
            } else {
                npcsay(COFSRV,goldpieces(gold),plr);
            }
        } else {
            npcsay(SKNNOG);
        }
    } else {
        npcsay(NOSKIN);
    }
}

void summon(int type)
{
    int i;

    for (i=0;i<ngroups;i++) {
        if (npcgroups[i].type!=type) {
            continue;
        }
        spawngroup(npcgroups+i,1,0);
    }
}

void spawnround(void)
{
    removedead();
    spawngroup(&npcgroups[rndint(1,ngroups)-1],0,1);
}

void spawngroup(struct npcgroup *group,int most,int hidden)
{
    int n;
    int i;

    if (nnpcs<maxnpcs && group->count<group->max) {
        if (hidden==0 || !playernear(group->x,group->y,group->z)) {
            n=1;
            if (rndint(1,100)<=max(0,group->pct) && group->bunch>1) {
                n=rndint(2,group->bunch);
                if (group->count+n>group->max) {
                    n=group->max-group->count;
                }
            }
            if (most>0 && n>most) {
                n=most;
            }
            for (i=0;i<n && nnpcs<maxnpcs;i++) {
                newnpc(group);
                if (n<=1) {
                    continue;
                }
                npc->flags|=NPF_GANG;
                if (i!=0) {
                    continue;
                }
                npc->flags|=NPF_LAST;
            }
        }
    }
}

void newnpc(struct npcgroup *group)
{
    int stat;
    int i;
    int type;
    int count;
    int qty;
    int hand;
    int points;
    int n;
    int pick;
    struct sasplr *plr;

    npc=npcs+nnpcs;
    nnpcs++;
    plr=npc->plr;
    setmem(npc,sizeof(struct sasnpc),0);
    npc->plr=plr;
    npc->group=group;
    npc->type=&npctypes[group->type-1];
    npcplr=npc->plr;
    setmem((char *)npcplr,sizeof(struct sasplr),0);
    npcplr->chan=-nnpcs;
    pointnpc(npcplr);
    npcgroup->count++;
    if (++npcserial<0L) {
        npcserial=1L;
    }
    npcplr->id=-npcserial;
    stzcpy(npcplr->name,plainname(npctype->name),21);
    npcplr->align=npctype->align;
    if (npctype->age<0) {
        npcplr->age=agelimits[rndint(0,4)];
    } else {
        npcplr->age=agelimits[npctype->age];
    }
    npcplr->sex=npctype->sex;
    npcplr->race=npctype->race;
    npcplr->class=npctype->class;
    npcplr->level=npctype->level;
    points=0;
    if (npcplr->race<1) {
        if (npctype->hitlow>0) {
            n=rndint(npctype->hitlow,npctype->hithigh);
            points=dice(n,8);
        }
        if (npctype->hitdice>0) {
            points+=dice(npctype->hitdice,npctype->hitside);
        }
    } else {
        i=0;
        while (i++<npcplr->level) {
            points+=rollhits(npcplr,i);
        }
    }
    for (stat=0;stat<NSTATS;stat++) {
        if (npctype->stats[stat]>0) {
            setstat(npcplr,stat,npctype->stats[stat],1);
        } else {
            setstat(npcplr,stat,dice(8,3),1);
        }
    }
    setpts(npcplr,PTS_HIT,points,1);
    npcplr->x=npcgroup->x;
    npcplr->y=npcgroup->y;
    npcplr->z=npcgroup->z;
    for (hand=0;hand<=LEFTHAND;hand++) {
        if (rndint(1,100)<=max(0,npctype->handpct[hand]) && npcweapon(hand)) {
            npc->flags|=hand==0 ? NPF_RIGHTHAND : NPF_LEFTHAND;
        }
    }
    if (rndint(1,100)<=max(0,npctype->armrpct)) {
        for (i=0;i<3;i++) {
            if (npctype->armritm[i]==0) {
                break;
            }
        }
        if (i>0) {
            pick=rndint(1,i)-1;
            type=npctype->armritm[pick];
            makeitem(type,1,&npcplr->armor);
        }
    }
    if (rndint(1,100)<=max(0,npctype->robepct)) {
        for (i=0;i<3;i++) {
            if (npctype->robeitm[i]==0) {
                break;
            }
        }
        if (i>0) {
            pick=rndint(1,i)-1;
            type=npctype->robeitm[pick];
            makeitem(type,1,&npcplr->robe);
        }
    }
    if (bowof(npcplr,&hand)) {
        clearitem(&npcplr->hands[otherhand(hand)]);
        makeitem(ITM_ARROW,rndint(3,12),npcplr->belt);
    }
    if (npctype->flags&NTF_GREEDY && (count=rndint(0,5))>0) {
        i=0;
        for (stat=0;stat<count;stat++) {
            qty=1;
            switch (type=rndint(1,numitmt())) {
            case ITM_SILVER:
            case ITM_GOLD:
                qty=rndint(1,3);
                break;
            case ITM_RING1:
                break;
            default:
                switch (items[type].kind) {
                case ITK_GEM:
                    if (items[type].value>100L && rndint(1,100)<95) {
                        type=0;
                    }
                    break;
                case ITK_SCROLL:
                case ITK_POTION:
                    break;
                default:
                    type=0;
                    break;
                }
                break;
            }
            if (type>0 && !hasinsack(type)) {
                makeitem(type,qty,&npcplr->sack[i++]);
            }
        }
    }
}

int npcweapon(int hand)
{
    int hi;
    int type;
    int i;

    for (hi=0;hi<5;hi++) {
        if (npctype->handitm[hand][hi]==0) {
            break;
        }
    }
    if (hi>0) {
        i=rndint(1,hi)-1;
        type=npctype->handitm[hand][i];
        makeitem(type,1,&npcplr->hands[hand]);
        return(1);
    }
    return(0);
}

int hasinsack(int type)
{
    int i;

    for (i=0;i<NSACK;i++) {
        if (npcplr->sack[i].type==type) {
            return(1);
        }
    }
    return(0);
}

int samekind(struct sasplr *plr,struct sasplr *other)
{
    if (isnpc(plr) && isnpc(other)) {
        return(npcof(plr)->type==npcof(other)->type);
    }
    return(0);
}

int gangsize(struct sasplr *plr)
{
    int n;
    struct sasplr *chief;

    n=0;
    if (isingang(plr) && (chief=leaderof(plr))!=NULL) {
        do {
            n++;
        } while ((chief=nextingang(chief))!=NULL);
    }
    return(n);
}

int isleader(struct sasplr *plr)
{
    if (isingang(plr) && leaderof(plr)==plr) {
        return(1);
    }
    return(0);
}

struct sasplr *leaderof(struct sasplr *plr)
{
    int who;
    struct sasplr *member;
    struct sasplr *leader;

    member=plr;
    leader=NULL;
    while (npcof(member)->flags&NPF_GANG) {
        if (!(npcof(member)->flags&NPF_LEFT) && !isdead(member)) {
            leader=member;
        }
        if (npcof(member)->flags&NPF_LAST || (who=member->chan+1)<=0) {
            break;
        }
        member=plrof(who);
    }
    return(leader);
}

int mayact(struct sasplr *plr)
{
    if (!isingang(plr) || isleader(plr)) {
        return(1);
    }
    return(0);
}

int isingang(struct sasplr *plr)
{
    if (!isdead(plr)) {
        othnpc=npcof(plr);
        if (othnpc->flags&NPF_GANG && !(othnpc->flags&NPF_LEFT)) {
            return(1);
        }
    }
    return(0);
}

struct sasplr *nextingang(struct sasplr *plr)
{
    int who;
    struct sasnpc *npcp;

    do {
        if (abs(who=plr->chan-1)>nnpcs) {
            return(NULL);
        }
        plr=plrof(who);
        npcp=npcof(plr);
        if (!(npcp->flags&NPF_GANG)) {
            return(NULL);
        }
        if (npcp->flags&NPF_LAST) {
            return(NULL);
        }
    } while (npcp->flags&NPF_LEFT || isdead(plr));
    return(plr);
}

int targethere(void)
{
    int who;

    if ((who=npc->target)!=0) {
        if (who>0) {
            who--;
        }
        if (setother(who)) {
            if (!isdead(othplr) || npc->flags&NPF_EAT) {
                return(1);
            }
        }
        cleartarget(npcplr);
    }
    return(0);
}

int chartotarget(int who)
{
    if (who>=0) {
        who++;
    }
    return(who);
}

struct sasplr *npcchar(int who)
{
    return(npcs[abs(who)-1].plr);
}

struct sasnpc *npcof(struct sasplr *plr)
{
    return(&npcs[abs(plr->chan)-1]);
}
