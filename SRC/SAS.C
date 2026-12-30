/***************************************************************************
 *                                                                         *
 *   SAS.C                                                                 *
 *                                                                         *
 *   The main unit of Swords & Sorcery: start-up, the menus, the           *
 *   creation of characters, the user records, the clock that runs the     *
 *   rounds, and shut-down.                                                *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

char version[5] = "1.24";
struct module sasmodule = {{0},saslon,sassttrou,sasstsrou,sasinjrou,NULL,sashuprou,NULL,NULL,
        sasfinrou};
char ansiclr[16] = {0,4,2,6,1,5,3,7,8,12,10,14,9,13,11,15};
struct mushland mushlands[NMUSHLAND] = {
  {65,0,1,1,192,160,450,50},
  {65,0,90,30,90,30,50,50},
  {66,0,1,1,192,160,100,25},
  {67,0,1,1,192,160,50,5},
  {68,0,1,125,192,160,10,1},
  {69,0,1,1,192,160,50,5}
};
struct sasrace races[5] = {
  {"human","human",3,160},
  {"dwarf","dwarven",2,100},
  {"elf","elven",3,60},
  {"gnome","gnomish",2,30},
  {"halfling","halfling",2,120}
};
struct sasclass classes[4] = {
  {"fighter",2000,20,{"veteran","squire","ranger","mercenary","swordsman",
    "warrior","knight","champion","gladiator","blade master","weapons master",
    "Dragon Slayer"}},
  {"mage",2500,8,{"apprentice mage","conjurer","magician","enchanter","warlock",
    "wizard","archmage","magus","spellbinder","sorcerer","necromancer",
    "Gate Master"}},
  {"cleric",1500,16,{"acolyte","curate","priest","deacon","shaman",
    "High Priest","druid","healer","exorcist","Bishop","Archbishop",
    "Mediator of the Gods"}},
  {"thief",1250,12,{"beggar","skulker","pickpocket","mugger","robber","bandit",
    "cutthroat","thief","master thief","Shadow Stalker","Shadow Lord",
    "Master of Stealth"}}
};
char *statnames[7] = {
  "strength",
  "dexterity",
  "intelligence",
  "personality",
  "constitution",
  "luck",
  "speed"
};
char *sexnames[3] = {
  "it",
  "male",
  "female"
};
char *alignnames[4] = {
  "good",
  "neutral",
  "chaotic",
  "evil"
};
char *condnames[16] = {
  "okay",
  "poisoned",
  "diseased",
  "cursed",
  "paralyzed",
  "sleeping",
  "weak",
  "unconscious",
  "stunned",
  "blind",
  "deaf",
  "intoxicated",
  "dead",
  "petrified",
  "frozen",
  "eradicated"
};
char *healthnames[7] = {
  "unhurt",
  "slightly wounded",
  "wounded",
  "badly wounded",
  "severely wounded",
  "near death",
  "fataly wounded"
};
char *harmnames[7] = {
  "none",
  "light",
  "moderate",
  "heavy",
  "severe",
  "critical",
  "fatal"
};
char *agenames[5] = {
  "very young",
  "young",
  "middle-aged",
  "old",
  "very old"
};
char *dirnames[11] = {
  "",
  "north",
  "south",
  "east",
  "west",
  "northeast",
  "northwest",
  "southeast",
  "southwest",
  "up",
  "down"
};
long roundtime = 0;
int dirx[11] = {0,0,0,1,-1,1,-1,1,-1};
int diry[11] = {0,1,-1,0,0,1,1,-1,-1};
int dirz[11] = {0,0,0,0,0,0,0,0,0,1,-1};
long agelimits[5] = {0L,250000L,500000L,750000L,1000000L};
int seconds;
FILE *sasmb;
BTVFILE *miscbb;
BTVFILE *userbb;
struct sasusr *userbuf;
struct turn *turns;
int sasstate;
int suslom;
int hmdtim;
int rounds;
int rndtim;
int schend;
int schbeg;
int surchg;
int maxchars;
char *trsfnm;
char *gopkey;
char *schstg;
char *hellobuf;
FILE *mapfp;
struct mushland *mushptr;
struct sasitem *lkrptr;
struct sasitem *sackptr;
struct sasitem *itembuf;
struct treasure *trsptr;
struct treasure *treasures;
struct sasmisc *misc;
struct mapfx *fxptr;
struct mapfx *mapfxs;
struct opendoor *opendoors;
struct sasusr *othusr;
struct sasusr *sasusr;
struct sasplr *othplr;
struct sasplr *sasplr;
struct maphdr *maphdr;
struct legend *legend;
struct icon *icons;
struct mapbuf **mapbufs;
long cellbase;
int cellflags;
int walky;
int walkx;
int ntreasure;
int maxtreasure;
int rsvmem;
int numbered;
int whichone;
int route[12];
int nbufrs;
int curbuf;
int pmtcol;
int inpcol;
int opncol;
int oppcol;
int plrcol;
int gtxcol;
int mbocol;
int sficol;
int sflcol;
int trscol;
int spare;
int mprcvp;
int hprcvp;
int xpawdp;
int xpawrd;
int atxtim;
int ghxtim;
int msgtim;
int nplayers;
int *channels;
char *cmdstart;
char *shpfnm;
char *namebuf;
char *nounbuf;
char trsicn;
char pmtchr;

void init__sas(void)
{
    int i;
    int j;
    char *s;
    int load;
    int color;

    if (regcheck("LOGSAS",3)) {
        stzcpy(sasmodule.descrp,gmdnam("LOGSAS.MDF"),25);
        sasstate=register_module(&sasmodule);
        rounds=0;
        curbuf=0;
        sasmb=opnmsg("LOGSAS.MCV");
        if (!strlen(gopkey=stgopt(8))) {
            gopkey=NULL;
        }
        surchg=numopt(9,-32767,32767);
        schbeg=numopt(10,0,23);
        schend=numopt(11,0,23);
        schstg=stgopt(12);
        suslom=ynopt(14);
        hmdtim=numopt(16,1,32767);
        rsvmem=numopt(18,0,32000);
        if ((nbufrs=numopt(17,0,500))>0) {
            mapbufs=(struct mapbuf **)alczer(nbufrs<<2);
            for (i=0;i<nbufrs;i++) {
                mapbufs[i]=(struct mapbuf *)alczer(sizeof(struct mapbuf));
            }
        }
        pmtchr=chropt(19);
        trsfnm=stgopt(20);
        shpfnm=stgopt(21);
        ghxtim=numopt(24,0,32767);
        atxtim=numopt(24,0,32767);
        rndtim=numopt(22,5,32767);
        xpawrd=numopt(25,0,32767);
        xpawdp=numopt(26,1,32767);
        hprcvp=numopt(27,0,32767);
        mprcvp=numopt(28,1,32767);
        msgtim=numopt(29,0,32767);
        trsicn=chropt(30);
        trscol=numopt(31,0,15);
        sflcol=numopt(32,0,15);
        sficol=numopt(33,0,15);
        mbocol=numopt(34,0,15);
        gtxcol=numopt(35,0,15);
        plrcol=numopt(36,0,15);
        oppcol=numopt(37,0,15);
        opncol=numopt(38,0,15);
        inpcol=numopt(39,0,15);
        pmtcol=numopt(40,0,15);
        hellobuf=alczer(HELLOSIZ);
        nounbuf=alczer(79);
        namebuf=alczer(79);
        misc=(struct sasmisc *)alczer(sizeof(struct sasmisc));
        userbb=opnbtv("LOGSASUS.DAT",USRRECLEN);
        miscbb=opnbtv("LOGSASMC.DAT",sizeof(struct sasmisc));
        if (!obtbtv((char *)misc,"key",0,5)) {
            setmem((char *)misc,sizeof(struct sasmisc),0);
            strcpy((char *)misc,"key");
            insbtv((char *)misc);
        }
        misc->flags&=~MCF_SURCHG;
        if (surchg!=0 && schbeg==schend) {
            misc->flags|=1;
        } else {
            checksurcharge();
        }
        maphdr=(struct maphdr *)alcmem(256);
        legend=(struct legend *)alcmem(1024);
        if ((mapfp=fopen(s="SAS.MAP","r+b"))==NULL) {
            fatalmsg("Unable to open map file \"%s\"",s);
        }
        if (fread((char *)maphdr,sizeof(struct maphdr),1,mapfp)!=1) {
            fatalmsg("Error reading map header");
        }
        cellbase=((long)maphdr->nicons<<10)+256;
        icons=(struct icon *)alcmem(maphdr->nicons<<3);
        j=0;
        while (maphdr->nicons>j) {
            if (fread((char *)legend,sizeof(struct legend),1,mapfp)!=1) {
                fatalmsg("Error reading legend record %d",j);
            }
            icons[j].ascii[0]=legend->ascii[0];
            icons[j].ascii[1]=legend->ascii[1];
            icons[j].ansi[0]=legend->ansi[0];
            icons[j].ansi[1]=legend->ansi[1];
            color=legend->color[0];
            icons[j].color[0]=(ansiclr[color>>4]<<4)+ansiclr[color&15];
            color=legend->color[1];
            icons[j].color[1]=(ansiclr[color>>4]<<4)+ansiclr[color&15];
            icons[j].flags=legend->flags;
            j++;
        }
        nplayers=0;
        channels=(int *)alczer(nterms<<1);
        opendoors=(struct opendoor *)alczer(NDOORS*sizeof(struct opendoor));
        maxtreasure=2520;
        treasures=(struct treasure *)alczer(maxtreasure*sizeof(struct treasure));
        itembuf=(struct sasitem *)alcmem(400);
        mapfxs=(struct mapfx *)alczer(NMAPFX*sizeof(struct mapfx));
        userbuf=(struct sasusr *)alcmem(USRRECLEN);
        load=loadtreasure();
        loadgroups();
        initspells();
        stockshops(load);
        dclvda(5136);
        rtkick(1,startgame);
        shocst(spr2("Swords & Sorcery v%s",reglabel()),"Copyright (c)1992-1993 Logicom, Inc.");
    }
}

void startgame(void)
{
    findvdas();
    startnpcs();
    maxchars=nterms+maxnpcs;
    turns=(struct turn *)alcmem(maxchars<<2);
    eachsecond();
}

int loadtreasure(void)
{
    int n;
    FILE *fp;
    char s[10];

    n=0;
    ntreasure=0;
    if (strlen(trsfnm) && (fp=fopen(trsfnm,"rb"))!=NULL) {
        setmem(s,9,0);
        if (fread(s,8,1,fp)==1 && sameto(version,s)) {
            n=1;
            if (ntreasure<maxtreasure) {
                do {
                } while (fread((char *)(treasures+ntreasure),sizeof(struct treasure),1,fp)==1 &&
                        ++ntreasure<maxtreasure);
            }
        }
        fclose(fp);
    }
    return(n);
}

void savetreasure(void)
{
    int i;
    FILE *fp;

    if (strlen(trsfnm) && (fp=fopen(trsfnm,"wb"))!=NULL) {
        if (fwrite(spr2("%-8s",version),8,1,fp)==1) {
            for (i=0;i<ntreasure;i++) {
                if (itemvalue(&treasures[i].item)>0L &&
                        fwrite((char *)(treasures+i),sizeof(struct treasure),1,fp)!=1) {
                    break;
                }
            }
        }
        fclose(fp);
    }
}

int saslon(void)
{
    if (suslom!=0) {
        setmbk(sasmb);
        setbtv(userbb);
        if (!qrybtv((char *)usaptr,0,55) && hasmkey(4)) {
            xprfmsg(LONMSG);
            outprf(usrnum);
        }
    }
    return(0);
}

void tidyinput(void)
{
    char *s;

    rstrin();
    for (s=input;*s!=0;s++) {
        while (*s==' ' && (s[1]==' ' || s[1]==0)) {
            movmem(s+1,s,strlen(s));
        }
    }
    parsin();
    nxtcmd=margv[0];
    rstrin();
}

int sassttrou(void)
{
    tidyinput();
    setmbk(sasmb);
    pointself(usrnum);
    if (usrptr->flags&OPCHAT) {
        sashuprou();
        return(0);
    }
    if (usrptr->flags&INJOIP) {
        if (usrptr->flags&ABOIP) {
            switch (usrptr->substt) {
            case RDFILE:
                closefile(&sasusr->fp);
                showprompt(isgameop() ? SASPMTS : SASPMTU);
                break;
            case RNKOUT:
                showprompt(RNKPMT);
                break;
            case WAITEG:
            case PAUSE:
                break;
            default:
                showprompt(usrptr->substt);
                break;
            }
        } else {
            switch (usrptr->substt) {
            default:
                showprompt(usrptr->substt);
                break;
            case WAITEG:
            case PAUSE:
                break;
            }
        }
    } else {
        switch (usrptr->substt) {
        case RDFILE:
            btuclo(usrnum);
            closefile(&sasusr->fp);
            showprompt(isgameop() ? SASPMTS : SASPMTU);
            break;
        case RNKOUT:
            btuclo(usrnum);
            showprompt(RNKPMT);
            break;
        case PAUSE:
            rstrxf();
            showprompt(isgameop() ? SASMNUS : SASMNUU);
            break;
        case CCHFST:
            startgenerator();
            break;
        case INGAME:
            gotcommand();
            break;
        default:
            do {
                bgncnc();
                if (margc==0) {
                    switch (usrptr->substt) {
                    default:
                        if (sasusr->deflt!=0) {
                            input[0]=sasusr->deflt;
                            input[1]=0;
                            margv[0]=input;
                            margn[0]=&input[1];
                            margc=1;
                            inplen=1;
                            bgncnc();
                        } else {
                            showprompt(usrptr->substt);
                        }
                        break;
                    }
                } else if (sameto("?",nxtcmd)) {
                    switch (usrptr->substt) {
                    case SASPMTU:
                    case SASPMTS:
                        showprompt(isgameop() ? SASMNUS : SASMNUU);
                        break;
                    case RNKPMT:
                        showprompt(RNKMNU);
                        break;
                    default:
                        showprompt(usrptr->substt);
                        break;
                    }
                    cncall();
                } else if (sameas("x",nxtcmd)) {
                    switch (usrptr->substt) {
                    case SASPMTU:
                    case SASPMTS:
                        xprfmsg(EXISAS);
                        sasusr->flags|=USF_DONE;
                        break;
                    default:
                        showprompt(isgameop() ? SASPMTS : SASPMTU);
                        break;
                    }
                    cncall();
                } else {
                    switch (usrptr->substt) {
                    case 0:
                        cncchr();
                        showintro();
                        if (!hasmkey(4)) {
                            break;
                        }
                        sasusr->flags|=USF_PLAY;
                        if (!hasmkey(6)) {
                            break;
                        }
                        sasusr->flags|=USF_SPEAK;
                        break;
                    case SASPMTU:
                    case SASPMTS:
                        mainmenu();
                        break;
                    case RNKPMT:
                        rankmenu();
                        break;
                    case DSTXCH:
                        destroychar();
                        break;
                    case CHSNAM:
                        entername();
                        break;
                    default:
                        fatalmsg("Sub-state Error");
                        break;
                    }
                }
            } while (!endcnc());
            break;
        case EDITOR:
        case WAITEG:
        case GENCHR:
            break;
        }
    }
    xprf("");
    outprf(usrnum);
    return(!(sasusr->flags&USF_DONE));
}

void showintro(void)
{
    int n;
    int i;
    int height;
    char *s;

    if (usaptr->ansifl&1) {
        if (morcnc()!=0) {
            showprompt(isgameop() ? SASMNUS : SASMNUU);
        } else {
            ansirstrxf();
            btuxmt(usrnum,"\x1b[2J");
            xprfmsg(HELLO);
            showhello();
            xprfmsg(DSPVER,reglabel());
            i=0;
            for (s=prfbuf;*s!=0;s++) {
                if (*s=='\r') {
                    i++;
                }
            }
            n=strlen(prfbuf)+1;
            if ((height=usaptr->scnbrk)==2) {
                height=24;
            }
            i=(min(height,24)-i)/2;
            i--;
            if (i>0 && n+i<outbsz) {
                movmem(prfbuf,prfbuf+i,n);
                setmem(prfbuf,i,'\r');
            }
            prfptr=prfbuf+strlen(prfbuf);
            showprompt(PAUSE);
            cncall();
        }
    } else {
        xprfmsg(HELLO);
        xprfmsg(DSPVER,reglabel());
        showhello();
        showprompt(isgameop() ? SASMNUS : SASMNUU);
    }
}

void showhello(void)
{
    char *line;
    char *s;
    char c;

    if (misc->hello[0]!='0') {
        xprf("\r");
        line=s=misc->hello;
        while (*s!=0) {
            while (*s!='\r' && *s!=0) {
                s++;
            }
            c=*s;
            *s=0;
            xprf("\x1b[%dC%s\r",(80-strlen(line))/2,line);
            *s=c;
            if (c==0) {
                break;
            }
            s++;
            line=s;
        }
    }
}

void showprompt(int msg)
{
    char *s;
    char c;

    setinputlen(msg);
    switch (msg) {
    case SASMNUU:
    case SASMNUS:
        if (usrptr->substt!=0) {
            xprfmsg(MNUHDR);
        }
        xprfmsg(msg,misc->flags&1 ? schstg : "");
        msg=isgameop() ? SASPMTS : SASPMTU;
        break;
    case RNKMNU:
        xprfmsg(msg,topplayer(1),topplayer(2),topplayer(3),topplayer(4));
        msg=RNKPMT;
        break;
    case PAUSE:
        sasusr->count=hmdtim;
        break;
    default:
        xprfmsg(msg);
        break;
    }
    usrptr->substt=msg;
    sasusr->deflt=0;
    if (prfptr>prfbuf) {
        s=prfptr-1;
        if (!isspace(c=*s) && *s!=':' && *s!='\b') {
            sasusr->deflt=c;
            *s=0;
        }
    }
}

void setinputlen(int state)
{
    switch (state) {
    case CHSNAM:
        btumil(usrnum,20);
        return;
    default:
        btumil(usrnum,127);
        return;
    }
}

void mainmenu(void)
{
    int c;

    switch (c=cncchr()) {
    case 'I':
        if ((sasusr->fp=showopen("LOGSAS.INS"))!=NULL) {
            showprompt(RDFILE);
            cncall();
            break;
        }
        msgreprompt(INSFNF);
        break;
    case 'R':
        showprompt(RNKMNU);
        break;
    case 'C':
        if (!mayplay()) {
            break;
        }
        if (loaduser()) {
            showprompt(DSTXCH);
            break;
        }
        startgenerator();
        break;
    case 'P':
        if (!mayplay()) {
            break;
        }
        if (!loaduser() || isdead(sasplr) || sasplr->flags&PLF_DELETE) {
            showprompt(CCHFST);
            break;
        }
        if (demochk(usrnum) && sasplr->level>1) {
            msgreprompt(DEMOVR);
            break;
        }
        waittoenter();
        break;
    default:
        if (sysopoption(c)) {
            break;
        }
        msgreprompt(*nxtcmd==0 ? BADSEL : BADCMD,c);
        break;
    }
}

int mayplay(void)
{
    if (!(sasusr->flags&USF_PLAY)) {
        msgreprompt(NOGACS);
        return(0);
    }
    if (regedition>0 && countplayers()>=regedition) {
        msgreprompt(PLRLIM);
        return(0);
    }
    return(1);
}

int sysopoption(int c)
{
    if (isgameop()) {
        switch (c) {
        case 'M':
            showprompt(EDITOR);
            outprf(usrnum);
            cncall();
            movmem(misc->hello,hellobuf,HELLOSIZ);
            bgnedt(HELLOSIZ,hellobuf,0,NULL,hellodone,0);
            return(1);
        }
    }
    return(0);
}

void rankmenu(void)
{
    int n;

    switch (n=cncchr()) {
    case 'F':
        startranking(1);
        break;
    case 'M':
        startranking(2);
        break;
    case 'C':
        startranking(3);
        break;
    case 'T':
        startranking(4);
        break;
    default:
        msgreprompt(*nxtcmd==0 ? BADSEL : BADCMD,n);
        break;
    }
}

char *topplayer(int cls)
{
    struct rankkey key;

    setbtv(userbb);
    key.cls=cls+1;
    key.exp=0L;
    if (obtbtv((char *)userbuf,(char *)&key,2,9)) {
        if (qnpbtv(57)) {
            gabbtv((char *)userbuf,absbtv(),2);
            if (userbuf->plr.class==cls) {
                return(spr2(userbuf->plr.name));
            }
        }
    } else if (obtbtv((char *)userbuf,NULL,2,13) && userbuf->plr.class==cls) {
        return(spr2(userbuf->plr.name));
    }
    return("");
}

void startranking(int cls)
{
    char *s;

    if (strlen(topplayer(cls))) {
        sasusr->rnkpos=absbtv();
        sasusr->count=0;
        s=spr2(classes[cls-1].name);
        *s=toupper(*s);
        xprfmsg(RNKHDR,s);
        showprompt(RNKOUT);
        btuinj(usrnum,240);
        cncall();
    } else {
        msgreprompt(NORAVL);
    }
}

int rankpage(void)
{
    int room;
    char *s;
    struct sasplr *plr;

    if ((room=btuoba(usrnum))>outbsz/2) {
        clrprf();
        s=prfptr;
        plr=&userbuf->plr;
        setbtv(userbb);
        do {
            if (aabbtv((char *)userbuf,sasusr->rnkpos,2)) {
                xprfmsg(RNKLIN,++sasusr->count,plr,plr->level,racename(plr,0,1),totalexp(plr));
                room=room-strlen(s);
                s=prfptr;
                if (sasusr->count>=9999) {
                    return(0);
                }
                if (!anpbtv((char *)userbuf,7)) {
                    return(0);
                }
                if (plr->class!=userbuf->plr.class) {
                    return(0);
                }
                sasusr->rnkpos=absbtv();
            } else {
                return(0);
            }
        } while (room>outbsz/2);
        outprf(usrnum);
    }
    btuinj(usrnum,240);
    return(1);
}

void destroychar(void)
{
    switch (cncyesno()) {
    case 'Y':
        setmem((char *)sasplr,sizeof(struct sasplr),0);
        startgenerator();
        break;
    case 'N':
        showprompt(isgameop() ? SASPMTS : SASPMTU);
        break;
    default:
        msgreprompt(YONANS);
        break;
    }
}

void startgenerator(void)
{
    int field;

    newplayer();
    sasusr->svflags=usrptr->flags;
    usrptr->flags|=NOINJO|NOGLOB;
    ansirstrxf();
    btucmd(usrnum,"[");
    btuchi(usrnum,generatorinput);
    usrptr->substt=GENCHR;
    sasusr->swapfld=-1;
    sasusr->flags&=~(USF_ENTER|USF_NEXT);
    xprfmsg(CGSHDR);
    field=GEN_RACE;
    while (field<=GEN_STATS+6) {
        drawgenfield(0,field);
        field++;
    }
    drawgenfield(1,23);
    cncall();
}

int generatorkey(void)
{
    int field;
    int cls;
    int i;
    int j;
    int n;

    cls=sasusr->genfld;
    field=abs(cls);
    drawgenfield(0,field);
    if (!(sasusr->flags&(USF_ENTER|USF_NEXT))) {
        if (cls<0) {
            cls=field;
            cls--;
        } else {
            cls++;
        }
    }
    if (field>=GEN_RACE && field<=GEN_RACE+4) {
        if (sasusr->flags&USF_ENTER) {
            field=sasplr->race;
            sasplr->race=cls;
            drawgenfield(0,field);
            drawgenfield(0,cls);
        }
        if (sasusr->flags&USF_NEXT) {
            cls=sasplr->sex+(GEN_SEX-1);
        } else if (cls<GEN_RACE) {
            cls=GEN_RACE+4;
        } else if (cls>GEN_RACE+4) {
            cls=GEN_RACE;
        }
    } else if (field>=GEN_SEX && field<=GEN_SEX+1) {
        if (sasusr->flags&USF_ENTER) {
            field=sasplr->sex+(GEN_SEX-1);
            sasplr->sex=cls-(GEN_SEX-1);
            drawgenfield(0,field);
            drawgenfield(0,cls);
        }
        if (sasusr->flags&USF_NEXT) {
            cls=sasplr->align+GEN_ALIGN;
        } else if (cls<GEN_SEX) {
            cls=GEN_SEX+1;
        } else if (cls>GEN_SEX+1) {
            cls=GEN_SEX;
        }
    } else if (field>=GEN_ALIGN && field<=GEN_ALIGN+2) {
        if (sasusr->flags&USF_ENTER) {
            field=sasplr->align+GEN_ALIGN;
            sasplr->align=cls-GEN_ALIGN;
            drawgenfield(0,field);
            drawgenfield(0,cls);
        }
        if (sasusr->flags&USF_NEXT) {
            cls=GEN_SWAP;
        } else if (cls<GEN_ALIGN) {
            cls=GEN_ALIGN+2;
        } else if (cls>GEN_ALIGN+2) {
            cls=GEN_ALIGN;
        }
    } else if (field>=GEN_SWAP && field<=GEN_SWAP+6) {
        if (sasusr->flags&USF_ENTER) {
            if (sasusr->swapfld>=0) {
                i=field-GEN_SWAP;
                j=sasusr->swapfld-GEN_SWAP;
                sasusr->swapfld=-1;
                n=sasplr->stats[i];
                sasplr->stats[i]=sasplr->stats[j];
                sasplr->stats[j]=n;
                drawgenfield(0,field);
                drawgenfield(0,i+GEN_STATS);
                if (i!=j) {
                    drawgenfield(0,j+GEN_SWAP);
                    drawgenfield(0,j+GEN_STATS);
                }
            } else {
                sasusr->swapfld=field;
                drawgenfield(1,field);
            }
        } else if (sasusr->flags&USF_NEXT && sasusr->swapfld<0) {
            cls=sasplr->class+(GEN_CLASS-1);
        } else if (cls<GEN_SWAP) {
            cls=GEN_SWAP+6;
        } else if (cls>GEN_SWAP+6) {
            cls=GEN_SWAP;
        }
    } else if (field>=GEN_CLASS && field<=GEN_CLASS+3) {
        if (sasusr->flags&USF_ENTER) {
            field=sasplr->class+(GEN_CLASS-1);
            sasplr->class=cls-(GEN_CLASS-1);
            drawgenfield(0,field);
            drawgenfield(0,cls);
        }
        if (sasusr->flags&USF_NEXT) {
            cls=GEN_ACCEPT;
        } else if (cls<GEN_CLASS) {
            cls=GEN_CLASS+3;
        } else if (cls>GEN_CLASS+3) {
            cls=GEN_CLASS;
        }
    } else if (field==GEN_ACCEPT) {
        cls=field;
        if (sasusr->flags&USF_ENTER) {
            endgenerator();
            return(0);
        }
        if (sasusr->flags&USF_NEXT) {
            cls=GEN_ROLL;
        }
    } else if (field==GEN_ROLL) {
        cls=field;
        if (sasusr->flags&USF_ENTER) {
            rollstats();
            i=GEN_STATS;
            while (i<=GEN_STATS+6) {
                drawgenfield(0,i);
                i++;
            }
        } else if (sasusr->flags&USF_NEXT) {
            cls=GEN_SELECT;
        }
    } else if (field==GEN_SELECT) {
        cls=field;
        if (sasusr->flags&USF_ENTER) {
            cls=sasplr->race;
        } else if (sasusr->flags&USF_NEXT) {
            cls=GEN_ACCEPT;
        }
    }
    sasusr->flags&=~(USF_ENTER|USF_NEXT);
    drawgenfield(1,cls);
    return(1);
}

char *genbuttons[3] = {
  "ACCEPT",
  "ROLL",
  "SELECT"
};

void drawgenfield(int cursor,int field)
{
    int row;
    int i;
    char *s;
    int fg;
    int bg;
    int col;
    int framed=1;
    int top=5;
    int selected=0;

    if (cursor!=0) {
        fg=11;
        bg=5;
        sasusr->genfld=field;
    } else {
        fg=13;
        bg=0;
    }
    if (field>=GEN_RACE && field<=GEN_RACE+4) {
        s=races[field-1].name;
        row=top+field-1;
        col=20;
        if (sasplr->race==field) {
            selected=1;
        }
    } else if (field>=GEN_SEX && field<=GEN_SEX+1) {
        i=field-5;
        s=sexnames[i];
        row=top+i+5;
        col=20;
        if (sasplr->sex==i) {
            selected=1;
        }
    } else if (field>=GEN_ALIGN && field<=GEN_ALIGN+2) {
        i=field-8;
        s=alignnames[i];
        row=top+i+9;
        col=20;
        if (sasplr->align==i) {
            selected=1;
        }
    } else if (field>=GEN_SWAP && field<=GEN_SWAP+6) {
        i=field-GEN_SWAP;
        s=statnames[i];
        row=top+i;
        col=54;
        if (sasusr->swapfld==field) {
            selected=1;
        }
    } else if (field>=GEN_CLASS && field<=GEN_CLASS+3) {
        i=field-17;
        s=classes[i-1].name;
        row=top+i+7;
        col=54;
        if (sasplr->class==i) {
            selected=1;
        }
    } else if (field>=GEN_ACCEPT && field<=GEN_SELECT) {
        i=field-22;
        s=genbuttons[i];
        row=top+14;
        col=i*10+26;
    } else if (field>=GEN_STATS && field<=GEN_STATS+6) {
        i=field-25;
        s=spr2("%2d",sasplr->stats[i]);
        fg=15;
        bg=0;
        row=top+i;
        col=70;
        framed=0;
    }
    if (selected) {
        fg=15;
        s=spr2("[%s]",s);
    } else if (cursor!=0) {
        s=spr2(">%s<",s);
    } else if (framed) {
        s=spr2(" %s ",s);
    }
    xprf("\x1b[%d;%dH",row,col-1);
    xprf("\x1b[0;");
    if (fg>7) {
        xprf("1;");
    }
    xprf("%d;%dm",fg%8+30,bg+40);
    xprf("%s",s);
    if (cursor!=0) {
        xprf("\x1b[%d;%dH",row,col);
    }
}

void endgenerator(void)
{
    int n;
    int intel;
    int pers;

    setpts(sasplr,PTS_HIT,rollhits(sasplr,1),1);
    setpts(sasplr,PTS_ENDUR,percent(150,sasplr->stats[STA_STR]),1);
    switch (sasplr->class) {
    case CLS_MAGE:
        setpts(sasplr,PTS_MAGIC,(intel=sasplr->stats[STA_INT]-6)<1 ? 1 : intel,1);
        break;
    case CLS_CLERIC:
        setpts(sasplr,PTS_MAGIC,(pers=sasplr->stats[STA_PER]-6)<1 ? 1 : pers,1);
        break;
    }
    n=19;
    while (n<=24) {
        xprf("\x1b[%d;1H\x1b[K",n);
        n++;
    }
    stansi();
    rstrxf();
    usrptr->flags=sasusr->svflags;
    btuchi(usrnum,NULL);
    showprompt(CHSNAM);
}

void entername(void)
{
    char *s;
    int count;
    int i;
    int error;

    error=0;
    count=0;
    xprf("\x1b[s");
    for (i=21;i<=24;i++) {
        xprf("\x1b[%d;1H\x1b[K",i);
    }
    xprf("\x1b[u");
    stzcpy(s=sasplr->name,cncall(),21);
    for (;*s!=0;s++) {
        if (!isalpha(*s) && *s!=' ') {
            error=1;
            break;
        }
        if (isalpha(*s)) {
            count++;
            if (!isgameop()) {
                if (count==1) {
                    *s=toupper(*s);
                } else {
                    *s=tolower(*s);
                }
            }
        } else {
            if (count<2) {
                error=2;
                break;
            }
            count=0;
        }
    }
    if (error==1) {
        msgreprompt(NAMERR);
    } else if (error==2) {
        msgreprompt(WRDSHT);
    } else if (strlen(sasplr->name)<3) {
        msgreprompt(NAMSHT);
    } else if (nametaken()) {
        msgreprompt(NAMRES);
    } else {
        startequipment();
        saveuser();
        waittoenter();
    }
}

int nametaken(void)
{
    setbtv(userbb);
    if (obtbtv((char *)userbuf,(char *)sasplr,1,5) && !sameas((char *)usaptr,(char *)userbuf)) {
        return(1);
    }
    setbtv(accbb);
    if (!sameas((char *)sasplr,(char *)usaptr) && qrybtv((char *)sasplr,0,55)) {
        return(1);
    }
    if (!isgameop()) {
        if (find_item_type((char *)sasplr,1)) {
            return(1);
        }
        if (find_npc_type((char *)sasplr,1)) {
            return(1);
        }
    }
    return(0);
}

void startequipment(void)
{
    switch (sasplr->class) {
    case CLS_MAGE:
    case CLS_CLERIC:
        giveitem(ITM_ROBE,1,&sasplr->robe);
        giveitem(ITM_STAFF,1,sasplr->hands);
        giveitem(ITM_SPELLBOOK,1,&sasplr->hands[1]);
        sasplr->hands[1].owner=sasplr->id;
        learnspell(sasplr,0);
        learnspell(sasplr,sasplr->class==CLS_MAGE ? 1 : 15);
        break;
    case CLS_THIEF:
        giveitem(ITM_LEATHER,1,&sasplr->armor);
        giveitem(ITM_DAGGER,1,sasplr->hands);
        break;
    default:
        giveitem(ITM_LEATHER,1,&sasplr->armor);
        giveitem(ITM_SHORTSWORD,1,sasplr->hands);
        break;
    }
}

void giveitem(int type,int qty,struct sasitem *item)
{
    makeitem(type,qty,item);
    item->flags|=ITF_WORTHLESS;
}

int hellodone(int flags)
{
    int n;
    char *s;

    setmbk(sasmb);
    usrptr->state=sasstate;
    pointself(usrnum);
    if (!(flags&0x100)) {
        s=hellobuf;
        n=HELLOSIZ;
        while (*s=='\r') {
            s++;
            n--;
        }
        setmem(misc->hello,HELLOSIZ,0);
        movmem(s,misc->hello,n);
        savemisc();
        xprfmsg(HLOSAV);
    }
    showprompt(isgameop() ? SASPMTS : SASPMTU);
    outprf(usrnum);
    return(1);
}

void waittoenter(void)
{
    btulok(usrnum,1);
    showprompt(WAITEG);
    cncall();
}

void entergame(void)
{
    channels[nplayers]=usrnum;
    nplayers++;
    btulok(usrnum,0);
    ansirstrxf();
    btucmd(usrnum,"[");
    usrptr->substt=INGAME;
    sasusr->lastitm=0;
    sasusr->out[0]=0;
    setmem((char *)sasusr->terrain,sizeof(sasusr->terrain),0);
    sasplr->flags&=~(PLF_HIDDEN|PLF_NOCKED);
    sasusr->flags|=USF_NEWTIME;
    if (misc->flags&1) {
        sasusr->flags|=USF_SURCHG;
        usrptr->crdrat+=surchg;
    }
    sasplr->chan=usrnum;
    cure(sasplr,CND_STUNNED);
    forgetready(sasplr);
    if (isgameop()) {
        sasplr->flags|=PLF_NOHARM;
    }
    xprfmsg(RUMBLE);
    tellall(sasplr);
    redraw();
    notice(GHELLO,reglabel());
    if (sasusr->flags&USF_NEWPLR) {
        sasusr->flags&=~USF_NEWPLR;
        xprfmsg(WELCOM,sasplr);
    } else {
        xprfmsg(WLCBAC,sasplr);
    }
    describeplace(sasplr);
    if (outdoors(sasplr)) {
        describesky(sasplr,0);
    }
    tellmsg(TYPQFH);
    if (sasusr->flags&USF_SURCHG) {
        tellmsg(SCNOTE,surchg);
    }
    resetinput(usrnum);
    btuchi(usrnum,gameinput);
}

void leavegame(void)
{
    int i;

    endspells(sasplr);
    dropcorpses();
    if (sasplr->flags&PLF_DELETE) {
        scatter(sasplr);
    }
    saveuser();
    btuchi(usrnum,NULL);
    btuclo(usrnum);
    resetinput(usrnum);
    stansi();
    rstrxf();
    if (sasusr->flags&USF_SURCHG) {
        sasusr->flags&=~USF_SURCHG;
        usrptr->crdrat-=surchg;
    }
    for (i=0;i<nplayers;i++) {
        if (channels[i]==usrnum) {
            if (--nplayers<=i) {
                break;
            }
            movmem((char *)&channels[i+1],(char *)(channels+i),(nplayers-i)<<1);
            break;
        }
    }
    showprompt(isgameop() ? SASMNUS : SASMNUU);
}

void dropcorpses(void)
{
    int i;
    struct sasitem *item;

    for (i=0;i<=LEFTHAND;i++) {
        item=&sasplr->hands[i];
        if (!iscorpse(item->type)) {
            continue;
        }
        item->owner=0L;
    }
}

void newplayer(void)
{
    if (++misc->lastid<0L) {
        misc->lastid=1L;
    }
    savemisc();
    setbtv(userbb);
    if (qrybtv((char *)usaptr,0,55)) {
        setmem((char *)sasplr,sizeof(struct sasplr),0);
    } else {
        setmem((char *)sasusr,USRRECLEN,0);
        movmem((char *)usaptr,(char *)sasusr,30);
    }
    sasplr->id=misc->lastid;
    sasplr->sex=usaptr->sex=='M' ? 1 : 2;
    sasplr->race=RAC_HUMAN;
    sasplr->class=CLS_FIGHTER;
    sasplr->align=ALN_GOOD;
    sasplr->x=90;
    sasplr->y=44;
    sasplr->z=0;
    sasplr->facing=1;
    sasplr->gold=1L;
    sasplr->level=1;
    sasusr->opts|=OPT_COLOR;
    sasusr->flags|=USF_NEWPLR;
    rollstats();
}

void rollstats(void)
{
    int i;

    for (i=0;i<NSTATS;i++) {
        sasplr->stats[i]=dice(3,8);
    }
}

int loaduser(void)
{
    setbtv(userbb);
    if (obtbtv((char *)sasusr,(char *)usaptr,0,5)) {
        return(1);
    }
    return(0);
}

void saveuser(void)
{
    setbtv(userbb);
    if (obtbtv(NULL,(char *)usaptr,0,5)) {
        updbtv((char *)sasusr);
        return;
    }
    insbtv((char *)sasusr);
}

void savemisc(void)
{
    setbtv(miscbb);
    getbtv(NULL,(char *)misc,0,5);
    updbtv((char *)misc);
}

int isgameop(void)
{
    if (usrptr->flags&MASTER) {
        return(1);
    }
    if (gopkey!=NULL && haskey(gopkey)) {
        return(1);
    }
    return(0);
}

int inmodule(int chan)
{
    if (user[chan].class==6 && user[chan].state==sasstate) {
        othusn=chan;
        othusp=&user[othusn];
        othuap=uacoff(othusn);
        return(1);
    }
    return(0);
}

int setother(int who)
{
    if (who<0) {
        othusr=NULL;
        othplr=plrof(who);
        return(1);
    }
    if (inmodule(who) && othusp->substt==INGAME) {
        othusr=usrof(who);
        othplr=&othusr->plr;
        return(1);
    }
    return(0);
}

struct sasusr *usrof(int who)
{
    if (who<0) {
        return(NULL);
    }
    return((struct sasusr *)vdaoff(who));
}

struct sasplr *plrof(int who)
{
    if (who<0) {
        return(npcchar(who));
    }
    return(&usrof(who)->plr);
}

void pointother(int who)
{
    othusr=usrof(who);
    othplr=plrof(who);
}

void pointself(int who)
{
    sasusr=usrof(who);
    sasplr=plrof(who);
    if (who>=0) {
        curusr(who);
    }
}

void sasstsrou(void)
{
    switch (status) {
    case 240:
        setmbk(sasmb);
        pointself(usrnum);
        switch (usrptr->substt) {
        case RDFILE:
            if (!showpage(&sasusr->fp)) {
                showprompt(isgameop() ? SASPMTS : SASPMTU);
                outprf(usrnum);
            }
            return;
        case RNKOUT:
            if (!rankpage()) {
                showprompt(RNKPMT);
                outprf(usrnum);
            }
            return;
        case GENCHR:
            generatorkey();
            outprf(usrnum);
            sasusr->flags&=~USF_WAKE;
            return;
        }
        break;
    }
    dfsthn();
}

int sasinjrou(void)
{
    if (setother(othusn)) {
        sendto(othplr);
    } else {
        dftinj();
    }
    return(1);
}

void eachsecond(void)
{
    long t;
    long n;

    seconds++;
    setmbk(sasmb);
    intropauses();
    checksurcharge();
    if (seconds%rndtim==0) {
        t=clock();
        rounds++;
        takeactions();
        endround();
        spawnround();
        if (rounds%30==0) {
            growtreasure();
        }
        n=clock();
        roundtime=(roundtime+(n-t))/2L;
    }
    rtkick(1,eachsecond);
}

void growtreasure(void)
{
    int x;
    int y;
    int z;
    int n;
    struct sasitem item;

    if (maxtreasure/4>ntreasure) {
        switch (dice(2,6)) {
        case 2:
        case 12:
            x=rndint(1,maphdr->width);
            y=rndint(1,maphdr->height);
            z=rndint(0-maphdr->below,maphdr->levels-maphdr->below);
            if (!geticon(0,x,y,z) || playernear(x,y,z)) {
                break;
            }
            switch (n=rndint(1,numitmt())) {
            case ITM_SILVER:
            case ITM_GOLD:
                makeitem(n,1,&item);
                dropat(NULL,x,y,z,&item,1);
                break;
            default:
                makeitem(n,1,&item);
                switch (items[n].kind) {
                case ITK_SCROLL:
                    if (!iswater(x,y,z)) {
                        dropat(NULL,x,y,z,&item,1);
                    }
                    break;
                case ITK_GEM:
                    if (itemvalue(&item)>100L && rndint(1,100)<95) {
                        break;
                    }
                case ITK_POTION:
                    dropat(NULL,x,y,z,&item,1);
                    break;
                }
                break;
            }
            break;
        default:
            growmushrooms();
            break;
        }
    }
}

void growmushrooms(void)
{
    int i;
    int x;
    int n;
    int y;
    int z;
    struct sasitem item;

    i=0;
    do {
        mushptr=&mushlands[i];
        if (mushptr->count<mushptr->max) {
            x=rndint(mushptr->x1,mushptr->x2);
            y=rndint(mushptr->y1,mushptr->y2);
            z=mushptr->z;
            switch (geticon(0,x,y,z)) {
            case ICO_TREE1:
            case ICO_TREE2:
            case ICO_TREE3:
                if (!wildmushrooms(x,y,z)) {
                    n=mushptr->bunch;
                    if (mushptr->count+n>mushptr->max) {
                        n=mushptr->max-mushptr->count;
                    }
                    n=rndint(1,n);
                    mushptr->count+=n;
                    makeitem(mushptr->type,n,&item);
                    item.flags|=ITF_WILD;
                    dropat(NULL,x,y,z,&item,1);
                }
                break;
            }
        }
        i++;
    } while (i<NMUSHLAND);
}

int ismushroom(int type)
{
    int i;

    for (i=0;i<NMUSHLAND;i++) {
        mushptr=&mushlands[i];
        if (mushptr->type==type) {
            return(1);
        }
    }
    return(0);
}

int wildmushrooms(int x,int y,int z)
{
    int i;
    int j;
    int n;

    n=0;
    if ((i=firsttreasure(x,y,z,1))>=0) {
        trsptr=treasures+i;
        while (trsptr->x==x && trsptr->y==y && trsptr->z==z) {
            for (j=0;j<NMUSHLAND;j++) {
                if (mushlands[j].type!=trsptr->item.type || !(trsptr->item.flags&ITF_WILD)) {
                    continue;
                }
                n+=trsptr->item.qty;
            }
            if (++i>=ntreasure) {
                break;
            }
            trsptr++;
        }
    }
    return(n);
}

void intropauses(void)
{
    int chan;

    for (chan=0;nterms>chan;chan++) {
        if (!inmodule(chan) || othusp->substt!=PAUSE) {
            continue;
        }
        pointself(chan);
        if (--sasusr->count>0) {
            continue;
        }
        showprompt(isgameop() ? SASMNUS : SASMNUU);
        outprf(usrnum);
        rstrxf();
    }
}

int whois(int n)
{
    if (n<0) {
        return(n);
    }
    return(channels[n]);
}

void ordercharacters(void)
{
    int place;
    int nfirst;
    int i;
    int who;
    int stat;
    struct turn *slot;

    nfirst=0;
    setmem((char *)turns,maxchars<<2,0);
    for (i=nnpcs,i=-i;i<nplayers;i++) {
        pointself(who=whois(i));
        if (resists(sasplr,0)) {
            place=rndint(0,nfirst++);
            slot=turns+place;
        } else {
            stat=getstat(sasplr,STA_SPEED);
            place=nfirst;
            slot=turns+place;
            for (;place<maxchars;place++,slot++) {
                if (slot->who==0 || slot->speed<stat) {
                    break;
                }
            }
        }
        if (slot->who!=0) {
            movmem((char *)slot,(char *)(slot+1),(maxchars-(place+1))<<2);
        }
        slot->who=who<0 ? who : who+1;
        slot->speed=stat;
        if (!isplayer(sasplr)) {
            continue;
        }
        sasusr->flags&=~(USF_PROMPT|USF_SWIM);
        if (sasusr->msgtime>0 && --sasusr->msgtime==0) {
            sasusr->flags|=USF_NEWMSG;
        }
        if (sasusr->fought>0) {
            sasusr->fought--;
        }
        applysurcharge();
    }
}

void takeactions(void)
{
    int who;
    int i;

    i=0;
    fxround();
    spellround();
    ordercharacters();
    while ((who=turns[i++].who)!=0) {
        if (who<0) {
            pointself(who);
            npcaction();
            continue;
        }
        pointself(who-1);
        nextcommand();
    }
}

void endround(void)
{
    int i;
    int chan;

    i=0;
    passtime();
    closedoors();
    while ((chan=turns[i++].who)!=0) {
        pointself(chan<0 ? chan : chan-1);
        if (isdead(sasplr)) {
            if (sasplr->dead>0) {
                sasplr->dead--;
            }
        } else if (!deathchecks()) {
            growolder(sasplr,1);
            sinkorfall();
            if (isplayer(sasplr) && xpawrd>0 && rounds%xpawdp==0) {
                sasplr->exp+=xpawrd;
            }
            if (hprcvp>0 && rounds%hprcvp==0) {
                restabit();
            }
            if (!numready(sasplr) && rounds%mprcvp==0) {
                restorepts(sasplr,PTS_MAGIC,1);
            }
        }
        if (!isplayer(sasplr)) {
            continue;
        }
        telltime();
        updatestatus(0);
    }
    for (chan=0;nterms>chan;chan++) {
        if (!inmodule(chan) || othusp->substt!=WAITEG) {
            continue;
        }
        pointself(chan);
        entergame();
    }
    flushoutput();
}

void flushoutput(void)
{
    int n;

    for (n=0;n<nplayers;sasusr->flags&=~USF_MSG,n++) {
        pointself(whois(n));
        updateview();
        if (sasusr->flags&USF_PROMPT) {
            if (sasusr->flags&USF_WAKE) {
                outstr(usrnum,spr("\x1b[%d;%dH",21,1));
                setcolor(usrnum,pmtcol);
                outstr(usrnum,"\x1b[K");
                xprf("!");
                sasusr->inpcol=strlen(prfbuf)-1;
                outprfbuf(usrnum);
            } else if (sasusr->nqueue>0) {
                outstr(usrnum,spr("\x1b[%d;%dH",21,2));
                setcolor(usrnum,inpcol);
                xprf("%s",sasusr->queue);
                outprfbuf(usrnum);
                outstr(usrnum,spr("\x1b[%d;%dH",21,2));
            } else {
                outstr(usrnum,spr("\x1b[%d;%dH",21,1));
                setcolor(usrnum,pmtcol);
                xprf("%c",pmtchr);
                outprfbuf(usrnum);
                setcolor(usrnum,inpcol);
                outstr(usrnum,"\x1b[K");
                if (sasusr->inpcol>0) {
                    btuinp(usrnum,input);
                    xprf(input);
                    outprfbuf(usrnum);
                }
                sasusr->flags&=~USF_QUIET;
            }
        }
        if (sasusr->out[0]==0) {
            continue;
        }
        if (!(sasusr->flags&USF_PROMPT)) {
            outstr(usrnum,spr("\x1b[%d;%dH",21,sasusr->inpcol+2));
            setcolor(usrnum,inpcol);
        }
        btuxct(usrnum,strlen(sasusr->out),sasusr->out);
        sasusr->out[0]=0;
    }
}

int deathchecks(void)
{
    runconds(sasplr);
    if (isplayer(sasplr) && agegroup(sasplr)==4 && dice(2,6)==2) {
        tellmsg(HRTATK);
        losepts(sasplr,PTS_HIT,sasplr->pts[PTS_HIT][1]/2);
        if (getpts(sasplr,PTS_HIT,0)<=0 || dice(2,6)==2) {
            kill(sasplr,CND_DEAD,DIEOLD);
            sasplr->flags|=PLF_DELETE;
            return(1);
        }
    }
    if ((isplayer(sasplr) || !(othnpc->type->flags&(NTF_SWIMS|NTF_INWATER))) &&
            isunderwater(sasplr->x,sasplr->y,sasplr->z)) {
        if (++sasplr->drown>10) {
            kill(sasplr,CND_DEAD,UDROWN);
            return(1);
        }
        if (sasplr->drown==8) {
            tellmsg(RUNOBR);
        }
    } else {
        sasplr->drown=0;
    }
    if (hasflag(sasplr->x,sasplr->y,sasplr->z,CEL_FIRE)) {
        if (isplayer(sasplr) || !(othnpc->type->flags&NTF_FIREPROOF)) {
            burn(sasplr);
        }
    }
    if (getpts(sasplr,PTS_HIT,0)>0) {
        return(0);
    }
    kill(sasplr,CND_DEAD,UDIED);
    return(1);
}

void checksurcharge(void)
{
    int hour;

    if (surchg!=0 && schbeg!=schend) {
        hour=(now()>>11)&31;
        if (!(misc->flags&1)) {
            if (hour==schbeg) {
                misc->flags|=1;
            }
        } else if (hour==schend) {
            misc->flags&=~1;
        }
    }
}

void applysurcharge(void)
{
    if (sasusr->flags&USF_SURCHG) {
        if (!(misc->flags&1)) {
            sasusr->flags&=~USF_SURCHG;
            usrptr->crdrat-=surchg;
            tellmsg(SCOVER);
        }
    } else if (misc->flags&1) {
        sasusr->flags|=USF_SURCHG;
        usrptr->crdrat+=surchg;
        tellmsg(SCNOTE,surchg);
    }
}

int countplayers(void)
{
    int n;
    int chan;

    n=0;
    for (chan=0;nterms>chan;chan++) {
        if (!inmodule(chan)) {
            continue;
        }
        switch (othusp->substt) {
        case DSTXCH:
        case CCHFST:
        case GENCHR:
        case INGAME:
            n++;
            break;
        }
    }
    return(n);
}

void sashuprou(void)
{
    if (usrptr->state==sasstate) {
        setmbk(sasmb);
        pointself(usrnum);
        closefile(&sasusr->fp);
        btuclo(usrnum);
        if (usrptr->substt==INGAME) {
            if (isdead(sasplr)) {
                if (usrptr->flags&OPCHAT || kilipg) {
                    resurrect();
                } else {
                    sasplr->flags|=PLF_DELETE;
                }
            }
            leavegame();
        }
        clrprf();
    }
}

void sasfinrou(void)
{
    savemisc();
    savemap();
    savetreasure();
    saveshops();
    clsmsg(sasmb);
    clsbtv(userbb);
    clsbtv(miscbb);
    if (mapfp!=NULL) {
        fclose(mapfp);
    }
}
