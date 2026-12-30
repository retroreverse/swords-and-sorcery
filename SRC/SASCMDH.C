/***************************************************************************
 *                                                                         *
 *   SASCMDH.C                                                             *
 *                                                                         *
 *   The command handlers: the queue of commands, the commands of the      *
 *   sysop and those of the players.                                       *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

struct injcmd injcmds[NINJCMDS] = {
  {"?",injhelp,SOPHLP},
  {"cast",injcast,HLPCSP},
  {"freeze",injfreeze,NOFHLP},
  {"goto",injgoto,HLPGTO},
  {"help",injhelp,SOPHLP},
  {"inject",injinject,HLPINJ},
  {"make",injmake,HLPMAK},
  {"noharm",injnoharm,HLPNOH},
  {"report",injreport,HLPRPT},
  {"rest",injrest,HLPSRE},
  {"summon",injsummon,HLPSUM},
  {"who is",injwhois,HLPWHO}
};
struct sascmd commands[NCOMMANDS] = {
  {".",3,0,cmdinject,NOFHLP},
  {"?",0,4,cmdhelp,NOFHLP},
  {"attack",2,3,cmdattack,HLPATT,CMF_UNHIDE|CMF_UNNOCK},
  {"belt",2,1,cmdbelt,HLPBEL,CMF_UNHIDE|CMF_UNNOCK},
  {"cast",2,3,cmdcast,HLPCAS},
  {"climb",2,0,cmdclimb,HLPCLI,CMF_UNHIDE|CMF_UNNOCK},
  {"close",2,1,cmdclose,HLPOPC,CMF_UNHIDE|CMF_UNNOCK},
  {"color",0,4,cmdcolor,HLPCOL},
  {"dive",2,2,cmddive,HLPDIV,CMF_UNHIDE|CMF_UNNOCK},
  {"drag",2,1,cmddrag,HLPDRG,CMF_UNHIDE|CMF_UNNOCK},
  {"draw",2,1,cmddraw,HLPDRA,CMF_UNHIDE|CMF_UNNOCK},
  {"drink",2,1,cmddrink,HLPDRI,CMF_UNHIDE|CMF_UNNOCK},
  {"drop",2,1,cmddrop,HLPDRO,CMF_UNHIDE|CMF_UNNOCK},
  {"eat",2,1,cmdeat,HLPEAT,CMF_UNHIDE|CMF_UNNOCK},
  {"end",0,4,cmdexit,HLPEXI},
  {"exit",0,4,cmdexit,HLPEXI},
  {"fight",2,3,cmdattack,HLPATT,CMF_UNHIDE|CMF_UNNOCK},
  {"get",2,1,cmdget,HLPGET,CMF_UNHIDE|CMF_UNNOCK},
  {"go",1,2,cmdgo,HLPMOV,CMF_UNHIDE},
  {"help",0,4,cmdhelp,NOFHLP},
  {"hide",2,2,cmdhide,HLPHID},
  {"look",1,0,cmdlook,HLPLOO},
  {"move",1,2,cmdgo,HLPMOV,CMF_UNHIDE},
  {"nock",2,1,cmdnock,HLPNOC},
  {"open",2,1,cmdopen,HLPOPC,CMF_UNHIDE|CMF_UNNOCK},
  {"place",2,1,cmdput,HLPPUT,CMF_UNHIDE|CMF_UNNOCK},
  {"put",2,1,cmdput,HLPPUT,CMF_UNHIDE|CMF_UNNOCK},
  {"quit",0,4,cmdexit,HLPEXI},
  {"read",2,1,cmdread,HLPREA,CMF_UNHIDE},
  {"ready",2,1,cmddraw,HLPDRA,CMF_UNHIDE|CMF_UNNOCK},
  {"redraw",0,4,cmdredraw,HLPRED},
  {"remove",2,1,cmdremove,HLPREM,CMF_UNHIDE|CMF_UNNOCK},
  {"rest",2,3,cmdrest,HLPRES,CMF_UNNOCK},
  {"search",2,1,cmdsearch,HLPSEA,CMF_UNHIDE|CMF_UNNOCK},
  {"sheathe",2,1,cmdbelt,HLPBEL,CMF_UNHIDE|CMF_UNNOCK},
  {"shoot",2,3,cmdshoot,HLPSHT,CMF_UNHIDE|CMF_UNNOCK},
  {"show",2,0,cmdshow,HLPSHO},
  {"steal",2,2,cmdsteal,HLPSTE,CMF_UNHIDE|CMF_UNNOCK},
  {"swap",2,1,cmdswap,HLPSWA,CMF_UNHIDE|CMF_UNNOCK},
  {"swim",1,2,cmdswim,HLPSWI,CMF_UNHIDE|CMF_UNNOCK},
  {"take",2,1,cmdget,HLPGET,CMF_UNHIDE|CMF_UNNOCK},
  {"throw",2,2,cmdthrow,HLPTHR,CMF_UNHIDE|CMF_UNNOCK},
  {"turn",2,1,cmdturn,HLPTUR,CMF_UNHIDE},
  {"verbose",2,4,cmdverbose,HLPVER},
  {"wear",2,1,cmdwear,HLPWEA,CMF_UNHIDE},
  {"x",0,4,cmdexit,HLPEXI}
};
struct sascmd *curcmd;
int npcfrozen;

void sascmdh(void)
{
}

void resetinput(int chan)
{
    struct sasusr *usr;

    if ((usr=usrof(chan))!=NULL) {
        usr->nqueue=0;
        usr->lastcmd[0]=0;
        usr->inpcol=0;
        usr->flags&=~(USF_WAKE|USF_QUIET|USF_ESC|USF_CSI);
        usr->flags|=USF_PROMPT;
        btucli(chan);
    }
}

void gotcommand(void)
{
    queuecommand();
    btuxmt(usrnum,spr("\x1b[%d;%dH ",21,1));
}

void queuecommand(void)
{
    if (sasusr->nqueue<6) {
        stzcpy(sasusr->queue[sasusr->nqueue],nxtcmd,79);
        sasusr->nqueue++;
    }
}

void nextcommand(void)
{
    int i;

    if (sasusr->nqueue>0) {
        outstr(usrnum,spr("\x1b[%d;%dH",21,1));
        outstr(usrnum,"\x1b[K");
        sasusr->nqueue--;
        stzcpy(input,(char *)sasusr->queue,256);
        i=0;
        while (sasusr->nqueue>i) {
            movmem(sasusr->queue[i+1],sasusr->queue[i],LINESIZ);
            i++;
        }
        parsin();
        if (margc==1 && sameto(margv[0],"repeat")) {
            stzcpy(input,sasusr->lastcmd,256);
            parsin();
        }
        bgncnc();
        sasusr->flags|=USF_NEWMSG|USF_PROMPT;
        if (morcnc()!=0) {
            if (docommand()) {
                stzcpy(sasusr->lastcmd,input,79);
            }
        } else {
            tellmsg(TYPQFH);
        }
        if (sasusr->flags&USF_LEAVE) {
            sasusr->flags&=~USF_LEAVE;
            leavegame();
            outprf(usrnum);
        } else {
            if (!isdead(sasplr)) {
                if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
                    tellmsg(URINWTR);
                } else if (isunderwater(sasplr->x,sasplr->y,sasplr->z)) {
                    tellmsg(SUBMRG);
                } else if (hasflag(sasplr->x,sasplr->y,sasplr->z,CEL_FIRE)) {
                    tellmsg(INFIRE);
                } else if (isice(sasplr->x,sasplr->y,sasplr->z)) {
                    tellmsg(ONICE);
                } else if (sasplr->flags&PLF_HIDDEN) {
                    tellmsg(HIDISH);
                }
            }
            tellf("");
        }
    }
}

int docommand(void)
{
    int ncmds;
    int cost;
    char *s;

    if (!sameto(".inject",nxtcmd)) {
        s=nxtcmd;
        if (findcommand()) {
            ncmds=1;
            cost=curcmd->cost;
            if (anothercmd() && findcommand()) {
                cost+=curcmd->cost;
                ncmds=2;
            }
            if (ncmds>1 && cost>3) {
                tellmsg(INVCMD);
                return(0);
            }
            nxtcmd=s;
        }
        if (skippast("/")) {
            nxtcmd++;
            cmdstart=nxtcmd;
            if (!talkto()) {
                talk(0);
            }
        }
        nxtcmd=s;
    }
    if (morcnc()==0 || *nxtcmd=='/') {
        return(1);
    }
    cmdstart=nxtcmd;
    if (findcommand()) {
        if (!runcommand()) {
            return(0);
        }
        if (!(sasusr->flags&USF_LEAVE) && anothercmd()) {
            cmdstart=nxtcmd;
            if (findcommand()) {
                return(runcommand());
            }
            tellmsg(INVCMD);
            return(0);
        }
        return(1);
    } else {
        if (chant()) {
            nxtcmd=cmdstart;
            talk(1);
            return(0);
        }
        if (!talkto()) {
            tellmsg(INVCMD);
        }
        return(0);
    }
    return(1);
}

int runcommand(void)
{
    int how;

    if (isgameop() || curcmd->perm<=2) {
        if (!(sasusr->flags&USF_SPEAK) && curcmd->perm>1) {
            tellmsg(NOCACS);
            return(0);
        }
        if ((how=isdead(sasplr))>0 && curcmd->perm>0) {
            tellmsg(URDEAD,condnames[how]);
            return(0);
        }
        if (!peekdir()) {
            getword();
        }
        if ((*curcmd->rou)()) {
            if (curcmd->flags&CMF_UNHIDE) {
                unhide(sasplr);
            }
            if (curcmd->flags&CMF_UNNOCK) {
                unnock(sasplr);
            }
            return(1);
        }
    }
    tellmsg(INVCMD);
    return(0);
}

int findcommand(void)
{
    int i;
    char *word;

    if (!endofcmd()) {
        if (peekdir()) {
            word="go";
        } else {
            word=peekword();
        }
        for (i=0;i<NCOMMANDS;i++) {
            curcmd=&commands[i];
            if (sameas(word,curcmd->name)) {
                return(1);
            }
        }
    }
    return(0);
}

int cmdinject(void)
{
    int i;

    for (i=0;i<NINJCMDS;i++) {
        if (nextis(injcmds[i].name)) {
            return((*injcmds[i].rou)());
        }
    }
    return(0);
}

int injhelp(void)
{
    int i;

    if (!endofcmd()) {
        for (i=0;i<NINJCMDS;i++) {
            if (sameto(nxtcmd,injcmds[i].name)) {
                tellmsg(injcmds[i].help);
                return(1);
            }
        }
        tellmsg(NOFHLP);
        return(1);
    }
    tellmsg(SOPHLP);
    return(1);
}

int injwhois(void)
{
    if (endofcmd()) {
        return(0);
    }
    getname(nxtcmd,NULL);
    if (findchar(namebuf)) {
        if (isnpc(othplr)) {
            tellmsg(NOFNPC,othplr);
        } else {
            tellmsg(NISPLR,othplr,othusr);
        }
    } else if (finduser(nounbuf) && setother(othusn)) {
        tellmsg(NISUID,othusr,othplr);
    } else {
        tellmsg(NPUING,nounbuf);
    }
    return(1);
}

int finduser(char *name)
{
    othusn=0;
    othusp=user;
    for (;othusn<nterms;othusn++,othusp++) {
        othuap=uacoff(othusn);
        if (othusp->class<=3 || !sameto(name,(char *)othuap)) {
            continue;
        }
        return(1);
    }
    return(0);
}

int injrest(void)
{
    restorepts(sasplr,PTS_HIT,-1);
    restorepts(sasplr,PTS_MAGIC,-1);
    restorepts(sasplr,PTS_ENDUR,-1);
    cureall(sasplr);
    return(cmdrest());
}

int injinject(void)
{
    char *from;
    int who;

    from=nxtcmd;
    if (skipto(",")) {
        getname(from,nxtcmd);
        getword();
        if (morcnc()!=0) {
            if (findchar(namebuf)) {
                if (isplayer(othplr)) {
                    movmem(nxtcmd,input,strlen(nxtcmd)+1);
                    parsin();
                    who=usrnum;
                    pointself(othplr->chan);
                    queuecommand();
                    pointself(who);
                    tellmsg(INJCPL,nxtcmd);
                } else {
                    tellmsg(PISNPC);
                }
            } else {
                tellmsg(NPNING,nounbuf);
            }
            return(1);
        }
    }
    return(0);
}

int injfreeze(void)
{
    npcfrozen=abs(npcfrozen-1);
    return(1);
}

int injgoto(void)
{
    int z;
    int x;
    int y;

    if (nextisnum()) {
        x=getint();
        if (nextis(",")) {
            y=getint();
            z=sasplr->z;
            if (nextis(",")) {
                z=getint();
            }
            if (onmap(x,y,z)) {
                moveto(sasplr,0,x,y,z,1);
                return(1);
            }
        }
        return(0);
    }
    getname(nxtcmd,NULL);
    if (findchar(namebuf)) {
        moveto(sasplr,0,othplr->x,othplr->y,othplr->z,1);
    } else {
        tellmsg(NPNING,nounbuf);
    }
    return(1);
}

int injmake(void)
{
    int n;
    int points;
    int type;
    char *from;
    int hand;
    int stat;
    struct sasplr *plr;
    struct sasitem item;

    if (!endofcmd()) {
        from=nxtcmd;
        plr=sasplr;
        if (skipto(",")) {
            getname(from,NULL);
            getword();
            if (findchar(namebuf)) {
                plr=othplr;
                if (isnpc(plr)) {
                    tellmsg(PISNPC);
                    return(1);
                }
            }
        }
        if (!endofcmd()) {
            if ((stat=whichstat())>=0 && nextisnum()) {
                if ((points=getint())>=0 && points<=999) {
                    setstat(plr,stat,points,1);
                    return(1);
                }
            } else if (nextis("hit points") && nextisnum()) {
                if ((points=getint())>=0 && points<=999) {
                    setpts(plr,PTS_HIT,points,1);
                    return(1);
                }
            } else if (nextis("magic points") && nextisnum()) {
                if ((points=getint())>=0 && points<=999) {
                    setpts(plr,PTS_MAGIC,points,1);
                    return(1);
                }
            } else if (nextis("endurance") && nextisnum()) {
                if ((points=getint())>=0 && points<=999) {
                    setpts(plr,PTS_ENDUR,points,1);
                    return(1);
                }
            } else if (nextis("experience level") && nextisnum()) {
                if ((points=getint())>=0 && points<=999) {
                    plr->level=points;
                    return(1);
                }
            } else if (nextis("age")) {
                if ((points=whichage())>=0) {
                    plr->age=agelimits[points]-1L;
                    growolder(plr,1);
                    return(1);
                }
            } else {
                if ((n=getint())<=0) {
                    n=1;
                }
                if (nextis("gold")) {
                    plr->gold+=n;
                    return(1);
                } else {
                    getname(nxtcmd,NULL);
                    if ((type=find_item_type(namebuf,1))>0 ||
                            (type=find_item_type(namebuf,0))>0) {
                        makeitem(type,n,&item);
                        type=item.type;
                        if ((hand=freehand(plr))<0) {
                            if (plr==sasplr) {
                                tellmsg(HNSFUL);
                            }
                        } else if (n>items[type].maxqty) {
                            if (plr==sasplr) {
                                tellmsg(HLDONE,plural(type));
                            }
                        } else {
                            intohand(plr,hand,&item,n);
                            usrof(plr->chan)->lastitm=type;
                        }
                        return(1);
                    }
                }
            }
        }
    }
    return(0);
}

struct sashelp helptopics[NTOPICS] = {
  {"appraise",HLPAPR},
  {"buy",HLPBUY},
  {"commands",HLPCOM},
  {"death",HLPDEA},
  {"experience",HLPEXP},
  {"gold",HLPGOL},
  {"health",HLPHEA},
  {"hit points",HLPHIT},
  {"lockers",HLPLKR},
  {"magic",HLPMAG},
  {"magic points",HLPMGP},
  {"money",HLPGOL},
  {"monsters",HLPMON},
  {"npcs",HLPNPC},
  {"peddlers",HLPPED},
  {"prices",HLPPRI},
  {"repeat",HLPREP},
  {"rounds",HLPROU},
  {"sell",HLPSEL},
  {"shops",HLPSHP},
  {"endurance",HLPEND},
  {"talking",HLPTAL}
};
int hideicons[NHIDEICONS] = {1,22,23,26,24,2,3,30,31,32};

int injnoharm(void)
{
    sasplr->flags|=PLF_NOHARM;
    return(1);
}

int whichstat(void)
{
    int i;

    for (i=0;i<NSTATS;i++) {
        if (nextis(statnames[i])) {
            return(i);
        }
    }
    return(-1);
}

int whichage(void)
{
    int i;

    for (i=0;i<NAGES;i++) {
        if (nextis(agenames[i])) {
            return(i);
        }
    }
    return(-1);
}

int injreport(void)
{
    long days;

    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if (findchar(namebuf)) {
            tellmsg(REPORTPP,charname(othplr),othplr->x,othplr->y,othplr->z,
                    alignnames[othplr->align],othplr->level,expvalue(NULL,othplr),
                            getpts(othplr,PTS_HIT,0),getpts(othplr,PTS_HIT,1));
        } else {
            tellmsg(NPNING,nounbuf);
        }
    } else {
        days=1000L*roundtime/182L;
        tellmsg(REPORT,sasplr->x,sasplr->y,sasplr->z,nnpcs,maxnpcs,ntreasure,maxtreasure,
                days/100L,days%100L);
    }
    return(1);
}

int injsummon(void)
{
    int type;

    if (!endofcmd()) {
        if ((type=find_npc_type(nxtcmd,0))>0) {
            summon(type);
        }
        getname(nxtcmd,NULL);
        if (findchar(namebuf)) {
            if (isnpc(othplr)) {
                othplr->x=sasplr->x;
                othplr->y=sasplr->y;
                othplr->z=sasplr->z;
                othnpc->flags|=NPF_SUMMONED;
                if (isingang(othplr)) {
                    othnpc->flags|=NPF_LEFT;
                }
            } else {
                moveto(othplr,0,sasplr->x,sasplr->y,sasplr->z,1);
            }
        } else {
            tellmsg(NPNING,nounbuf);
        }
        return(1);
    }
    return(0);
}

int cmdhelp(void)
{
    int msg;
    int type;
    struct npctype *typ;

    if (!endofcmd()) {
        for (type=0;type<NTOPICS;type++) {
            if (sameto(nxtcmd,helptopics[type].name)) {
                tellmsg(helptopics[type].help);
                return(1);
            }
        }
        for (type=0;type<NCOMMANDS;type++) {
            if (sameto(nxtcmd,commands[type].name)) {
                tellmsg(commands[type].help);
                return(1);
            }
        }
        getname(nxtcmd,NULL);
        for (type=1;numitmt()>=type;type++) {
            if (typenamed(namebuf,type)) {
                if ((msg=items[type].help)>0) {
                    tellmsg(msg);
                } else {
                    tellmsg(NOFHLP);
                }
                return(1);
            }
        }
        type=0;
        typ=npctypes;
        for (;numnpct()>type;typ++) {
            if (samename(namebuf,typ->name)) {
                if ((msg=typ->help)>0) {
                    tellmsg(msg);
                } else {
                    tellmsg(NOFHLP);
                }
                return(1);
            }
            type++;
        }
        tellmsg(NOFHLP);
        return(1);
    }
    tellmsg(HLPGEN);
    return(1);
}

int cmdexit(void)
{
    if (endofcmd()) {
        if (isdead(sasplr)) {
            if (sasplr->dead>0) {
                tellmsg(NOXYET);
            } else {
                resurrect();
            }
        } else if (sasusr->fought>0) {
            tellmsg(NOXCMB);
        } else {
            sasusr->flags|=USF_LEAVE;
        }
        return(1);
    }
    return(0);
}

int resurrect(void)
{
    int stat;

    if (sasplr->flags&PLF_DELETE || sasplr->align==ALN_EVIL) {
        sasplr->flags|=PLF_DELETE;
        sasusr->flags|=USF_LEAVE;
        return(0);
    }
    for (stat=0;stat<NSTATS;stat++) {
        if (stat==STA_CON || rndint(1,100)<=25) {
            setstat(sasplr,stat,-1,0);
        }
        if (sasplr->stats[stat]<=5) {
            sasplr->flags|=PLF_DELETE;
            sasusr->flags|=USF_LEAVE;
            return(0);
        }
    }
    setpts(sasplr,PTS_HIT,percent(90,getpts(sasplr,PTS_HIT,1)),1);
    if (getpts(sasplr,PTS_HIT,1)<=0) {
        sasplr->flags|=PLF_DELETE;
        sasusr->flags|=USF_LEAVE;
        return(0);
    }
    setpts(sasplr,PTS_ENDUR,percent(90,getpts(sasplr,PTS_ENDUR,1)),1);
    setpts(sasplr,PTS_MAGIC,percent(90,getpts(sasplr,PTS_MAGIC,1)),1);
    sasplr->gold=sasplr->gold/2L;
    tellmsg(RUNBAS);
    revive(sasplr);
    switch (rndint(1,3)) {
    case 1:
        moveto(sasplr,0,55,33,0,1);
        return(1);
    case 2:
        moveto(sasplr,0,59,33,0,1);
        return(1);
    default:
        moveto(sasplr,0,62,32,0,1);
        return(1);
    }
}

void revive(struct sasplr *plr)
{
    restorepts(plr,PTS_HIT,-1);
    losepts(plr,PTS_HIT,getpts(plr,PTS_HIT,0)/2);
    restorepts(plr,PTS_ENDUR,-1);
    losepts(plr,PTS_ENDUR,-1);
    restorepts(plr,PTS_MAGIC,-1);
    losepts(plr,PTS_MAGIC,0);
    plr->flags&=~PLF_EMPTIED;
    cureall(plr);
    xprfmsg(RESRCT);
    sendto(plr);
}

int removecorpse(struct sasplr *plr,int whole)
{
    int n;
    int i;
    int index2;

    if ((index2=findcorpse(plr))>=0) {
        if (whole!=0) {
            taketreasure(index2,0);
        } else {
            trsptr->item.owner=0L;
        }
        return(1);
    }
    n=0;
    while (nplayers>n) {
        pointother(whois(n));
        for (i=0;i<=LEFTHAND;i++) {
            if (!iscorpse(othplr->hands[i].type) || othplr->hands[i].owner!=plr->id) {
                continue;
            }
            othplr->hands[i].owner=0L;
            return(1);
        }
        n++;
    }
    return(0);
}

int cmdredraw(void)
{
    if (endofcmd()) {
        redraw();
        return(1);
    }
    return(0);
}

int cmdclimb(void)
{
    int dir;
    int y;
    int x;

    if (!endofcmd()) {
        if (nextis("up") && endofcmd()) {
            for (dir=1;dir<=4;dir++) {
                x=sasplr->x+dirx[dir];
                y=sasplr->y+diry[dir];
                if (!hasflag(x,y,sasplr->z,CEL_CLIMB) || !geticon(0,x,y,sasplr->z+1)) {
                    continue;
                }
                if (canclimb()) {
                    moveto(sasplr,dir,x,y,sasplr->z+1,1);
                }
                return(1);
            }
            tellmsg(NOCLIM);
            return(1);
        }
        if (nextis("down") && endofcmd()) {
            x=sasplr->x;
            y=sasplr->y;
            if (hasflag(x,y,sasplr->z-1,CEL_CLIMB)) {
                for (dir=1;dir<=4;dir++) {
                    x=sasplr->x+dirx[dir];
                    y=sasplr->y+diry[dir];
                    if (geticon(0,x,y,sasplr->z) || !geticon(0,x,y,sasplr->z-1)) {
                        continue;
                    }
                    if (canclimb()) {
                        moveto(sasplr,dir,x,y,sasplr->z-1,1);
                    }
                    return(1);
                }
            }
            tellmsg(NOCLIM);
            return(1);
        }
    }
    return(0);
}

int canclimb(void)
{
    if (!handsempty(sasplr)) {
        tellmsg(NEEDBH);
        return(0);
    }
    if (burden(sasplr)>(sasplr->class==CLS_THIEF ? 2 : 1)) {
        tellmsg(HVYLOAD);
        return(0);
    }
    return(1);
}

int cmdcolor(void)
{
    if (nextis("off")) {
        if (endofcmd()) {
            sasusr->opts&=~OPT_COLOR;
            redraw();
            return(1);
        }
    } else if ((endofcmd() || nextis("on")) && endofcmd()) {
        sasusr->opts|=OPT_COLOR;
        redraw();
        return(1);
    }
    return(0);
}

int cmdverbose(void)
{
    if (nextis("off")) {
        if (endofcmd()) {
            sasusr->opts|=OPT_BRIEF;
            return(1);
        }
    } else if ((endofcmd() || nextis("on")) && endofcmd()) {
        sasusr->opts&=~OPT_BRIEF;
        return(1);
    }
    return(0);
}

int cmdwear(void)
{
    int type;
    int hand;
    int i;

    nextis("the");
    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))>=0) {
            type=sasplr->hands[hand].type;
            if (!(items[type].flags&ITF_BODY)) {
                if (items[type].flags&ITF_SUIT) {
                    if (items[type].kind==ITK_ROBE) {
                        wearitem(hand,&sasplr->robe);
                    } else {
                        wearitem(hand,&sasplr->armor);
                    }
                } else if (items[type].flags&ITF_HEAD) {
                    wearitem(hand,&sasplr->head);
                } else if (items[type].flags&ITF_NECK) {
                    wearitem(hand,&sasplr->neck);
                } else if (items[type].flags&ITF_FEET) {
                    wearitem(hand,&sasplr->feet);
                } else if (items[type].flags&ITF_SUIT) {
                    wearitem(hand,&sasplr->gloves);
                } else if (items[type].flags&ITF_RING) {
                    for (i=0;i<NRINGS;i++) {
                        if (sasplr->rings[i].type==0) {
                            wearitem(hand,&sasplr->rings[i]);
                            return(1);
                        }
                    }
                    tellmsg(TOMRGS);
                } else {
                    tellmsg(CNTWIT,anitem(type));
                }
            }
        } else {
            notfound(NOTHLD);
        }
        return(1);
    }
    return(0);
}

int wearitem(int hand,struct sasitem *place)
{
    if (place->type>0) {
        tellmsg(ALRWIT,anitem(place->type));
        return(0);
    }
    copyitem(&sasplr->hands[hand],place);
    place->qty=1;
    outofhand(sasplr,hand,1);
    return(1);
}

int talkto(void)
{
    char *text;
    char *from;
    struct sasplr *plr;

    if (sasusr->flags&USF_SPEAK) {
        unhide(sasplr);
        from=nxtcmd;
        if (skipto(",")) {
            getname(from,nxtcmd);
            getword();
            if (findseen(namebuf)) {
                plr=othplr;
                if (!endofcmd()) {
                    text=nxtcmd;
                    nxtcmd=cmdstart;
                    talk(0);
                    if (isnpc(plr)) {
                        hearcustomer(plr,text);
                    }
                    return(1);
                }
            }
            nxtcmd=from;
        }
    }
    return(0);
}

void talk(int chant)
{
    int shout;
    char *word;
    char *fmt;

    if (sasusr->flags&USF_SPEAK) {
        unhide(sasplr);
        shout=0;
        if (*nxtcmd=='/') {
            nxtcmd++;
            shout=1;
        }
        if (pfnlvl>=2) {
            notice(NOPRFN);
            stun(sasplr,3);
        } else if (morcnc()!=0) {
            if (chant!=0) {
                xprf("%s chants: ",achar(sasplr));
            } else if (shout!=0) {
                xprf("%s shouts: ",achar(sasplr));
            } else {
                xprf("%s says: ",achar(sasplr));
            }
            fmt=prfptr;
            xprf("\"");
            if (isunderwater(sasplr->x,sasplr->y,sasplr->z)) {
                while (*nxtcmd!=0) {
                    if (isalpha(*nxtcmd)) {
                        word=getword();
                        if (rndint(1,100)<=50) {
                            if (rndint(1,100)<=50) {
                                xprf("gurgle");
                                continue;
                            }
                            xprf("glug");
                            continue;
                        }
                        xprf(word);
                        continue;
                    }
                    xprf("%c",*nxtcmd++);
                }
            } else {
                xprf(nxtcmd);
            }
            xprf("\"");
            if (shout!=0) {
                uptext(fmt);
            }
            word=spr2(fmt);
            xprf("\r");
            tellroom(sasplr);
            hearvoice(sasplr,word,shout);
        }
    }
}

int cmdhide(void)
{
    int n;

    if (hidingplace()) {
        n=0;
        if (sasplr->class==CLS_THIEF) {
            if (rndint(1,100)<=max(0,(sasplr->level<<2)+20) && dice(2,6)>2) {
                n=1;
            }
        } else if (dice(2,6)==12) {
            n=1;
        }
        if (n!=0) {
            sasplr->flags|=PLF_HIDDEN;
            tellmsg(HISHAD);
        } else {
            tellmsg(UNSHID);
        }
    }
    return(1);
}

void unhide(struct sasplr *plr)
{
    if (plr->flags&PLF_HIDDEN) {
        plr->flags&=~PLF_HIDDEN;
        xprfmsg(NOLHID);
        sendto(plr);
    }
}

int hidingplace(void)
{
    int i;
    int x;
    int y;
    int icon;

    icon=standson(sasplr);
    for (i=0;i<NHIDEICONS;i++) {
        if (hideicons[i]==icon || findicon(sasplr,hideicons[i],&x,&y)) {
            return(1);
        }
    }
    tellmsg(NOPHID);
    return(0);
}

int cmdlook(void)
{
    int dir;
    int ground;
    int x;
    int y;
    int hand;
    char *from;

    if (hasflag(sasplr->x,sasplr->y,sasplr->z,CEL_DARK)) {
        tellmsg(CDRKNS);
        return(1);
    }
    if (endofcmd()) {
        describeground(sasplr->x,sasplr->y,sasplr->z);
        return(1);
    }
    if ((dir=getdir())>0) {
        if (!endofcmd()) {
            return(0);
        }
        x=sasplr->x+dirx[dir];
        y=sasplr->y+diry[dir];
        if (hasflag(x,y,sasplr->z,CEL_DARK)) {
            tellmsg(CDRKNS);
            return(1);
        }
        switch (dir) {
        case DIR_UP:
            if (outdoors(sasplr)) {
                describesky(sasplr,1);
            } else {
                xprfmsg(NOCSKY);
            }
            sendto(sasplr);
            break;
        case DIR_DOWN:
            describeground(sasplr->x,sasplr->y,sasplr->z);
            break;
        default:
            sasplr->facing=turnto(sasplr,dir);
            if (firsttreasure(x,y,sasplr->z,0)>=0) {
                describeground(x,y,sasplr->z);
            }
            break;
        }
        return(1);
    }
    if (nextis("around")) {
        if (!endofcmd()) {
            return(0);
        }
        lookaround();
        return(1);
    }
    if (nextis("at")) {
        nextis("the");
        if (endofcmd()) {
            return(0);
        }
        ground=0;
        from=nxtcmd;
        getname(nxtcmd,NULL);
        if (skipto("on")) {
            getname(from,nxtcmd);
            getword();
            nextis("the");
            if (nextis("ground")) {
                ground=1;
            } else {
                return(0);
            }
        }
        if (ground==0) {
            if ((hand=findinhands(sasplr,namebuf))>=0) {
                lookinhand(hand);
                return(1);
            }
            if (findseen(namebuf)) {
                xprfmsg(LOOKUOVR,achar(sasplr));
                sendto(othplr);
                describechar(othplr);
                return(1);
            }
        }
        if (findonground(sasplr->x,sasplr->y,sasplr->z,namebuf)>=0) {
            describeitem(&trsptr->item);
            return(1);
        }
        lookaround();
        return(1);
    }
    if (nextis("in") || nextis("into") || nextis("inside")) {
        if (nextis("right")) {
            lookinhand(0);
            return(1);
        }
        if (nextis("left")) {
            lookinhand(1);
            return(1);
        }
        if (!nextis("sack")) {
            return(0);
        }
        lookinsack();
        return(1);
    }
    if (nextis("on")) {
        nextis("the");
        if (nextis("counter")) {
            if (!findcounter(sasplr,&x,&y)) {
                tellmsg(NIFCTR);
                return(1);
            }
            describeground(x,y,sasplr->z);
            return(1);
        } else if (nextis("altar")) {
            if (!findaltar(sasplr,&x,&y)) {
                tellmsg(NIFALT);
                return(1);
            }
            describeground(x,y,sasplr->z);
            return(1);
        }
    }
    return(0);
}

void describechar(struct sasplr *plr)
{
    int type;
    char *who;
    char *s;
    int msg;

    if (isnpc(plr) && (msg=othnpc->type->descr)>0) {
        xprfmsg(SEEPFX);
        xprfmsg(msg);
    } else if (plr->race<1) {
        xprfmsg(SEEPFX);
        xprf("%s.",achar(plr));
    } else {
        xprf("%s is %s %s %s, of %s descent.",thechar(plr),article(agenames[agegroup(plr)]),
                sexnames[plr->sex],title(plr),racename(plr,1,0));
    }
    s=spr2(heshe(plr));
    *s=toupper(*s);
    if (plr->armor.type>0 || plr->robe.type>0 || plr->race>=1) {
        xprf("  %s is wearing ",s);
        describeclothes(plr);
        xprf(handsempty(plr) ? "." : ", and ");
    }
    if (!handsempty(plr)) {
        if (plr->armor.type==0) {
            xprf("  %s ",s);
        }
        xprf("is carrying ");
        if ((type=plr->hands[0].type)>0) {
            if (plr->hands[0].qty>1) {
                xprf(plural(type));
            } else {
                xprf(anitem(type));
            }
        }
        if ((type=plr->hands[1].type)>0) {
            if (plr->hands[0].type>0) {
                xprf(" and ");
            }
            if (plr->hands[1].qty>1) {
                xprf(plural(type));
            } else {
                xprf(anitem(type));
            }
        }
        xprf(".");
    }
    xprf("\r");
    who=thechar(plr);
    *who=toupper(*who);
    xprf("%s is %s.\r",who,healthnames[healthlevel(plr)]);
    describeaura(plr);
    sendto(sasplr);
}

void describeaura(struct sasplr *plr)
{
    char *who;

    who=thechar(plr);
    *who=toupper(*who);
    if (spellon(plr,SPL_AURASHIELD)) {
        xprfmsg(SHOAUR,who,"red");
    } else if (spellon(plr,SPL_HOLYAURA)) {
        xprfmsg(SHOAUR,who,"white");
    }
}

void describeclothes(struct sasplr *plr)
{
    int type;

    if ((type=plr->robe.type)>0) {
        itemdescr(type);
        if ((type=plr->armor.type)>0) {
            xprf(" over ");
            itemdescr(type);
        }
    } else if ((type=plr->armor.type)>0) {
        itemdescr(type);
    } else {
        xprf("a loin cloth");
    }
}

void lookinhand(int hand)
{
    int type;
    int qty;

    if ((type=sasplr->hands[hand].type)>0) {
        if ((qty=sasplr->hands[hand].qty)>1) {
            tellmsg(QTYINH,qty,plural(type));
        } else {
            describeitem(&sasplr->hands[hand]);
        }
    } else {
        tellmsg(HANDMT);
    }
}

void lookinsack(void)
{
    struct sasitem item[20];

    movmem((char *)&sasplr->sack[0].type,(char *)&item[0].type,NSACK*sizeof(struct sasitem));
    if (!listitems(1,item,20,"In your sack you have",NULL)) {
        xprfmsg(SACKMT);
    }
    sendto(sasplr);
}

void lookaround(void)
{
    int col;
    int x;
    int row;
    int icon;
    int y;
    int dir;
    int here;
    int found;
    int prevlen;
    int len;
    int i;

    found=0;
    prevlen=0;
    here=describeicon(standson(sasplr));
    for (row=1;row<=9;row++) {
        for (col=1;col<=9;col++) {
            x=col+sasplr->x-5;
            y=row+sasplr->y-5;
            if ((icon=geticon(0,x,y,sasplr->z))>0 && cellflags&CEL_SCENERY &&
                    cansquare(sasplr,x,y,sasplr->z,sasplr->plane) &&
                            (dir=whichway(sasplr,x,y))>0) {
                readlegend(icon);
                if (here>0 || found>0) {
                    xprf("  ");
                }
                xprf("To the %s you see ",dirnames[dir]);
                for (i=0;i<3;i++) {
                    if ((len=strlen(legend->afar[i]))>0) {
                        if (i>0) {
                            if (prevlen>0) {
                                xprf("\n");
                            } else {
                                xprf("\r");
                            }
                        }
                        xprf(legend->afar[i]);
                        found=1;
                    }
                    prevlen=len;
                }
            }
        }
    }
    if (here>0 || found>0) {
        xprf("  ");
    }
    describeground(sasplr->x,sasplr->y,sasplr->z);
    if (outdoors(sasplr)) {
        describesky(sasplr,0);
    }
}

int cmdsearch(void)
{
    int dir;
    int y;
    int x;

    if (!endofcmd()) {
        if ((dir=getdir())>=1 && dir<=4) {
            sasplr->facing=turnto(sasplr,dir);
            x=sasplr->x+dirx[dir];
            y=sasplr->y+diry[dir];
            if (geticon(0,x,y,sasplr->z)==ICO_SECRETDOOR) {
                puticon(x,y,sasplr->z,ICO_SECRETOPEN);
                leaveopen(x,y,sasplr->z,56);
            }
            return(1);
        }
        if (hasflag(sasplr->x,sasplr->y,sasplr->z,CEL_DARK)) {
            tellmsg(TOODRK);
            return(1);
        }
        getname(nxtcmd,NULL);
        if (findonground(sasplr->x,sasplr->y,sasplr->z,namebuf)>=0) {
            if (trsptr->item.type!=ITM_CORPSE) {
                return(1);
            }
            if (!findbyid(trsptr->item.owner)) {
                return(1);
            } else {
                scatter(othplr);
                describeground(sasplr->x,sasplr->y,sasplr->z);
            }
        } else {
            notfound(NONHRE);
        }
        return(1);
    }
    return(0);
}

int cmdswap(void)
{
    struct sasitem to;

    if (!handsempty(sasplr)) {
        moveitem(sasplr->hands,&to);
        moveitem(&sasplr->hands[1],sasplr->hands);
        moveitem(&to,&sasplr->hands[1]);
        drawhand(sasplr,0);
        drawhand(sasplr,1);
    }
    return(1);
}

int cmdswim(void)
{
    int dir;

    if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
        if (!endofcmd()) {
            if ((dir=getdir())>0 && endofcmd()) {
                swim(dir);
                return(1);
            }
            return(0);
        }
        swim(0);
        return(1);
    }
    tellmsg(SWIMWH);
    return(1);
}

int cmddive(void)
{
    if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
        swim(DIR_DOWN);
        return(1);
    }
    return(0);
}

int cmddrag(void)
{
    int moved;
    char *from;
    int index;
    long weight;
    struct sasitem *item;

    nextis("the");
    from=nxtcmd;
    if (!skiptodir()) {
        return(0);
    }
    getname(from,nxtcmd);
    if ((index=findonground(sasplr->x,sasplr->y,sasplr->z,namebuf))>=0) {
        if (!handsempty(sasplr)) {
            tellmsg(NEEDBH);
            return(1);
        }
        moved=1;
        item=sasplr->hands;
        copyitem(&trsptr->item,item);
        item->qty=1;
        weight=itemweight(item);
        if (10L*maxload(sasplr)<weight) {
            tellmsg(TOOHVD);
        } else if (go(1)) {
            taketreasure(index,1);
            dropat(sasplr,sasplr->x,sasplr->y,sasplr->z,item,1);
        } else {
            moved=0;
        }
        clearitem(item);
        return(moved);
    }
    notfound(NONHRE);
    return(1);
}

int findtarget(int ranged)
{
    sasplr->flags&=~PLF_NOHARM;
    getname(nxtcmd,NULL);
    if (ranged!=0) {
        if (findseen(namebuf)) {
            if (clearline(sasplr->x,sasplr->y,othplr->x,othplr->y,sasplr->z,CEL_OPAQUE)) {
                return(1);
            }
            tellmsg(NOCSHT);
            return(0);
        }
        tellmsg(NONHRE);
        return(0);
    } else {
        if (findbeside(namebuf)) {
            return(1);
        }
        if (findseen(namebuf)) {
            tellmsg(TOOFAR);
            return(0);
        }
        tellmsg(NONHRE);
        return(0);
    }
}

int cmdattack(void)
{
    int type;
    int hand;

    if (!endofcmd()) {
        if (findtarget(0)) {
            if ((type=weaponof(sasplr,&hand))>0 &&
                    !(weapons[items[type].sub].flags&WPF_NOSTRIKE)) {
                if (weapons[items[type].sub].flags&WPF_TWOHAND && handsfull(sasplr)) {
                    tellmsg(US2HND,shortname(sasplr->hands[hand].type));
                } else {
                    strikeweapon(othplr,hand);
                }
            } else if (handsfull(sasplr)) {
                tellmsg(HNSFUL);
            } else {
                strikehands(othplr);
            }
        }
        return(1);
    }
    return(0);
}

void strikeweapon(struct sasplr *plr,int hand)
{
    int n;
    int weapon;
    int result;
    char *who;
    char *whom;
    char *harm;

    n=0;
    who=thechar(sasplr);
    whom=thechar(plr);
    weapon=sasplr->hands[hand].type;
    switch (result=tohit(plr,weapon)) {
    case RES_HIT:
    case RES_DOUBLE:
        n=weapons[items[weapon].sub].ndice*weapons[items[weapon].sub].sides+
                weapons[items[weapon].sub].plus;
        n=damage(plr,n,result);
    case RES_ARMOR:
        harm=n!=0 ? harmnames[harmlevel(plr,n)] : "no";
        xprfmsg(WPNHITO,who,whom,anitem(weapon));
        tellroom2(sasplr,plr);
        xprfmsg(WPNHITP,who,anitem(weapon));
        sendto(plr);
        tellmsg(WPNHIT,harm);
        injure(plr,n,result);
        break;
    case RES_NOEFFECT:
        tellmsg(WPNNEF,whom);
        break;
    case RES_AURA:
        xprfmsg(WPNBBMO,who,whom,anitem(weapon));
        tellroom2(sasplr,plr);
        xprfmsg(WPNBBMP,who,anitem(weapon));
        sendto(plr);
        tellmsg(WPNBBM,whom);
        break;
    case RES_DODGED:
        xprfmsg(WPNBBDO,who,whom,anitem(weapon),whom);
        tellroom2(sasplr,plr);
        xprfmsg(WPNBBDP,who,anitem(weapon));
        sendto(plr);
        tellmsg(DODGED,whom);
        break;
    case RES_SHIELD:
        xprfmsg(WPNBBSO,who,whom,anitem(weapon),whom);
        tellroom2(sasplr,plr);
        xprfmsg(WPNBBSP,who,anitem(weapon));
        sendto(plr);
        tellmsg(WPNBBS,whom);
        break;
    case RES_PARRIED:
        n=weaponof(plr,NULL);
        xprfmsg(WPNBBWO,who,whom,anitem(weapon),whom,shortname(n));
        tellroom2(sasplr,plr);
        xprfmsg(WPNBBWP,who,anitem(weapon),shortname(n));
        sendto(plr);
        tellmsg(WPNBBW,whom,shortname(n));
        break;
    default:
        if (!fumble(hand)) {
            xprfmsg(WPNMISO,who,whom,anitem(weapon));
            tellroom2(sasplr,plr);
            xprfmsg(WPNMISP,who,anitem(weapon));
            sendto(plr);
            tellmsg(MISSED);
        }
        break;
    }
}

int fumble(int hand)
{
    int type;

    if (dice(2,6)!=2) {
        if (rndint(1,100)>max(0,20-(sasplr->level<<1))) {
            return(0);
        }
    }
    type=sasplr->hands[hand].type;
    if (isbow(type) && rndint(1,100)<=75) {
        hand=otherhand(hand);
        type=sasplr->hands[hand].type;
    }
    if (dropat(sasplr,sasplr->x,sasplr->y,sasplr->z,&sasplr->hands[hand],0)) {
        xprfmsg(OFUMBLED,thechar(sasplr),hisher(sasplr),shortname(type));
        tellroom(sasplr);
        tellmsg(UFUMBLED,shortname(type));
        outofhand(sasplr,hand,0);
        if (isnpc(sasplr)) {
            othnpc->threw=type;
        }
        return(1);
    }
    return(0);
}

void strikehands(struct sasplr *plr)
{
    int result;
    int points;
    char *who;
    char *whom;
    char *harm;

    points=0;
    who=thechar(sasplr);
    whom=thechar(plr);
    switch (result=tohit(plr,0)) {
    case RES_HIT:
    case RES_DOUBLE:
        points=dice((getstat(sasplr,STA_STR)+24)/25<1 ? 1 : (getstat(sasplr,STA_STR)+24)/25,3);
        points=damage(plr,points,result);
    case RES_ARMOR:
        harm=points!=0 ? harmnames[harmlevel(plr,points)] : "no";
        xprfmsg(H2HHITO,who,whom);
        tellroom2(sasplr,plr);
        xprfmsg(H2HHITP,who);
        sendto(plr);
        tellmsg(H2HHIT,harm);
        injure(plr,points,result);
        break;
    case RES_NOEFFECT:
        tellmsg(H2HNEF,whom);
        break;
    case RES_AURA:
        xprfmsg(H2HBBMO,who,whom);
        tellroom2(sasplr,plr);
        xprfmsg(H2HBBMP,who);
        sendto(plr);
        tellmsg(H2HBBM,whom);
        break;
    case RES_SHIELD:
        xprfmsg(H2HBBSO,who,whom,whom);
        tellroom2(sasplr,plr);
        xprfmsg(H2HBBSP,who);
        sendto(plr);
        tellmsg(H2HBBS,whom);
        break;
    case RES_DODGED:
        xprfmsg(H2HBBDO,who,whom,whom);
        tellroom2(sasplr,plr);
        xprfmsg(H2HBBDP,who);
        sendto(plr);
        tellmsg(H2HBBD,whom);
        break;
    default:
        xprfmsg(H2HMISO,who,whom);
        tellroom2(sasplr,plr);
        xprfmsg(H2HMISP,who);
        sendto(plr);
        tellmsg(H2HMIS);
        break;
    }
}

int tohit(struct sasplr *plr,int weapon)
{
    int odds;
    int type;
    int parry;
    int rank;
    int bonus;

    provoke(sasplr,plr);
    if (dice(2,6)==2) {
        return(RES_MISSED);
    }
    if (spellon(plr,SPL_AURASHIELD)) {
        return(RES_AURA);
    }
    odds=0;
    if (weapon<0) {
        if (standson(plr)==ICO_BEHINDCTR) {
            return(RES_MISSED);
        }
        odds=1;
        weapon=-weapon;
    }
    bonus=enchantment(sasplr,BON_TOHIT);
    rank=max(0,plr->level-sasplr->level);
    rank=(rank+4)/5;
    parry=weaponof(plr,NULL);
    if (!ishelpless(plr)) {
        if (plr->race>=1 && chance(getstat(plr,STA_DEX)-bonus)) {
            return(RES_DODGED);
        }
        if ((type=shieldof(plr,NULL))>0) {
            odds=armors[items[type].sub].prot;
            odds+=rank;
            if (chance(odds-bonus)) {
                return(RES_SHIELD);
            }
        } else if (weapon!=0 && parry!=0 && odds==0) {
            odds=rank;
            switch (items[parry].size) {
            case 4:
            case 5:
                odds+=25;
                break;
            case 3:
                odds+=15;
                break;
            case 2:
                odds+=5;
                break;
            }
            if (chance(odds-bonus)) {
                return(RES_PARRIED);
            }
        }
    }
    odds=protection(plr);
    odds-=(getstat(sasplr,STA_STR)-20)/5;
    if (chance(odds-bonus)) {
        return(RES_ARMOR);
    }
    if (isnpc(plr) && othnpc->type->magic>0) {
        if (weapon==0 || weapons[items[weapon].sub].plus<othnpc->type->magic) {
            return(RES_NOEFFECT);
        }
    }
    if (dice(2,6)==12) {
        return(RES_DOUBLE);
    }
    return(RES_HIT);
}

int damage(struct sasplr *plr,int points,int result)
{
    points+=enchantment(sasplr,BON_DAMAGE);
    if (result==RES_DOUBLE) {
        points*=2;
    }
    if (armorof(plr)) {
        points-=(int)((protection(plr)*(long)points+50L)/100L);
    }
    if (points<0) {
        return(0);
    }
    return(points);
}

void injure(struct sasplr *plr,int points,int result)
{
    long n;

    if (points!=0) {
        losepts(plr,PTS_HIT,points);
        n=expvalue(sasplr,plr);
        if (checkslain(plr)) {
            gainexp(sasplr,n);
        } else if (result==8 && dice(2,6)==12) {
            stun(plr,rndint(2,5));
        } else {
            tellmsg(ATKINJ,thechar(plr),healthnames[healthlevel(plr)]);
        }
    }
}

int checkslain(struct sasplr *plr)
{
    if (getpts(plr,PTS_HIT,0)<=0) {
        tellmsg(PSLAIN,thechar(plr));
        if (sasplr->race<1) {
            xprfmsg(PKILLD,thechar(plr));
            tellroom2(sasplr,plr);
            kill(plr,CND_DEAD,UKILLD);
        } else {
            xprfmsg(PSLAIN,thechar(plr));
            tellroom2(sasplr,plr);
            kill(plr,CND_DEAD,USLAIN);
        }
        if (isplayer(sasplr) && plr->align==ALN_GOOD) {
            sasplr->murders++;
            if (sasplr->align==ALN_GOOD) {
                sasplr->align=ALN_NEUTRAL;
                tellmsg(CHGALI);
            } else if (sasplr->murders>=3 && sasplr->align==ALN_NEUTRAL) {
                sasplr->align=ALN_EVIL;
                tellmsg(CHGALI);
            }
        }
        return(1);
    }
    return(0);
}

int protection(struct sasplr *plr)
{
    int type;
    int n;

    n=0;
    if ((type=plr->robe.type)>0 && isarmor(type)) {
        n+=armors[items[type].sub].prot;
    }
    if ((type=plr->armor.type)>0 && isarmor(type)) {
        n+=armors[items[type].sub].prot;
    }
    if (n==0 && plr->race<1) {
        n=npcof(plr)->type->prot;
    }
    n+=enchantment(plr,BON_PROT);
    return(n);
}

int cmdread(void)
{
    int page;
    int hand;
    int pages;
    struct sasitem *item;

    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))>=0) {
            item=&sasplr->hands[hand];
            if (isbook(item->type)) {
                if (handsfull(sasplr)) {
                    tellmsg(NEEDFH);
                } else if (!isowner(item)) {
                    tellmsg(NOPNBOOK);
                } else {
                    if (!(item->flags&ITF_OPEN)) {
                        sasusr->page=0;
                    }
                    item->flags|=ITF_OPEN;
                    pages=numpages(item->type);
                    page=1;
                    if (sasusr->page>0 && sasusr->page<=pages) {
                        page=sasusr->page;
                    }
                    showpageof(item->type,page);
                }
            } else if (items[item->type].kind==ITK_SCROLL) {
                readscroll(item);
            } else {
                tellmsg(CANTDO);
            }
        } else {
            notfound(NOTHLD);
        }
        return(1);
    }
    return(0);
}

void readscroll(struct sasitem *item)
{
    int spell;

    if (item->type==ITM_SCROLL) {
        spell=item->spell;
        if ((spell=spell-1)>=0) {
            if (mayknow(spell)) {
                describespell(SCRL00,spell);
            } else {
                tellmsg(UNABRD);
            }
        } else {
            tellmsg(CANTRD);
        }
    }
}

void showpageof(int type,int page)
{
    if (page==1 || books[items[type].sub].last>0) {
        tellmsg(page+books[items[type].sub].first-1);
    } else {
        describespell(BOOK0002,spellonpage(page));
    }
    sasusr->page=page;
}

int numpages(int type)
{
    if (isbook(type)) {
        if (type==ITM_SPELLBOOK) {
            return(numlearned(sasplr)+1);
        }
        if (books[items[type].sub].last>0) {
            return(books[items[type].sub].last-books[items[type].sub].first+1);
        }
    }
    return(0);
}

int cmdturn(void)
{
    int type;
    int page;
    int i;
    int pages;

    if (!endofcmd() && (i=handholding(sasplr,sasusr->lastitm))>=0) {
        type=sasusr->lastitm;
        if (isbook(type)) {
            if (!(sasplr->hands[i].flags&ITF_OPEN)) {
                tellmsg(OPNFST,shortname(type));
                return(1);
            }
            pages=numpages(type);
            if (handsfull(sasplr)) {
                tellmsg(NEEDFH);
                return(1);
            }
            if (nextis("to page") && !endofcmd()) {
                if ((page=getint())>0 && endofcmd()) {
                    if (page>pages) {
                        tellmsg(NOPAGE,page);
                    } else {
                        showpageof(type,page);
                    }
                    return(1);
                }
            } else if (nextis("page") && endofcmd()) {
                if ((page=sasusr->page+1)>pages) {
                    tellmsg(NOMPGS);
                } else {
                    showpageof(type,page);
                }
                return(1);
            }
        }
    }
    return(0);
}

int cmdbelt(void)
{
    int i;
    int type;
    int hand;
    int j;

    nextis("a");
    nextis("an");
    nextis("the");
    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))>=0) {
            type=sasplr->hands[hand].type;
            if (isweapon(type) || items[type].flags&ITF_ARROW) {
                if (type==ITM_ARROW && (j=arrowsonbelt(sasplr->hands+hand))>=0) {
                    sasplr->belt[j].qty+=sasplr->hands[hand].qty;
                    outofhand(sasplr,hand,0);
                    return(1);
                }
                for (i=0;i<NBELT;i++) {
                    if (!sasplr->belt[i].type) {
                        copyitem(sasplr->hands+hand,sasplr->belt+i);
                        outofhand(sasplr,hand,0);
                        return(1);
                    }
                }
                tellmsg(BLTFUL);
                return(1);
            } else {
                tellmsg(CNTBLT,anitem(type));
                return(1);
            }
        } else {
            notfound(NOTHLD);
            return(1);
        }
        return(1);
    }
    return(0);
}

int arrowsonbelt(struct sasitem *item)
{
    int i;

    for (i=0;i<NBELT;i++) {
        if (stackable(item,&sasplr->belt[i])) {
            return(i);
        }
    }
    return(-1);
}

int cmddraw(void)
{
    int place;
    int hand;

    nextis("a");
    nextis("an");
    nextis("the");
    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        parsenoun(namebuf);
        for (place=0;place<NBELT;place++) {
            if (itemnamed(nounbuf,&sasplr->belt[place])) {
                if ((hand=freehand(sasplr))<0) {
                    tellmsg(HNSFUL);
                } else {
                    drawfrombelt(hand,place);
                }
                return(1);
            }
        }
        tellmsg(NONBLT);
        return(1);
    }
    return(0);
}

void drawfrombelt(int hand,int place)
{
    intohand(sasplr,hand,&sasplr->belt[place],1);
    if (--sasplr->belt[place].qty<=0) {
        clearitem(&sasplr->belt[place]);
    }
}

int cmdshoot(void)
{
    int hand;

    if (!endofcmd()) {
        if (findtarget(1)) {
            if (bowof(sasplr,&hand)) {
                if (sasplr->flags&PLF_NOCKED) {
                    shootat(othplr,hand);
                } else {
                    tellmsg(NKBFST);
                }
            } else {
                tellmsg(NSHTWP);
            }
        }
        return(1);
    }
    return(0);
}

void shootat(struct sasplr *plr,int hand)
{
    int points;
    int type;
    char *who;
    char *whom;
    char *harm;
    int result;
    int fumbled;

    points=0;
    fumbled=0;
    who=thechar(sasplr);
    whom=thechar(plr);
    type=sasplr->hands[hand].type;
    switch (result=tohit(plr,-type)) {
    case RES_HIT:
    case RES_DOUBLE:
        points=weapons[items[type].sub].ndice*weapons[items[type].sub].sides+
                weapons[items[type].sub].plus;
        points=damage(plr,points,result);
    case RES_ARMOR:
        harm=points!=0 ? harmnames[harmlevel(plr,points)] : "no";
        xprfmsg(BOWHITO,whom,who,singular(type));
        tellroom2(sasplr,plr);
        xprfmsg(BOWHITP,who,singular(type));
        sendto(plr);
        tellmsg(BOWHIT,harm);
        injure(plr,points,result);
        break;
    case RES_NOEFFECT:
        tellmsg(WPNNEF,whom);
        break;
    case RES_AURA:
        xprfmsg(BOWBBMO,who,whom,anitem(type));
        tellroom2(sasplr,plr);
        xprfmsg(BOWBBMP,who,anitem(type));
        sendto(plr);
        tellmsg(BOWBBM,whom);
        break;
    case RES_SHIELD:
        xprfmsg(BOWBBSO,who,whom,anitem(type),whom);
        tellroom2(sasplr,plr);
        xprfmsg(BOWBBSP,who,anitem(type));
        sendto(plr);
        tellmsg(BOWBBS,whom);
        break;
    case RES_DODGED:
        xprfmsg(BOWBBDO,who,whom,anitem(type),whom);
        tellroom2(sasplr,plr);
        xprfmsg(BOWBBDP,who,anitem(type));
        sendto(plr);
        tellmsg(BOWBBD,whom);
        break;
    default:
        if (fumble(hand)) {
            fumbled=1;
            break;
        }
        xprfmsg(BOWMISO,who,whom,anitem(type));
        tellroom2(sasplr,plr);
        xprfmsg(BOWMISP,who,anitem(type));
        sendto(plr);
        tellmsg(BOWMIS);
        break;
    }
    if (fumbled==0) {
        outofhand(sasplr,otherhand(hand),0);
    }
}

int cmdshow(void)
{
    int type;
    struct sasitem item[20];

    if (!endofcmd()) {
        if (nextis("stats")) {
            tellmsg(STATS,sasplr,racename(sasplr,0,1),classname(sasplr,1),sasplr->level,
                    title(sasplr),alignnames[sasplr->align],agenames[agegroup(sasplr)],
                    getpts(sasplr,PTS_MAGIC,0),getpts(sasplr,PTS_MAGIC,1),
                    getpts(sasplr,PTS_HIT,0),getpts(sasplr,PTS_HIT,1),
                    getpts(sasplr,PTS_ENDUR,0),getpts(sasplr,PTS_ENDUR,1),
                    harmnames[burden(sasplr)],curload(sasplr),
                    getstat(sasplr,STA_STR),getstat(sasplr,STA_DEX),getstat(sasplr,STA_INT),
                    getstat(sasplr,STA_PER),getstat(sasplr,STA_CON),getstat(sasplr,STA_LUCK),
                    getstat(sasplr,STA_SPEED));
            return(1);
        }
        if (nextis("belt")) {
            movmem((char *)&sasplr->belt[0].type,(char *)&item[0].type,
                    NBELT*sizeof(struct sasitem));
            if (!listitems(1,item,6,"On your belt you have",NULL)) {
                xprfmsg(BELTMT);
            }
            sendto(sasplr);
            return(1);
        }
        if (nextis("locker")) {
            movmem((char *)&sasusr->locker[0].type,(char *)&item[0].type,
                    NLOCKER*sizeof(struct sasitem));
            if (!listitems(1,item,20,"In your locker you have",NULL) && sasusr->lkrgold==0L) {
                xprfmsg(LCKRMT);
            }
            if (sasusr->lkrgold>0L) {
                xprfmsg(GOLDLK,goldpieces(sasusr->lkrgold));
            }
            sendto(sasplr);
            return(1);
        }
        if (nextis("health")) {
            showhealth(sasplr);
            return(1);
        }
        if (nextis("armor")) {
            xprf("You are wearing ");
            describeclothes(sasplr);
            xprf(".");
            if ((type=sasplr->head.type)>0) {
                xprf("  On your head you are wearing ");
                itemdescr(type);
                xprf(".");
            }
            if ((type=sasplr->feet.type)>0) {
                xprf("  On your feet you are wearing ");
                itemdescr(type);
                xprf(".");
            }
            if ((type=sasplr->gloves.type)>0) {
                xprf("  On your hands you are wearing ");
                itemdescr(type);
                xprf(".");
            }
            sendto(sasplr);
            return(1);
        }
    }
    return(0);
}

void showhealth(struct sasplr *plr)
{
    int i;
    int cond;

    if (hasconds(plr)) {
        xprfmsg(CNDSTS);
        if (healthlevel(plr)>0) {
            xprfmsg(CNDTYP,healthnames[healthlevel(plr)]);
        }
        for (i=0;i<NCONDS;i++) {
            if ((cond=plr->conds[i].cond)<=0) {
                continue;
            }
            xprfmsg(CNDTYP,condnames[cond]);
        }
        sendto(sasplr);
    } else {
        tellmsg(INJSTS,healthnames[healthlevel(sasplr)]);
    }
}

int cmdsteal(void)
{
    return(1);
}

int cmdget(void)
{
    int index;
    int x;
    int y;
    char *from;
    long gold;

    if (nextis("off")) {
        return(cmdremove());
    }
    if (!getquantity()) {
        return(0);
    }
    from=nxtcmd;
    if (skipto("from")) {
        getname(from,nxtcmd);
        getword();
        nextis("the");
        if (nextis("sack")) {
            if (findinsack(sasplr,namebuf)>=0) {
                if (cantake(sackptr)) {
                    intohand(sasplr,freehand(sasplr),sackptr,sasusr->qty);
                    if (sasusr->qty==sackptr->qty) {
                        clearitem(sackptr);
                    } else {
                        sackptr->qty-=sasusr->qty;
                    }
                }
            } else {
                tellmsg(NINSAC);
            }
            return(1);
        }
        if (nextis("locker")) {
            if (standson(sasplr)!=ICO_LOCKERS) {
                tellmsg(NBYLKR);
            } else if (sameas("gold",namebuf)) {
                gold=sasusr->lkrgold;
                if (sasusr->flags&USF_COUNTED) {
                    gold=sasusr->qty;
                }
                if (sasusr->lkrgold<gold) {
                    tellmsg(NTMGIL);
                } else {
                    sasusr->lkrgold-=gold;
                    sasplr->gold+=gold;
                }
            } else if (findinlocker(namebuf)>=0) {
                if (cantake(lkrptr)) {
                    intohand(sasplr,freehand(sasplr),lkrptr,sasusr->qty);
                    if (sasusr->qty==lkrptr->qty) {
                        clearitem(lkrptr);
                    } else {
                        lkrptr->qty-=sasusr->qty;
                    }
                }
            } else {
                tellmsg(NINLKR);
            }
            return(1);
        }
        if (nextis("counter")) {
            if (!findcounter(sasplr,&x,&y)) {
                tellmsg(NIFCTR);
            } else if ((index=findonground(x,y,sasplr->z,namebuf))>=0) {
                pickup(trsptr,index,x,y,sasplr->z);
            } else {
                notfound(NONHRE);
            }
            return(1);
        }
        if (nextis("altar")) {
            if (!findaltar(sasplr,&x,&y)) {
                tellmsg(NIFALT);
            } else if ((index=findonground(x,y,sasplr->z,namebuf))>=0) {
                pickup(trsptr,index,x,y,sasplr->z);
            } else {
                notfound(NONHRE);
            }
            return(1);
        }
        return(0);
    } else if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((index=findonground(sasplr->x,sasplr->y,sasplr->z,namebuf))>=0) {
            pickup(trsptr,index,sasplr->x,sasplr->y,sasplr->z);
        } else {
            notfound(NONHRE);
        }
        return(1);
    }
    return(0);
}

void pickup(struct treasure *trs,int index,int x,int y,int z)
{
    int weight;

    if (cantake(&trs->item)) {
        weight=(int)(itemweight(&trs->item)*(long)sasusr->qty/10L);
        if (maxload(sasplr)/2<weight) {
            tellmsg(TOOHVY);
        } else if (curload(sasplr)+weight>maxload(sasplr)) {
            tellmsg(TOOMCH);
        } else {
            telltake(sasplr,trs->item.type,x,y,z);
            intohand(sasplr,freehand(sasplr),&trs->item,sasusr->qty);
            taketreasure(index,sasusr->qty);
        }
    }
}

void notfound(int msg)
{
    if (isit(namebuf)) {
        nxtcmd=cmdstart;
        while (!endofcmd()) {
            if (isit(nxtcmd)) {
                xprf("what");
                getword();
            } else {
                xprf(getword());
            }
            if (endofcmd()) {
                continue;
            }
            xprf(" ");
        }
        xprf("?\r");
        sendto(sasplr);
    } else {
        tellmsg(msg);
    }
}

int cmdthrow(void)
{
    int hand;
    int y;
    char *from;
    int dir;
    int x;

    nextis("the");
    from=nxtcmd;
    if (skipto("at")) {
        getname(from,nxtcmd);
        getword();
        if (!endofcmd()) {
            if ((hand=findinhands(sasplr,namebuf))>=0) {
                y=sasplr->hands[hand].type;
                if (findtarget(1)) {
                    if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
                        droponground(hand,0,sasplr->x,sasplr->y,sasplr->z,0);
                    } else if (isweapon(y) && weapons[items[y].sub].flags&WPF_THROW) {
                        throwat(othplr,hand);
                    } else {
                        droponground(hand,0,othplr->x,othplr->y,othplr->z,0);
                    }
                }
            } else {
                notfound(NOTHLD);
            }
            return(1);
        }
    } else if (!endofcmd()) {
        if ((dir=skiptodir())>0) {
            getname(from,nxtcmd);
            getword();
        } else {
            getname(nxtcmd,NULL);
            dir=sasplr->facing;
        }
        nextis(namebuf);
        if (endofcmd() && (hand=findinhands(sasplr,namebuf))>=0) {
            x=sasplr->x+dirx[dir];
            y=sasplr->y+diry[dir];
            if (hasflag(x,y,sasplr->z,CEL_WALL)) {
                x=sasplr->x;
                y=sasplr->y;
            }
            droponground(hand,0,x,y,sasplr->z,0);
            return(1);
        }
    }
    return(0);
}

void throwat(struct sasplr *plr,int hand)
{
    int points;
    int type;
    int result;
    int fumbled;
    char *who;
    char *whom;
    char *harm;

    points=0;
    fumbled=0;
    who=thechar(sasplr);
    whom=thechar(plr);
    type=sasplr->hands[hand].type;
    switch (result=tohit(plr,-type)) {
    case RES_HIT:
    case RES_DOUBLE:
        points=weapons[items[type].sub].ndice*weapons[items[type].sub].sides+
                weapons[items[type].sub].plus;
        points=damage(plr,points,result);
    case RES_ARMOR:
        harm=points!=0 ? harmnames[harmlevel(plr,points)] : "no";
        xprfmsg(THRHITO,who,whom,anitem(type));
        tellroom2(sasplr,plr);
        xprfmsg(THRHITP,who,anitem(type));
        sendto(plr);
        tellmsg(THRHIT,shortname(type),harm);
        injure(plr,points,result);
        break;
    case RES_NOEFFECT:
        tellmsg(WPNNEF,whom);
        break;
    case RES_AURA:
        xprfmsg(THRBBMO,who,anitem(type),whom);
        tellroom2(sasplr,plr);
        xprfmsg(THRBBMP,who,anitem(type));
        sendto(plr);
        tellmsg(THRBBM,whom);
        break;
    case RES_DODGED:
        xprfmsg(THRBBDO,who,anitem(type),whom,whom);
        tellroom2(sasplr,plr);
        xprfmsg(THRBBDP,who,anitem(type));
        sendto(plr);
        tellmsg(THRBBD,whom);
        break;
    case RES_SHIELD:
        xprfmsg(THRBBSO,who,anitem(type),whom,whom);
        tellroom2(sasplr,plr);
        xprfmsg(THRBBSP,who,anitem(type));
        sendto(plr);
        tellmsg(THRBBS,whom);
        break;
    default:
        if (fumble(hand)) {
            fumbled=1;
            break;
        }
        xprfmsg(THRMISO,who,anitem(type),whom);
        tellroom2(sasplr,plr);
        xprfmsg(THRMISP,who,anitem(type));
        sendto(plr);
        tellmsg(MISSED);
        break;
    }
    if (fumbled==0) {
        switch (result) {
        case RES_HIT:
        case RES_DOUBLE:
            outofhand(sasplr,hand,0);
            break;
        default:
            droponground(hand,0,plr->x,plr->y,plr->z,0);
            break;
        }
    }
}

int cmddrop(void)
{
    int hand;

    if (getquantity()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))<0) {
            if (whichhand(nounbuf)>=0) {
                tellmsg(HANDMT);
            } else {
                notfound(NOTHLD);
            }
            return(1);
        }
        if (checkquantity(hand)) {
            putdown(hand,sasusr->qty,sasplr->x,sasplr->y,sasplr->z,0);
            return(1);
        }
    }
    return(0);
}

int getquantity(void)
{
    int n;

    sasusr->qty=0;
    sasusr->flags&=~USF_COUNTED;
    if (endofcmd()) {
        return(0);
    }
    if (nextisnum()) {
        if ((n=getint())>0) {
            sasusr->qty=n;
            sasusr->flags|=USF_COUNTED;
        } else {
            return(0);
        }
    } else {
        nextis("a");
        nextis("an");
        nextis("the");
        sasusr->qty=1;
    }
    return(!endofcmd());
}

int checkquantity(int hand)
{
    struct sasitem *item;

    item=&sasplr->hands[hand];
    if (!(sasusr->flags&USF_COUNTED)) {
        if (whichhand(nounbuf)>=0 || plurbegins(nounbuf,item->type)) {
            sasusr->qty=item->qty;
        }
    }
    if (sasusr->qty>item->qty) {
        tellmsg(NTMINH);
        return(0);
    }
    return(1);
}

int cantake(struct sasitem *item)
{
    if (handsfull(sasplr)) {
        tellmsg(HNSFUL);
        return(0);
    }
    if (!(sasusr->flags&USF_COUNTED) && plurbegins(nounbuf,item->type)) {
        sasusr->qty=items[item->type].maxqty;
    }
    if (sasusr->qty>item->qty) {
        tellmsg(NTMHRE);
        return(0);
    }
    if (items[item->type].maxqty<sasusr->qty) {
        tellmsg(HLDONE,plural(item->type));
        return(0);
    }
    return(1);
}

int putdown(int hand,int qty,int x,int y,int z,int quiet)
{
    int type;

    type=sasplr->hands[hand].type;
    if (droponground(hand,qty,x,y,z,quiet)) {
        telldrop(sasplr,type,x,y,z,quiet);
        return(1);
    }
    return(0);
}

int droponground(int hand,int qty,int x,int y,int z,int quiet)
{
    struct sasitem to;

    copyitem(&sasplr->hands[hand],&to);
    if (qty>0) {
        to.qty=qty;
    }
    outofhand(sasplr,hand,qty);
    return(dropat(sasplr,x,y,z,&to,quiet));
}

int cmdeat(void)
{
    int hand;
    int type;
    struct sasitem *item;

    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))>=0) {
            item=&sasplr->hands[hand];
            type=item->type;
            if (item->flags&ITF_MUSHROOM) {
                outofhand(sasplr,hand,0);
                xprfmsg(GULP);
                switch (type) {
                case ITM_MUSHROOM1:
                    xprfmsg(TASTOK);
                    restorepts(sasplr,PTS_HIT,2);
                    break;
                case ITM_MUSHROOM2:
                    xprfmsg(TASTOK);
                    restorepts(sasplr,PTS_HIT,5);
                    break;
                case ITM_MUSHROOM3:
                    xprfmsg(TASTOK);
                    restorepts(sasplr,PTS_HIT,25);
                    break;
                case ITM_MUSHROOM4:
                    xprfmsg(TASTOK);
                    restorepts(sasplr,PTS_HIT,100);
                    break;
                case ITM_MUSHROOM5:
                    xprfmsg(TASTBAD);
                    poison(sasplr,3,5);
                    break;
                default:
                    xprfmsg(TASTOK);
                    break;
                }
                sendto(sasplr);
            } else {
                tellmsg(CNTEAT,anitem(type));
            }
        } else {
            notfound(NOTHLD);
        }
        return(1);
    }
    return(0);
}

int cmddrink(void)
{
    int hand;
    struct sasitem *item;

    if (!endofcmd()) {
        nextis("from");
        if (!endofcmd()) {
            getname(nxtcmd,NULL);
            if ((hand=findinhands(sasplr,namebuf))>=0) {
                item=&sasplr->hands[hand];
                if (item->flags&ITF_VESSEL) {
                    drinkfrom(item);
                } else {
                    tellmsg(CANTDO);
                }
            } else {
                notfound(NOTHLD);
            }
            return(1);
        }
    } else {
        for (hand=0;hand<=LEFTHAND;hand++) {
            item=&sasplr->hands[hand];
            if (item->type>0 && item->flags&ITF_VESSEL) {
                drinkfrom(item);
                return(1);
            }
        }
        tellmsg(DRKWHT);
        return(1);
    }
    return(0);
}

void drinkfrom(struct sasitem *item)
{
    int n;

    if ((n=contents(item))>0) {
        if (item->flags&ITF_OPEN) {
            item->inside=0;
            xprfmsg(GLUG);
            switch (n) {
            case ITM_HEALING:
                tellmsg(REVIVD);
                restorepts(sasplr,PTS_HIT,-1);
                restorepts(sasplr,PTS_ENDUR,-1);
                break;
            case ITM_CUREPOISON:
                tellmsg(REVIVD);
                cure(sasplr,CND_POISONED);
                break;
            case ITM_CUREDISEASE:
                tellmsg(REVIVD);
                cure(sasplr,CND_DISEASED);
                break;
            case ITM_STRENGTH:
                tellmsg(SRGVIT);
                setstat(sasplr,STA_STR,1,0);
                break;
            default:
                tellmsg(RFRFDR);
                break;
            }
        } else {
            tellmsg(OPNFST,shortname(item->type));
        }
    } else {
        tellmsg(NTHDRK,shortname(item->type));
    }
}

void swim(int dir)
{
    sasusr->flags|=USF_SWIM;
    if (dir!=0) {
        if (getpts(sasplr,PTS_ENDUR,0)>0) {
            clearroute();
            route[0]=dir;
            walk();
            losepts(sasplr,PTS_ENDUR,1);
        } else {
            tellmsg(TEXSWM);
            sasusr->flags&=~USF_SWIM;
        }
    }
}

int cmdgo(void)
{
    return(go(3));
}

int go(int most)
{
    int i;
    int steps;

    if (peekdir()==DIR_UP) {
        return(goupdown(DIR_UP));
    }
    if (peekdir()==DIR_DOWN) {
        return(goupdown(DIR_DOWN));
    }
    if ((steps=getroute())<=most && steps>0 && endofcmd()) {
        for (i=0;i<steps;i++) {
            if (route[i]==DIR_UP || route[i]==DIR_DOWN) {
                return(0);
            }
        }
        walk();
        return(1);
    }
    return(0);
}

int goupdown(int dir)
{
    getword();
    if (endofcmd()) {
        clearroute();
        route[0]=dir;
        walk();
        return(1);
    }
    return(0);
}

void walk(void)
{
    int z;
    int dir;
    int x;
    int y;
    int nx;
    int ny;
    int icon;
    int load;
    int health;
    int step;
    int steps;
    int falling;
    int oldx;
    int oldy;
    int oldz;

    if (getpts(sasplr,PTS_ENDUR,0)<=0) {
        steps=1;
    } else if ((steps=4-burden(sasplr))>3) {
        steps=3;
    }
    steps=max(1,steps);
    if (steps<3 && route[steps]>0) {
        tellmsg(getpts(sasplr,PTS_ENDUR,0)>0 ? ENCMOV : TEXRUN);
    }
    oldx=sasplr->x;
    oldy=sasplr->y;
    oldz=sasplr->z;
    x=oldx;
    y=oldy;
    z=oldz;
    dir=sasplr->facing;
    step=falling=0;
    while (step<steps && route[step]>0) {
        dir=route[step];
        if (slips(x,y,z,step)) {
            tellmsg(SLIPPD);
            break;
        }
        if (iswater(x,y,z) && !(sasusr->flags&USF_SWIM)) {
            if (isbottom(x,y,z) && dir!=9) {
                if (dir!=10 && rndint(1,100)<=60) {
                    tellmsg(SLIPPD);
                    break;
                }
            } else {
                tellmsg(UHSWIM);
                break;
            }
        }
        if (canstep(dir,x,y,z,0)) {
            step++;
            x+=dirx[dir];
            y+=diry[dir];
            z+=dirz[dir];
            if ((icon=geticon(0,x,y,z))==56) {
                leaveopen(x,y,z,icon);
            }
            if (icon==0 || (!iswater(oldx,oldy,oldz) && iswater(x,y,z))) {
                falling=1;
                break;
            }
        } else {
            nx=x+dirx[dir];
            ny=y+diry[dir];
            if (dir==DIR_UP || dir==DIR_DOWN) {
                tellmsg(CNTMOV);
            } else if (atedge(nx,ny)) {
                if (iswater(nx,ny,z)) {
                    tellmsg(RGHWTR);
                } else {
                    tellmsg(INVBAR);
                }
            } else {
                describeicon(geticon(0,nx,ny,z));
                sendto(sasplr);
                if (rndint(1,100)<=30) {
                    stun(sasplr,rndint(2,3));
                }
            }
            break;
        }
    }
    sasplr->facing=turnto(sasplr,dir);
    if (step>0) {
        if ((load=burden(sasplr))>2) {
            losepts(sasplr,PTS_ENDUR,step*(load-2));
        }
        if ((health=healthlevel(sasplr))>2) {
            losepts(sasplr,PTS_ENDUR,step*(health-2));
        }
        if (falling) {
            fall(x,y,z);
        } else {
            moveto(sasplr,dir,x,y,z,1);
        }
    }
}

void moveto(struct sasplr *plr,int dir,int x,int y,int z,int look)
{
    plr->x=x;
    plr->y=y;
    plr->z=z;
    plr->facing=turnto(plr,dir);
    if (look!=0) {
        describeplace(plr);
    }
    carrycorpses(plr);
}

int slips(int x,int y,int z,int step)
{
    if (isice(x,y,z)) {
        if (rndint(1,100)<=max(0,step*10+60)) {
            return(1);
        }
    }
    return(0);
}

void carrycorpses(struct sasplr *plr)
{
    int i;
    struct sasitem *item;

    for (i=0;i<=LEFTHAND;i++) {
        item=&plr->hands[i];
        if (!iscorpse(item->type) || !findbyid(item->owner)) {
            continue;
        }
        othplr->x=plr->x;
        othplr->y=plr->y;
        othplr->z=plr->z;
        othplr->plane=plr->plane;
    }
}

void fall(int x,int y,int z)
{
    int n;
    int points;
    int chance;

    n=0;
    chance=0;
    while (!geticon(0,x,y,z)) {
        z--;
        n++;
    }
    if (spellon(sasplr,SPL_FEATHERFALL)) {
        tellmsg(FLTDWN);
        n=0;
    }
    moveto(sasplr,0,x,y,z,0);
    if (iswater(sasplr->x,sasplr->y,sasplr->z)) {
        sasusr->flags|=USF_SWIM;
        hearnoise(0,sasplr,x,y,z,"a splash",1,0,9);
        tellmsg(SPLASH);
        points=dice(max(0,n-2),4);
        chance=n*10;
    } else if (n>0) {
        hearnoise(0,sasplr,x,y,z,"a thud",1,0,9);
        tellmsg(THUD);
        points=dice(n,6);
        chance=n*30;
    }
    if (n>0) {
        tellmsg(YOUFELL,n*12);
        losepts(sasplr,PTS_HIT,points);
        if (rndint(1,100)<=max(0,chance)) {
            stun(sasplr,n+3);
        }
    }
    describeplace(sasplr);
}

int cmdnock(void)
{
    int other;
    int type;
    int place;
    int hand;

    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))<0) {
            if ((type=find_item_type(namebuf,0))==0) {
                return(0);
            }
        } else {
            type=sasplr->hands[hand].type;
        }
        if (items[type].kind!=ITK_BOW) {
            return(0);
        }
        nextis(namebuf);
    }
    if (endofcmd()) {
        if (!bowof(sasplr,&hand)) {
            tellmsg(NOHBOW);
            return(1);
        }
        other=otherhand(hand);
        if (sasplr->hands[other].type==ITM_ARROW) {
            if (sasplr->hands[other].qty>1) {
                tellmsg(TOMARW);
                return(1);
            }
            if (!(sasplr->flags&PLF_NOCKED)) {
                sasplr->flags|=PLF_NOCKED;
                drawhand(sasplr,other);
            }
            return(1);
        }
        for (place=0;place<NBELT;place++) {
            if (sasplr->belt[place].type==ITM_ARROW) {
                if ((hand=freehand(sasplr))<0) {
                    tellmsg(NEEDFH);
                    return(1);
                }
                sasplr->flags|=PLF_NOCKED;
                drawfrombelt(other,place);
                return(1);
            }
        }
        tellmsg(NOARWS);
        return(1);
    }
    return(0);
}

void unnock(struct sasplr *plr)
{
    if (plr->flags&PLF_NOCKED) {
        plr->flags&=~PLF_NOCKED;
        drawhand(plr,plr->hands[0].type==ITM_ARROW ? 0 : 1);
    }
}

int cmdopen(void)
{
    return(openclose(1));
}

int cmdclose(void)
{
    return(openclose(0));
}

int openclose(int open)
{
    int dir;
    int hand;

    if (!endofcmd()) {
        nextis("the");
        getname(nxtcmd,NULL);
        if ((hand=findinhands(sasplr,namebuf))>=0) {
            openitem(open,sasplr->hands+hand);
        } else if ((dir=getdir())>4) {
            return(0);
        } else if (nextis("door")) {
            if (handsfull(sasplr)) {
                tellmsg(NEEDFH);
            } else {
                return(opendoorat(dir,open));
            }
        } else if (dir>0) {
            return(0);
        } else {
            notfound(NOTHLD);
        }
        return(1);
    }
    return(0);
}

void openitem(int open,struct sasitem *item)
{
    if (item->flags&ITF_LID) {
        if (handsfull(sasplr)) {
            tellmsg(NEEDFH);
        } else if (open!=0 && item->flags&ITF_OPEN) {
            tellmsg(ALROPN);
        } else if (open==0 && !(item->flags&ITF_OPEN)) {
            tellmsg(ALRCLS);
        } else {
            item->flags&=~ITF_OPEN;
            if (open!=0) {
                if (isbook(item->type)) {
                    if (!isowner(item)) {
                        tellmsg(NOPNBOOK);
                    } else {
                        item->flags|=ITF_OPEN;
                        showpageof(item->type,1);
                    }
                } else {
                    item->flags|=ITF_OPEN;
                    if (isunderwater(sasplr->x,sasplr->y,sasplr->z) && item->flags&ITF_VESSEL) {
                        fillwith(item,standson(sasplr));
                    }
                    describeinside(item);
                }
            } else if (isbook(item->type)) {
                sasusr->page=0;
            }
        }
    } else {
        tellmsg(open!=0 ? CNTOPN : CNTCLS,anitem(item->type));
    }
}

int opendoorat(int dir,int open)
{
    int y;
    int x;

    if (dir==0) {
        dir=sasplr->facing;
        if (!endofcmd()) {
            nextis("to");
            nextis("the");
            if ((dir=getdir())==0 || dir>DIR_WEST) {
                return(0);
            }
        } else {
            x=sasplr->x+dirx[dir];
            y=sasplr->y+diry[dir];
            if (!isdoor(geticon(0,x,y,sasplr->z))) {
                dir=1;
                while (dir<=4) {
                    x=sasplr->x+dirx[dir];
                    y=sasplr->y+diry[dir];
                    if (isdoor(geticon(0,x,y,sasplr->z))) {
                        break;
                    }
                    dir++;
                }
                if (dir<1 || dir>DIR_WEST) {
                    dir=sasplr->facing;
                }
            }
        }
    }
    sasplr->facing=turnto(sasplr,dir);
    x=sasplr->x+dirx[dir];
    y=sasplr->y+diry[dir];
    dir=geticon(0,x,y,sasplr->z);
    if (open!=0) {
        if (closedicon(dir)) {
            tellmsg(ALROPN);
            return(1);
        }
        if ((dir=openicon(dir))==0) {
            tellmsg(NODOOR);
            return(1);
        }
        puticon(x,y,sasplr->z,dir);
        return(1);
    } else {
        if (openicon(dir)) {
            tellmsg(ALRCLS);
            return(1);
        }
        if ((dir=closedicon(dir))==0) {
            tellmsg(NODOOR);
            return(1);
        }
        if (!isclear(x,y,sasplr->z)) {
            tellmsg(INDRWY);
            return(1);
        }
        puticon(x,y,sasplr->z,dir);
        return(1);
    }
}

int cmdput(void)
{
    char *start;
    int x;
    int y;
    int type;
    int hand;
    long gold;

    if (nextis("on")) {
        return(cmdwear());
    }
    if (getquantity()) {
        start=nxtcmd;
        if (skipto("in") || skipto("into") || skipto("inside")) {
            getname(start,nxtcmd);
            if (sameas("gold",namebuf)) {
                getword();
                nextis("the");
                if (nextis("locker") && endofcmd()) {
                    if (standson(sasplr)==ICO_LOCKERS) {
                        gold=sasplr->gold;
                        if (sasusr->flags&USF_COUNTED) {
                            gold=sasusr->qty;
                        }
                        if (sasplr->gold<gold) {
                            tellmsg(NTMGOH);
                        } else {
                            sasusr->lkrgold+=gold;
                            sasplr->gold-=gold;
                        }
                    } else {
                        tellmsg(NBYLKR);
                    }
                    return(1);
                } else {
                    return(0);
                }
            } else if ((type=whichinhand(start,&hand))>0) {
                getword();
                nextis("the");
                if (nextis("sack")) {
                    if (itemsize(&sasplr->hands[hand])>2) {
                        tellmsg(BIGSAC,singular(type));
                    } else if (!putinsack(hand)) {
                        tellmsg(SACFUL);
                    }
                    return(1);
                } else if (nextis("locker")) {
                    if (standson(sasplr)==ICO_LOCKERS) {
                        if (!putinlocker(hand)) {
                            tellmsg(LKRFUL);
                        }
                    } else {
                        tellmsg(NBYLKR);
                    }
                    return(1);
                } else {
                    return(0);
                }
            } else {
                return(1);
            }
        } else if (skipto("down")) {
            if (whichinhand(start,&hand)>0) {
                getword();
                if (!endofcmd()) {
                    return(0);
                }
                putdown(hand,sasusr->qty,sasplr->x,sasplr->y,sasplr->z,1);
            }
            return(1);
        } else if (skipto("on") || skipto("onto")) {
            if (whichinhand(start,&hand)>0) {
                getword();
                nextis("the");
                if (nextis("counter")) {
                    if (!endofcmd()) {
                        return(0);
                    }
                    if (!findcounter(sasplr,&x,&y)) {
                        tellmsg(NIFCTR);
                    } else {
                        putdown(hand,sasusr->qty,x,y,sasplr->z,1);
                    }
                    return(1);
                }
                if (nextis("altar")) {
                    if (!endofcmd()) {
                        return(0);
                    }
                    return(1);
                }
                if (nextis("ground")) {
                    if (!endofcmd()) {
                        return(0);
                    }
                    putdown(hand,sasusr->qty,sasplr->x,sasplr->y,sasplr->z,1);
                }
            }
            return(1);
        }
    }
    return(0);
}

int whichinhand(char *start,int *hand)
{
    int type;

    getname(start,nxtcmd);
    if ((*hand=findinhands(sasplr,namebuf))<0) {
        if (whichhand(nounbuf)>=0) {
            tellmsg(HANDMT);
        } else {
            notfound(NOTHLD);
        }
        return(0);
    }
    type=sasplr->hands[*hand].type;
    if (!checkquantity(*hand)) {
        return(0);
    }
    return(type);
}

int putinsack(int hand)
{
    if (intosack(sasplr,&sasplr->hands[hand],sasusr->qty)) {
        outofhand(sasplr,hand,sasusr->qty);
        if (spill(sackptr)) {
            tellmsg(SPILLED,singular(sackptr->type));
        }
        if (iscorpse(sackptr->type)) {
            sackptr->owner=0L;
        }
        return(1);
    }
    return(0);
}

int putinlocker(int hand)
{
    if (intolocker(&sasplr->hands[hand],sasusr->qty)) {
        outofhand(sasplr,hand,sasusr->qty);
        if (iscorpse(lkrptr->type)) {
            lkrptr->owner=0L;
        }
        return(1);
    }
    return(0);
}

int cmdremove(void)
{
    int n;
    int i;
    struct sasitem *item;

    nextis("the");
    if (!endofcmd()) {
        getname(nxtcmd,NULL);
        parsenoun(namebuf);
        if (takeoff(sasplr->worn)) {
            return(1);
        }
        if (takeoff(&sasplr->worn[1])) {
            return(1);
        }
        if (takeoff(&sasplr->robe)) {
            return(1);
        }
        if (takeoff(&sasplr->armor)) {
            return(1);
        }
        if (takeoff(&sasplr->head)) {
            return(1);
        }
        if (takeoff(&sasplr->neck)) {
            return(1);
        }
        if (takeoff(&sasplr->feet)) {
            return(1);
        }
        if (takeoff(&sasplr->gloves)) {
            return(1);
        }
        n=0;
        for (i=0;i<NRINGS;i++) {
            item=&sasplr->rings[i];
            if (!itemnamed(nounbuf,item)) {
                continue;
            }
            n++;
            if (whichone>n) {
                continue;
            }
            takeoff(item);
            return(1);
        }
        tellmsg(NOTWIT);
        return(1);
    }
    return(0);
}

int takeoff(struct sasitem *place)
{
    int hand;

    if (itemnamed(nounbuf,place)) {
        if ((hand=freehand(sasplr))<0) {
            tellmsg(HNSFUL);
        } else {
            intohand(sasplr,hand,place,1);
            clearitem(place);
        }
        return(1);
    }
    return(0);
}

int cmdrest(void)
{
    if (endofcmd()) {
        restabit();
        forgetready(sasplr);
        gainlevels(sasplr);
        return(1);
    }
    return(0);
}

void restabit(void)
{
    if (!restorepts(sasplr,PTS_HIT,1)) {
        restorepts(sasplr,PTS_ENDUR,1);
    }
}
