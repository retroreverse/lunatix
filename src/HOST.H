/* host.h: the part of the Worldgroup 3 NT developer headers the module uses */
#define __WG __import

struct user {
    unsigned long flags;
    unsigned long tckrst;
    unsigned long tckonl;
    long baud;
    int usrcls;
    int *keys;
    int state;
    int substt;
    int lofstt;
    int usetmr;
    int minut4;
    int countr;
    int pfnacc;
    int nazapc;
    int linlim;
    int lingo;
    int entstt;
    struct clstab *cltptr;
    void (*polrou)();
    short crdrat;
    unsigned short tspxt;
    char col;
    char wid;
    char ech;
    char byecnt;
    char lcstat;
};
#define INJOIP 0x00000002L

struct module {
    char descrp[25];
    int (*lonrou)(void);
    short (*sttrou)(void);
    void (*stsrou)(void);
    short (*injrou)(void);
    int (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *userid);
    void (*finrou)(void);
};

extern struct user *__import usrptr, *__import othusp;
extern char *__import usaptr;
extern char *__import vdaptr;
extern char *__import prfbuf;
extern int __import usrnum;
extern int __import othusn;
extern int __import margc;
extern int __import status;
extern char *__import margv[];
extern char __import input[];
extern char __import bturno[];

int register_module(struct module *mod);
char *stzcpy(char *dst, char *src, int num);
char *gmdnam(char *mdf);
void shocst(char *summary, char *detail, ...);
FILE *opnmsg(char *name);
void clsmsg(FILE *mb);
void setmbk(FILE *mb);
void rstmbk(void);
void globalcmd(int (*routine)());
unsigned short now(void);
unsigned short today(void);
char *nctime(unsigned short time);
char *ncdate(unsigned short date);
char *alcmem(unsigned size);
char *stgopt(int msgnum);
void catastro(char *format, ...);
void dclvda(int size);
char *vdaoff(int unum);
void prf(char *format, ...);
void prfmsg(int msgnum, ...);
void outprf(int unum);
void clrprf(void);
void clrmlt(void);
short sameas(char *a, char *b);
short sameto(char *shorts, char *longs);
short samein(char *shorts, char *longs);
short samend(char *longs, char *ends);
int haskey(char *lock);
int othkey(char *lock);
int instat(char *userid, int state);
int onsysn(char *userid, int invis);
void rstrin(void);
void parsin(void);
char *l2as(long number);
char *spr(char *format, ...);
char *skpwht(char *text);
short depad(char *text);
void rtkick(int delay, void (*routine)());
char *mdfgets(char *buffer, int size, FILE *file);
void dfsthn(void);
struct user *usroff(int unum);

short fnd1st(struct ffblk *found, char *spec, int attr);
short fndnxt(struct ffblk *found);
int btuinj(int chan, int status);
int btuxmn(int chan, char *text);
int btuoes(int chan, int onoff);
int btuxnf(int chan, int xon, int xoff, ...);
int btumil(int chan, int maxinl);
int btuclo(int chan);
