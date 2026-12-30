/***************************************************************************
 *                                                                         *
 *   SASINTU.C                                                             *
 *                                                                         *
 *   What runs while characters arrive: the input line, its echo, and      *
 *   the keys that work before Enter.                                      *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "logsas.h"
#include "sas.h"

struct sasusr *inusr;
struct sasusr **inusrs;
int inchan;

void sasintu(void)
{
}

void findvdas(void)
{
    inusrs=(struct sasusr **)alcmem(nterms<<2);
    inchan=0;
    while (nterms>inchan) {
        inusrs[inchan]=(struct sasusr *)vdaoff(inchan);
        inchan++;
    }
}

char generatorinput(int chan,int c)
{
    inchan=chan;
    inusr=inusrs[chan];
    if (inusr->flags&USF_ESC) {
        inusr->flags&=~USF_ESC;
        if (c=='[') {
            inusr->flags|=USF_CSI;
            return(0);
        }
    } else if (inusr->flags&USF_CSI) {
        inusr->flags&=~USF_CSI;
        switch (c) {
        case 'A':
            c='8';
            break;
        case 'B':
            c='2';
            break;
        case 'C':
            c='6';
            break;
        case 'D':
            c='4';
            break;
        }
    } else if (c==27) {
        inusr->flags|=USF_ESC;
        return(0);
    }
    if (!(inusr->flags&USF_WAKE)) {
        c&=eurmsk;
        switch (c) {
        case '\r':
            inusr->flags|=USF_ENTER;
        case '\t':
            inusr->flags|=USF_NEXT;
            wakestatus();
            break;
        case '4':
        case '8':
            inusr->genfld=-inusr->genfld;
        case '2':
        case '6':
            wakestatus();
            break;
        }
    }
    return(0);
}

void wakestatus(void)
{
    inusr->flags|=USF_WAKE;
    chiinj(inchan,240);
}

char gameinput(int chan,int c)
{
    inchan=chan;
    inusr=inusrs[chan];
    if (!(inusr->flags&USF_WAKE)) {
        if (inusr->flags&USF_ESC) {
            inusr->flags&=~USF_ESC;
            if (c=='[') {
                inusr->flags|=USF_CSI;
            }
        } else if (inusr->flags&USF_CSI) {
            inusr->flags&=~USF_CSI;
            switch (c) {
            case 'A':
                typecommand("n");
                break;
            case 'B':
                typecommand("s");
                break;
            case 'C':
                typecommand("e");
                break;
            case 'D':
                typecommand("w");
                break;
            }
        } else {
            switch (c&=0x7f) {
            case 27:
                if (inusr->inpcol==0) {
                    inusr->flags|=USF_ESC;
                }
                break;
            case '\r':
                chiinp(inchan,'\r');
                inusr->inpcol=0;
                echochar('\r');
                inusr->flags|=USF_QUIET;
                break;
            case '\b':
                if (inusr->inpcol>0) {
                    chiinp(inchan,c);
                    inusr->inpcol--;
                    echostring("\b \b");
                }
                break;
            default:
                if (c>=' ' && inusr->inpcol<78) {
                    chiinp(inchan,c);
                    inusr->inpcol++;
                    echochar(c);
                }
                break;
            }
        }
    }
    return(0);
}

void echochar(char c)
{
    if (!(inusr->flags&USF_QUIET)) {
        chiout(inchan,c);
    }
}

void echostring(char *s)
{
    if (!(inusr->flags&USF_QUIET)) {
        chious(inchan,s);
    }
}

void typecommand(char *s)
{
    char *p;

    p=s;
    while (*p!=0) {
        chiinp(inchan,*p++);
    }
    chiinp(inchan,13);
    echostring(s);
    echochar('\r');
    inusr->flags|=USF_QUIET;
    inusr->inpcol=0;
}
