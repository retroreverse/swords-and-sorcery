/***************************************************************************
 *                                                                         *
 *   SASCSUP.C                                                             *
 *                                                                         *
 *   Support for the commands: splitting a command into words, the         *
 *   picture on the screen, carrying things, the effects on a character,   *
 *   and the descriptions of places and things.                            *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

char wordbuf[79] = {0};

void sascsup(void)
{
}

int nextis(char *words)
{
    if (morcnc()!=0 && startswith(words,nxtcmd)) {
        nxtcmd+=strlen(words);
        morcnc();
        return(1);
    }
    return(0);
}

char *peekword(void)
{
    char *s;
    char *word;

    s=nxtcmd;
    word=getword();
    nxtcmd=s;
    return(word);
}

char *getword(void)
{
    int i=0;

    if (morcnc()) {
        if (isalpha(*nxtcmd)) {
            do {
                wordbuf[i]=*nxtcmd;
                nxtcmd++;
                i++;
            } while (i<NAMELEN && (isalpha(*nxtcmd) || (*nxtcmd=='\'' && isalpha(nxtcmd[1]))));
        } else if (isdigit(*nxtcmd)) {
            do {
                wordbuf[i]=*nxtcmd;
                nxtcmd++;
                i++;
            } while (i<NAMELEN && isdigit(*nxtcmd));
        } else {
            wordbuf[i]=*nxtcmd;
            nxtcmd++;
            i++;
        }
    }
    morcnc();
    wordbuf[i]=0;
    return(wordbuf);
}

int endofcmd(void)
{
    return(!morcnc() || *nxtcmd=='/' || *nxtcmd==';' || sameas("and",peekword()));
}

struct sasdir dirwords[NDIRWORDS] = {
  {"n",1},
  {"north",1},
  {"s",2},
  {"south",2},
  {"e",3},
  {"east",3},
  {"w",4},
  {"west",4},
  {"ne",5},
  {"northeast",5},
  {"nw",6},
  {"northwest",6},
  {"se",7},
  {"southeast",7},
  {"sw",8},
  {"southwest",8},
  {"u",9},
  {"up",9},
  {"d",10},
  {"down",10}
};
char arrows[15] = "^^v><^^vv^v";
int moondays[8] = {0,4,8,12,16,20,24,28};
int moonmsgs[8] = {NEWMOON,WAXCRES,HLFMOON,GIBBOUS,FULMOON,GIBBOUS,HLFMOON,WANCRES};

int anothercmd(void)
{
    while (!endofcmd()) {
        getword();
    }
    if (*nxtcmd==';' || sameas("and",peekword())) {
        getword();
        return(morcnc());
    }
    return(0);
}

int skipto(char *word)
{
    char *s;

    s=nxtcmd;
    while (!endofcmd()) {
        if (sameas(word,peekword())) {
            return(1);
        }
        getword();
    }
    nxtcmd=s;
    return(0);
}

int skippast(char *word)
{
    char *s;

    s=nxtcmd;
    while (morcnc()!=0) {
        if (sameas(word,peekword())) {
            return(1);
        }
        getword();
    }
    nxtcmd=s;
    return(0);
}

int nextisnum(void)
{
    if (!endofcmd()) {
        if (isdigit(*nxtcmd) || (*nxtcmd=='-' && isdigit(nxtcmd[1]))) {
            return(1);
        }
    }
    return(0);
}

int getint(void)
{
    return(getlong());
}

long getlong(void)
{
    int sign;
    long value;

    sign=1;
    value=0L;
    if (nextisnum()) {
        if (*nxtcmd=='-') {
            nxtcmd++;
            sign=-1;
        }
        while (isdigit(*nxtcmd)) {
            value=10L*value+(*nxtcmd-'0');
            nxtcmd++;
        }
        value=value*sign;
    }
    morcnc();
    return(value);
}

int peekdir(void)
{
    int dir;
    char *s;

    s=nxtcmd;
    if ((dir=getdir())>0) {
        nxtcmd=s;
        return(dir);
    }
    return(0);
}

int skiptodir(void)
{
    char *s;
    int dir;

    s=nxtcmd;
    while (!endofcmd()) {
        if ((dir=peekdir())>0) {
            return(dir);
        }
        getword();
    }
    nxtcmd=s;
    return(0);
}

int getdir(void)
{
    int i;

    for (i=0;i<NDIRWORDS;i++) {
        if (nextis(dirwords[i].name)) {
            return(dirwords[i].dir);
        }
    }
    return(0);
}

void clearroute(void)
{
    setmem((char *)route,sizeof(route),0);
}

int getroute(void)
{
    int i;
    int dir;

    clearroute();
    i=0;
    while ((dir=getdir())>0) {
        if (i>=12) {
            continue;
        }
        route[i]=dir;
        i++;
    }
    return(i);
}

void redraw(void)
{
    int n;

    resetcolor(usrnum);
    outstr(usrnum,"\x1b[2J");
    setmem(&sasusr->seen[0].letter,NSEEN*sizeof(struct seen),0);
    setmem(sasusr->viewchr,sizeof(sasusr->viewchr),0);
    setmem(sasusr->viewclr,sizeof(sasusr->viewchr),0);
    if (sasusr->opts&OPT_COLOR) {
        setcolor(usrnum,sflcol);
        printat(1,11,"H");
        printat(3,11,"M");
        printat(5,11,"E");
        outstr(usrnum,spr("\x1b[%d;%dH",1,8));
        setcolor(usrnum,mbocol);
        outstr(usrnum,"\xda");
        for (n=0;n<9;n++) {
            outstr(usrnum,"\xc4\xc4");
        }
        outstr(usrnum,"\xbf");
        for (n=0;n<9;n++) {
            outstr(usrnum,spr("\x1b[%d;%dH",n+2,8));
            outstr(usrnum,"\xb3");
            outstr(usrnum,spr("\x1b[%dC",18));
            outstr(usrnum,"\xb3");
        }
        outstr(usrnum,spr("\x1b[%d;%dH",11,8));
        outstr(usrnum,"\xc0");
        for (n=0;n<9;++n) {
            outstr(usrnum,"\xc4\xc4");
        }
        outstr(usrnum,"\xd9");
    }
    setcolor(usrnum,sflcol);
    printat(1,23,"RH");
    printat(36,23,"XP");
    printat(50,23,"LV");
    printat(58,23,"EN    /");
    printat(70,23,"HP    /");
    printat(1,24,"LH");
    printat(36,24,"GP");
    printat(50,24,"CO");
    printat(70,24,"MP    /");
    updatestatus(1);
    drawhand(sasplr,0);
    drawhand(sasplr,1);
    sasusr->msgtime=0;
    sasusr->msgrow=0;
}

void updateview(void)
{
    int col;
    int row;
    char c;
    char ch;
    char *s;
    int i;
    int x;
    int y;
    int j;
    int icon;
    int color1;
    int color2;
    int skipped;
    struct seen *line;
    int n;

    updateseen();
    for (row=9;row>0;row--) {
        skipped=-1;
        y=row+sasplr->y-5;
        for (col=1;col<=9;col++) {
            x=col+sasplr->x-5;
            color1=7;
            color2=7;
            if (cansquare(sasplr,x,y,sasplr->z,sasplr->plane) &&
                    (icon=geticon(1,x,y,sasplr->z))>0) {
                s=iconpicture(icon,cellflags,&color1,&color2);
                ch=*s;
                s++;
                c=*s;
                for (i=0,line=sasusr->seen;i<NSEEN;i++,line++) {
                    if (isalpha(line->letter) && viewcol(sasplr,line->plr->x)==col &&
                            viewrow(sasplr,line->plr->y)==row) {
                        ch=line->letter;
                        color1=(color1&0xf0)+oppcol;
                        break;
                    }
                }
                if (firsttreasure(x,y,sasplr->z,0)>=0) {
                    c=trsicn;
                    color2=(color2&0xf0)+trscol;
                }
            } else {
                ch=' ';
                c=' ';
            }
            if (row==5 && col==5) {
                ch=arrows[sasplr->facing];
                color1=(color1&0xf0)+plrcol;
            }
            n=(col-1)<<1;
            j=row-1;
            if (sasusr->viewchr[j][n]!=ch || sasusr->viewchr[j][n+1]!=c ||
                    sasusr->viewclr[j][n]!=color1 || sasusr->viewclr[j][n+1]!=color2) {
                sasusr->viewchr[j][n]=ch;
                sasusr->viewclr[j][n]=color1;
                sasusr->viewchr[j][n+1]=c;
                sasusr->viewclr[j][n+1]=color2;
                if (skipped<0) {
                    outstr(usrnum,spr("\x1b[%d;%dH",9-row+2,n+9));
                } else if (skipped>0) {
                    outstr(usrnum,spr("\x1b[%dC",skipped));
                }
                skipped=0;
                setcolor(usrnum,color1);
                outchars(sasplr->chan,1,&ch);
                setcolor(usrnum,color2);
                outchars(sasplr->chan,1,&c);
            } else if (skipped>=0) {
                skipped+=2;
            }
        }
    }
    drawseen();
}

char *iconpicture(int icon,int flags,int *color1,int *color2)
{
    if (sasusr->opts&OPT_COLOR) {
        if (flags&CEL_FIRE) {
            sprintf(&arrows[12],"\x0f\x0f");
            *color1=155;
            *color2=155;
        } else {
            sprintf(&arrows[12],"%c%c",icons[icon-1].ansi[0],icons[icon-1].ansi[1]);
            if (flags&CEL_ICE) {
                *color1=127;
                *color2=127;
            } else {
                *color1=icons[icon-1].color[0];
                *color2=icons[icon-1].color[1];
            }
        }
    } else {
        if (flags&CEL_FIRE) {
            sprintf(&arrows[12],"**");
        }
        if (flags&CEL_ICE) {
            sprintf(&arrows[12],"%%");
        } else {
            sprintf(&arrows[12],"%c%c",icons[icon-1].ascii[0],icons[icon-1].ascii[1]);
        }
    }
    return(&arrows[12]);
}

void updateseen(void)
{
    int i;
    int n;
    int who;
    struct seen *line;
    struct seen list[7];

    setmem(&list[0].letter,NSEEN*sizeof(struct seen),0);
    for (n=nnpcs,n=-n;nplayers>n;n++) {
        pointother(who=whois(n));
        if (usrnum==who || isdead(othplr) || !cansee(sasplr,othplr)) {
            continue;
        }
        if (isnpc(othplr)) {
            othnpc->alone=0;
            othnpc->flags|=NPF_SEEN;
        }
        if (sameseen(list,othplr)) {
            continue;
        }
        i=0;
        line=list;
        while (i<NSEEN) {
            if (line->letter==0 || distto(othplr)<distto(line->plr)) {
                if (i<6) {
                    movmem((char *)line,(char *)(line+1),(NSEEN-(i+1))*sizeof(struct seen));
                }
                line->letter='@';
                line->plr=othplr;
                line->count=1;
                line->stars=0;
                line->flags=0;
                if (!together(sasplr,othplr)) {
                    break;
                }
                line->flags|=SEE_BESIDE;
                line->stars=numstars(othplr);
                break;
            }
            i++;
            line++;
        }
    }
    i=0;
    line=sasusr->seen;
    for (;i<NSEEN;i++,line++) {
        if (isalpha(line->letter)==0 || stillseen(list,line)) {
            continue;
        }
        line->letter='@';
        line->flags|=SEE_ERASE;
    }
    for (i=0;i<NSEEN;i++) {
        if (list[i].letter==0) {
            continue;
        }
        line=&sasusr->seen[freeseen()];
        line->row=freerow();
        line->plr=list[i].plr;
        line->count=list[i].count;
        line->stars=list[i].stars;
        line->flags=list[i].flags;
        line->flags|=SEE_ERASE|SEE_LETTER|SEE_NAME|SEE_STARS;
        line->letter=freeletter();
        line->shown=line->letter;
    }
}

int sameseen(struct seen *list,struct sasplr *plr)
{
    int n;
    struct seen *line;

    n=0;
    line=list;
    for (;n<NSEEN;n++,line++) {
        if (line->letter==0 || !looksalike(line,plr)) {
            continue;
        }
        line->count++;
        return(1);
    }
    return(0);
}

int stillseen(struct seen *list,struct seen *line)
{
    int n;
    struct seen *old;

    n=0;
    old=list;
    for (;n<NSEEN;n++,old++) {
        if (old->letter==0 || !looksalike(line,old->plr)) {
            continue;
        }
        if (line->flags&SEE_BESIDE) {
            if (old->flags&SEE_BESIDE) {
                if (line->stars!=old->stars) {
                    old->flags|=SEE_STARS;
                }
            } else {
                old->flags|=SEE_ERASE|SEE_LETTER|SEE_NAME;
            }
        } else if (old->flags&SEE_BESIDE) {
            old->flags|=SEE_ERASE|SEE_NAME|SEE_STARS;
        } else if (line->count!=old->count) {
            old->flags|=SEE_NAME;
        }
        if (isdead(line->plr)) {
            line->plr=old->plr;
        }
        line->count=old->count;
        line->stars=old->stars;
        line->flags=old->flags;
        old->letter=0;
        return(1);
    }
    return(0);
}

void drawseen(void)
{
    int n;
    int y;
    char c;
    char *s;
    struct seen *line;

    n=0;
    line=sasusr->seen;
    for (;n<NSEEN;n++,line++) {
        if (line->letter==0) {
            continue;
        }
        y=line->row;
        y+=13;
        if (line->flags&SEE_ERASE) {
            resetcolor(usrnum);
            printat(1,y,"%*s",27," ");
        }
        if (line->letter=='@') {
            line->letter=0;
            continue;
        }
        if (line->flags&SEE_BESIDE) {
            if (line->flags&SEE_NAME) {
                setcolor(usrnum,oppcol);
                printat(1,y,charname(line->plr));
            }
            if (!(line->flags&SEE_STARS)) {
                continue;
            }
            drawstars(line);
            continue;
        }
        if ((c=whomfights(line))!=line->shown) {
            line->shown=c;
            line->flags|=SEE_LETTER;
        }
        if (line->flags&SEE_LETTER) {
            setcolor(usrnum,oppcol);
            printat(1,y,"%c",c);
        }
        if (!(line->flags&SEE_NAME)) {
            continue;
        }
        if (line->count>1) {
            s=spr2("%d %s",line->count,charplural(line->plr));
            setcolor(usrnum,opncol);
            printat(4,y,"%-*s",24,s);
            continue;
        }
        s=charname(line->plr);
        setcolor(usrnum,opncol);
        printat(4,y,"%-*s",24,s);
    }
}

void drawstars(struct seen *line)
{
    int n;
    int i;

    outstr(usrnum,spr("\x1b[%d;%dH",line->row+13,23));
    setcolor(usrnum,9);
    n=numstars(line->plr);
    for (i=0;i<5;i++) {
        if (n-->0) {
            outstr(usrnum,sasusr->opts&OPT_COLOR ? "\x03" : "*");
        } else {
            setcolor(usrnum,4);
            outstr(usrnum,sasusr->opts&OPT_COLOR ? "\x03" : "-");
        }
    }
}

char whomfights(struct seen *line)
{
    struct seen *other;

    if (!(line->flags&SEE_BESIDE)) {
        for (other=sasusr->seen;other!=line;other++) {
            if (other->letter && together(line->plr,other->plr)) {
                return(other->letter);
            }
        }
    }
    return(line->letter);
}

int looksalike(struct seen *line,struct sasplr *plr)
{
    if (line->plr==plr) {
        return(1);
    }
    return(!(line->flags&SEE_BESIDE) && samekind(plr,line->plr) && together(plr,line->plr));
}

int freeseen(void)
{
    int n;
    struct seen *line;

    n=0;
    line=sasusr->seen;
    while (n<NSEEN) {
        if (!isalpha(line->letter)) {
            return(n);
        }
        n++;
        line++;
    }
    return(0);
}

int freerow(void)
{
    int row;

    for (row=0;row<NSEEN;row++) {
        if (!rowused(row)) {
            break;
        }
    }
    return(row);
}

int rowused(int row)
{
    int n;
    struct seen *line;

    n=0;
    line=sasusr->seen;
    for (;n<NSEEN;n++,line++) {
        if (isalpha(line->letter) && line->row==row) {
            return(1);
        }
    }
    return(0);
}

char freeletter(void)
{
    char c;

    for (c='A';c<='Z';c++) {
        if (!letterused(c)) {
            break;
        }
    }
    return(c);
}

int letterused(char c)
{
    int n;
    struct seen *line;

    n=0;
    line=sasusr->seen;
    while (n<NSEEN) {
        if (line->letter==c) {
            return(1);
        }
        n++;
        line++;
    }
    return(0);
}

int numstars(struct sasplr *plr)
{
    if (6-healthlevel(plr)>5) {
        return(5);
    }
    return(6-healthlevel(plr));
}

void updatestatus(int all)
{
    if (all!=0 || totalexp(sasplr)!=sasusr->shexp) {
        sasusr->shexp=totalexp(sasplr);
        setcolor(usrnum,sficol);
        printat(39,23,"%-9ld",sasusr->shexp);
    }
    if (all!=0 || sasusr->shlevel!=sasplr->level) {
        sasusr->shlevel=sasplr->level;
        setcolor(usrnum,sficol);
        printat(53,23,"%-3d",sasplr->level);
    }
    if (all!=0 || getpts(sasplr,PTS_ENDUR,0)!=sasusr->shpts[PTS_ENDUR][0] ||
            getpts(sasplr,PTS_ENDUR,1)!=sasusr->shpts[PTS_ENDUR][1]) {
        if (all!=0) {
            sasusr->shpts[PTS_ENDUR][0]=0;
            sasusr->shpts[PTS_ENDUR][1]=0;
        }
        drawpoints(PTS_ENDUR);
    }
    if (all!=0 || getpts(sasplr,PTS_HIT,0)!=sasusr->shpts[PTS_HIT][0] ||
            getpts(sasplr,PTS_HIT,1)!=sasusr->shpts[PTS_HIT][1]) {
        if (all!=0) {
            sasusr->shpts[PTS_HIT][0]=0;
            sasusr->shpts[PTS_HIT][1]=0;
        }
        drawpoints(PTS_HIT);
    }
    if (all!=0 || sasusr->shgold!=sasplr->gold) {
        sasusr->shgold=sasplr->gold;
        setcolor(usrnum,sficol);
        printat(39,24,"%-9ld",sasplr->gold);
    }
    if (all!=0 || sasusr->shcond!=sasplr->conds[0].cond) {
        sasusr->shcond=sasplr->conds[0].cond;
        drawcondition();
    }
    if (all!=0 || getpts(sasplr,PTS_MAGIC,0)!=sasusr->shpts[PTS_MAGIC][0] ||
            getpts(sasplr,PTS_MAGIC,1)!=sasusr->shpts[PTS_MAGIC][1]) {
        if (all!=0) {
            sasusr->shpts[PTS_MAGIC][0]=0;
            sasusr->shpts[PTS_MAGIC][1]=0;
        }
        drawpoints(PTS_MAGIC);
    }
}

void drawcondition(void)
{
    int n;
    int cond;

    n=0;
    if ((cond=sasplr->conds[0].cond)>0) {
        n=128;
    }
    setcolor(usrnum,sficol+n);
    printat(53,24,"%-15.15s",condnames[cond]);
}

void drawpoints(int kind)
{
    int left;
    int size;
    int color;
    int col;
    int old;
    char c;
    int x;
    int y;
    int total;
    int same;
    int bright;
    int full;
    int empty;
    int points;
    int most;

    empty=4;
    points=getpts(sasplr,kind,0);
    most=getpts(sasplr,kind,1);
    old=sasusr->shpts[kind][0];
    if (points>most) {
        setpts(sasplr,kind,-(points-most),0);
        points=most;
        old=0;
    }
    if (sasusr->shpts[kind][1]!=most) {
        old=0;
    }
    points=max(0,points);
    most=max(0,most);
    switch (kind) {
    case PTS_HIT:
        full=9;
        col=0;
        x=73;
        y=23;
        break;
    case PTS_MAGIC:
        full=10;
        col=1;
        x=73;
        y=24;
        break;
    case PTS_ENDUR:
        full=11;
        col=2;
        x=61;
        y=23;
        break;
    }
    bright=0;
    if (points>0 && percent(25,most)>=points) {
        bright=128;
    }
    setcolor(usrnum,sficol+bright);
    printat(x,y,"%03d",points);
    setcolor(usrnum,sficol);
    printat(x+4,y,"%03d",most);
    if (sasusr->opts&OPT_COLOR) {
        x=(col<<1)+1;
        y=10;
        same=old*18;
        left=points*18;
        size=most>0 ? most : 10;
        total=size*18;
        if (left<same) {
            same=left;
        }
        if (left>0) {
            color=full;
            left-=size;
            same-=size;
        } else {
            color=empty;
        }
        total-=size;
        if (same<=0) {
            setcolor(usrnum,color);
            printat(x,y,"%c",223);
        }
        y--;
        while (total>0) {
            if (left>size) {
                color=full;
                c=219;
                left-=size<<1;
                same-=size<<1;
            } else if (left>0) {
                if (total-left>size) {
                    color=(empty<<4)+full;
                } else {
                    color=full;
                }
                c=220;
                left-=size;
                same-=size;
            } else {
                color=empty;
                if (total-size>0) {
                    c=219;
                } else {
                    c=220;
                }
            }
            if (same<=0) {
                setcolor(usrnum,color);
                printat(x,y,"%c",c);
            }
            y--;
            total-=size<<1;
        }
    }
    sasusr->shpts[kind][0]=points;
    sasusr->shpts[kind][1]=most;
}

void intohand(struct sasplr *plr,int hand,struct sasitem *item,int qty)
{
    struct sasitem *held;

    held=&plr->hands[hand];
    copyitem(item,held);
    held->qty=qty;
    if (isbook(held->type)) {
        held->flags&=~ITF_OPEN;
    }
    if (ismushroom(held->type)) {
        held->flags&=~ITF_WILD;
        mushptr->count-=qty;
    }
    drawhand(plr,hand);
}

void outofhand(struct sasplr *plr,int hand,int qty)
{
    if (qty==0 || plr->hands[hand].qty==qty) {
        clearitem(&plr->hands[hand]);
    } else {
        plr->hands[hand].qty-=qty;
    }
    drawhand(plr,hand);
}

void drawhand(struct sasplr *plr,int hand)
{
    int type;
    char *s;

    if (isplayer(plr)) {
        type=plr->hands[hand].type;
        s=itemname(type,plr->hands[hand].qty,1);
        if (type==ITM_ARROW && plr->flags&PLF_NOCKED) {
            s=spr2("(%s)",s);
        }
        setcolor(plr->chan,sficol);
        printon(plr->chan,4,hand+23,"%-30.30s",s);
    }
}

void telldrop(struct sasplr *plr,int type,int x,int y,int z,int quiet)
{
    readlegend(geticon(0,x,y,z));
    xprfmsg(DROPIT,thechar(plr),quiet!=0 ? "put" : "dropped",anitem(type),cellflags&CEL_WATER ?
            "in the water" : legend->ground);
    tellroom(plr);
}

void telltake(struct sasplr *plr,int type,int x,int y,int z)
{
    readlegend(geticon(0,x,y,z));
    xprfmsg(TOOKIT,thechar(plr),shortname(type),legend->ground);
    tellroom(plr);
}

int intosack(struct sasplr *plr,struct sasitem *item,int qty)
{
    int i;

    for (i=0;i<NSACK;i++) {
        sackptr=&plr->sack[i];
        if (sackptr->type==0) {
            copyitem(item,sackptr);
            sackptr->qty=qty;
            return(1);
        }
        if (stackable(item,sackptr)) {
            sackptr->qty+=qty;
            return(1);
        }
    }
    return(0);
}

int intolocker(struct sasitem *item,int qty)
{
    int i;

    for (i=0;i<NLOCKER;i++) {
        lkrptr=&sasusr->locker[i];
        if (lkrptr->type==0) {
            copyitem(item,lkrptr);
            lkrptr->qty=qty;
            return(1);
        }
        if (stackable(item,lkrptr)) {
            lkrptr->qty+=qty;
            return(1);
        }
    }
    return(0);
}

void gainlevels(struct sasplr *plr)
{
    int level;
    int n;
    int points;

    if (plr->exp>0L && getpts(plr,PTS_HIT,0)==getpts(plr,PTS_HIT,1)) {
        level=plr->level;
        if ((n=levelfor(plr)-level)>0) {
            plr->exp=0L;
            plr->level+=n;
            xprfmsg(LVGAIN,n,n>1 ? 83 : 0);
            sendto(plr);
            do {
                setpts(plr,PTS_HIT,rollhits(plr,level),0);
                if (agegroup(plr)<2) {
                    points=dice(1,6);
                    if ((n=getstat(plr,STA_STR)-24)>0) {
                        points+=min(3,n);
                    }
                    setpts(plr,PTS_ENDUR,points,0);
                }
                switch (plr->class) {
                case CLS_MAGE:
                    points=dice(2,6);
                    if ((n=getstat(plr,STA_INT)-24)>0) {
                        points+=min(6,n);
                    }
                    setpts(plr,PTS_MAGIC,points,0);
                    break;
                case CLS_CLERIC:
                    points=dice(2,6);
                    if ((n=getstat(plr,STA_PER)-24)>0) {
                        points+=min(6,n);
                    }
                    setpts(plr,PTS_MAGIC,points,0);
                    break;
                }
            } while (++level<plr->level);
        }
    }
}

void sinkorfall(void)
{
    if (iswater(sasplr->x,sasplr->y,sasplr->z) && !cantsink()) {
        if (!isbottom(sasplr->x,sasplr->y,sasplr->z)) {
            if (isunderwater(sasplr->x,sasplr->y,sasplr->z)) {
                tellmsg(URSINK);
            } else {
                tellmsg(SINKNG);
            }
            moveto(sasplr,0,sasplr->x,sasplr->y,sasplr->z-1,0);
            if (isbottom(sasplr->x,sasplr->y,sasplr->z)) {
                tellmsg(ONBOTM);
            }
        }
    } else if (!standson(sasplr)) {
        fall(sasplr->x,sasplr->y,sasplr->z);
    }
}

int cantsink(void)
{
    if (sasplr->class==-2) {
        return(1);
    }
    if (isplayer(sasplr) && sasusr->flags&USF_SWIM) {
        return(1);
    }
    return(0);
}

void gainexp(struct sasplr *plr,long points)
{
    int stat;

    if (isplayer(plr)) {
        switch (plr->class) {
        case CLS_FIGHTER:
            stat=getstat(plr,STA_STR);
            break;
        case CLS_CLERIC:
            stat=getstat(plr,STA_PER);
            break;
        case CLS_MAGE:
            stat=getstat(plr,STA_INT);
            break;
        case CLS_THIEF:
            stat=getstat(plr,STA_DEX);
            break;
        }
        if (stat>20) {
            points+=(10L*points+50L)/100L;
        }
        if (points>0L) {
            plr->exp+=points;
        }
    }
}

void burn(struct sasplr *plr)
{
    losepts(plr,PTS_HIT,dice(3,2));
}

void stun(struct sasplr *plr,int rounds)
{
    addcond(plr,CND_STUNNED,0,rounds,0,0);
}

void paralyze(struct sasplr *plr,int rounds,int always)
{
    if (always!=0 || plr->race!=RAC_ELF) {
        addcond(plr,CND_PARALYZED,0,rounds,0,0);
    }
}

void poison(struct sasplr *plr,int amount,int rounds)
{
    addcond(plr,CND_POISONED,amount,-1,rounds,5);
}

void infect(struct sasplr *plr,int amount,int rounds)
{
    addcond(plr,CND_DISEASED,amount,-1,rounds,5);
}

void kill(struct sasplr *plr,int how,int msg)
{
    int type;
    struct sasitem item;

    if (msg!=0) {
        xprfmsg(msg);
        sendto(plr);
    }
    cureall(plr);
    forgetready(plr);
    if (hasflag(plr->x,plr->y,plr->z,CEL_FIRE)) {
        how=15;
    }
    switch (how) {
    case CND_PETRIFIED:
        type=ITM_STATUE;
        break;
    case CND_FROZEN:
        type=ITM_FROZEN;
        break;
    case CND_ERADICATED:
        type=ITM_BONES;
        break;
    default:
        how=12;
        type=ITM_CORPSE;
        dropfrom(plr,plr->hands);
        dropfrom(plr,&plr->hands[1]);
        break;
    }
    addcond(plr,how,0,-1,0,0);
    if (isplayer(plr) || npcof(plr)->type->flags&NTF_CORPSE) {
        makeitem(type,1,&item);
        item.owner=plr->id;
        dropat(plr,plr->x,plr->y,plr->z,&item,1);
    } else if (how==12) {
        scatter(plr);
    }
    if (isplayer(plr)) {
        plr->dead=ghxtim;
        usrof(plr->chan)->fought=0;
        drawhand(plr,0);
        drawhand(plr,1);
        losepts(plr,PTS_HIT,0);
        losepts(plr,PTS_MAGIC,0);
        losepts(plr,PTS_ENDUR,0);
        plr->exp=0L;
    } else {
        plr->dead=othnpc->group->dead;
    }
}

int scatter(struct sasplr *plr)
{
    int i;

    if (!(plr->flags&PLF_EMPTIED)) {
        plr->flags|=PLF_EMPTIED;
        i=0;
        while (i<=LEFTHAND) {
            dropfrom(plr,&plr->hands[i]);
            dropfrom(plr,&plr->worn[i]);
            i++;
        }
        dropfrom(plr,&plr->robe);
        dropfrom(plr,&plr->armor);
        dropfrom(plr,&plr->head);
        dropfrom(plr,&plr->neck);
        dropfrom(plr,&plr->feet);
        dropfrom(plr,&plr->gloves);
        for (i=0;i<NRINGS;i++) {
            dropfrom(plr,&plr->rings[i]);
        }
        for (i=0;i<NBELT;i++) {
            dropfrom(plr,&plr->belt[i]);
        }
        for (i=0;i<NSACK;i++) {
            dropfrom(plr,&plr->sack[i]);
        }
        return(1);
    }
    return(0);
}

void dropfrom(struct sasplr *plr,struct sasitem *item)
{
    if (dropat(plr,plr->x,plr->y,plr->z,item,1)) {
        clearitem(item);
    }
}

void growolder(struct sasplr *plr,int rounds)
{
    int n;

    if (isplayer(plr)) {
        while (rounds-->0) {
            n=agegroup(plr);
            switch (plr->race) {
            case RAC_HUMAN:
                plr->age+=10L;
                break;
            case RAC_DWARF:
                plr->age+=7L;
                break;
            case RAC_ELF:
                plr->age++;
                break;
            case RAC_GNOME:
                plr->age+=8L;
                break;
            case RAC_HALFLING:
                plr->age+=9L;
                break;
            }
            if (n!=2 && agegroup(plr)==2) {
                setstat(sasplr,STA_STR,-1,0);
                setstat(sasplr,STA_CON,-1,0);
                setstat(sasplr,STA_INT,1,0);
                continue;
            }
            if (n!=3 && agegroup(plr)==3) {
                setstat(sasplr,STA_STR,-2,0);
                setstat(sasplr,STA_DEX,-2,0);
                setstat(sasplr,STA_CON,-1,0);
                continue;
            }
            if (n==4 || agegroup(plr)!=4) {
                continue;
            }
            setstat(sasplr,STA_STR,-1,0);
            setstat(sasplr,STA_DEX,-1,0);
            setstat(sasplr,STA_CON,-1,0);
            setstat(sasplr,STA_INT,1,0);
        }
    }
}

void passtime(void)
{
    if (++misc->time>=7200) {
        misc->time=0;
        if (++misc->day>31) {
            misc->day=0;
        }
    }
}

void telltime(void)
{
    if (misc->time==0) {
        telltimeto(BSUNRIS);
    } else if (misc->time==720) {
        telltimeto(BDAYTIM);
    } else if (misc->time==3600) {
        telltimeto(BSUNSET);
    } else if (misc->time==4320) {
        telltimeto(BNITIME);
    }
}

void telltimeto(int msg)
{
    usrof(sasplr->chan)->flags|=USF_NEWTIME;
    if (outdoors(sasplr)) {
        usrof(sasplr->chan)->flags&=~USF_NEWTIME;
        tellmsg(msg);
    }
}

void describesky(struct sasplr *plr,int moon)
{
    int i;

    if (misc->time>=4320) {
        xprfmsg(ISNITIME);
        if (moon!=0) {
            i=7;
            while (i>=0) {
                if (misc->day>=moondays[i]) {
                    xprfmsg(moonmsgs[i]);
                    break;
                }
                i--;
            }
        }
        xprf("\r");
    } else if (misc->time>=3600) {
        xprfmsg(ISSUNSET);
    } else if (misc->time>=720) {
        xprfmsg(ISDAYTIM);
    } else {
        xprfmsg(ISSUNRIS);
    }
    usrof(plr->chan)->flags&=~USF_NEWTIME;
}

void hearvoice(struct sasplr *plr,char *text,int shout)
{
    if (shout!=0) {
        hearnoise(1,plr,plr->x,plr->y,plr->z,spr2("someone shouting %s",text),0,0,9);
        hearnoise(0,plr,plr->x,plr->y,plr->z,"someone shouting",0,10,13);
        return;
    }
    hearnoise(1,plr,plr->x,plr->y,plr->z,spr2("someone saying %s",text),0,0,4);
    hearnoise(0,plr,plr->x,plr->y,plr->z,"a voice",0,5,9);
}

void hearnoise(int verbatim,struct sasplr *plr,int x,int y,int z,char *what,int nearby,int from,
        int to)
{
    int dist;
    int i;

    for (i=0;i<nplayers;i++) {
        pointother(whois(i));
        if (othplr!=plr && othplr->z==z) {
            dist=distance(x,y,othplr->x,othplr->y);
            if (dist>=from && (dist<=to || to==0)) {
                if (cansquare(othplr,x,y,z,othplr->plane)) {
                    if (nearby) {
                        if (isat(othplr,x,y,z)) {
                            if (verbatim==0) {
                                xprf("You hear %s beside you.\r",what);
                            } else {
                                xprf("Beside you, you hear %s.\r",what);
                            }
                        } else if (verbatim==0) {
                            xprf("You hear %s nearby.\r",what);
                        } else {
                            xprf("Nearby, you hear %s.\r",what);
                        }
                        sendto(othplr);
                    }
                } else if (clearline(x,y,othplr->x,othplr->y,z,CEL_OPAQUE)) {
                    dist=whichway(othplr,x,y);
                    if (verbatim==0) {
                        xprf("You hear %s to the %s.\r",what,dirnames[dist]);
                    } else {
                        xprf("To the %s, you hear %s.\r",dirnames[dist],what);
                    }
                    sendto(othplr);
                }
            }
        }
    }
}

void describeplace(struct sasplr *plr)
{
    int icon;
    struct sasusr *usr;

    if ((icon=standson(plr))>0) {
        if (hasflag(plr->x,plr->y,plr->z,CEL_DARK)) {
            xprfmsg(SBDKNS);
            sendto(plr);
        } else if ((usr=usrof(plr->chan))!=NULL && !knowsplace(usr,icon) &&
                !iswater(plr->x,plr->y,plr->z) && !(usr->opts&OPT_BRIEF) &&
                        describeicon(icon)) {
            xprf("\r");
            sendto(plr);
            movmem((char *)usr->terrain,(char *)&usr->terrain[1],4);
            usr->terrain[0]=icon;
        }
    }
}

int knowsplace(struct sasusr *usr,int icon)
{
    int i;

    for (i=0;i<3;i++) {
        if (usr->terrain[i]==icon) {
            return(1);
        }
    }
    return(0);
}

int describeicon(int icon)
{
    int n;
    int i;
    int prevlen;
    int len;

    prevlen=n=0;
    if (icon>0) {
        readlegend(icon);
        for (i=0;i<6;i++) {
            if ((len=strlen(legend->here[i]))>0) {
                if (i>0) {
                    if (prevlen>0) {
                        xprf("\n");
                    } else {
                        xprf("\r");
                    }
                }
                xprf(legend->here[i]);
                n++;
            }
            prevlen=len;
        }
    }
    return(n);
}

void describeitem(struct sasitem *item)
{
    int type;
    char *name;

    type=item->type;
    xprfmsg(SEEPFX);
    if (iscorpse(item->type) && findbyid(item->owner)) {
        if (othplr->race<1) {
            name=othplr->name;
        } else {
            name=races[othplr->race-1].name;
        }
        xprf("the %s of %s",singular(item->type),article(name));
    } else {
        itemdescr(type);
    }
    xprf(".");
    if (item->flags&ITF_VESSEL) {
        if (item->flags&ITF_OPEN) {
            xprf("  ");
            if (item->flags&ITF_LID) {
                xprf("The %s is open.  ",singular(type));
            }
            describeinside(item);
        } else if (item->flags&ITF_CLEAR) {
            xprf("  ");
            describeinside(item);
        } else {
            xprf("\r");
        }
    } else {
        xprf("\r");
    }
    sendto(sasplr);
}

void describeinside(struct sasitem *item)
{
    if (item->inside>0) {
        xprf("Inside you see ");
        itemdescr(item->inside);
        xprf(".\r");
    } else {
        xprf("The %s is empty.\r",singular(item->type));
    }
}

void itemdescr(int type)
{
    int msg;

    if ((msg=items[type].descr)>0) {
        xprfmsg(msg);
    } else {
        xprf(anitem(type));
    }
}

void describeground(int x,int y,int z)
{
    int n;
    char *s;

    if ((n=wildmushrooms(x,y,z))>0) {
        xprfmsg(n>1 ? NMUSHRM : AMUSHRM);
        xprf("  ");
    }
    readlegend(geticon(0,x,y,z));
    if (gatheritems(x,y,z)>0) {
        s=spr2("%s you see",legend->ground);
        *s=toupper(*s);
        xprf("%s ",s);
        if (listitems(0,itembuf,20,NULL,NULL)) {
            sasusr->lastitm=itembuf->type;
        }
    } else {
        xprfmsg(NTHONG,legend->ground);
    }
    sendto(sasplr);
}

int gatheritems(int x,int y,int z)
{
    int j;
    int i;
    struct treasure *trs;

    i=0;
    if ((j=firsttreasure(x,y,z,0))>=0) {
        trs=treasures+j;
        setmem((char *)itembuf,NGROUND*sizeof(struct sasitem),0);
        while (trs->x==x && trs->y==y && trs->z==z) {
            if (!(trs->item.flags&ITF_WILD)) {
                copyitem(&trs->item,itembuf+i++);
            }
            if (++j>=ntreasure) {
                break;
            }
            trs++;
        }
    }
    return(i);
}

int listitems(int exact,struct sasitem *item,int n,char *before,char *after)
{
    int i;
    int type;
    int total;
    int done;
    int qty;

    if ((total=packitems(item,n))>0) {
        if (before!=NULL) {
            xprf("%s ",before);
        }
        done=0;
        for (i=0;i<n;i++) {
            if ((type=item[i].type)<=0) {
                continue;
            }
            if ((qty=item[i].qty)>1) {
                if (exact!=0) {
                    xprf("%s %s",numword(qty),plural(type));
                } else {
                    xprf("%s %s",howmany(qty),plural(type));
                }
            } else {
                xprf(anitem(type));
            }
            done++;
            if (total<=1) {
                continue;
            }
            if (done<total && total>2) {
                xprf(", ");
            }
            if (done+1!=total) {
                continue;
            }
            if (total==2) {
                xprf(" ");
            }
            xprf("and ");
        }
        if (after!=NULL) {
            xprf(" %s",after);
        }
        xprf(".\r");
        return(1);
    }
    return(0);
}

int packitems(struct sasitem *item,int n)
{
    int i;
    int j;
    int type;
    int other;
    int count;

    count=0;
    for (i=0;i<n;i++) {
        if ((type=item[i].type)>0) {
            count++;
            for (j=i+1;j<n;j++) {
                if ((other=item[j].type)>0 && sameas(singular(type),singular(other))) {
                    item[i].qty+=item[j].qty;
                    item[j].type=0;
                }
            }
        }
    }
    return(count);
}
