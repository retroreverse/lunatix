#ifdef GCWINNT
/* lunatix.h: Lunatix 5.3F for Worldgroup NT */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <dir.h>
#include "host.h"
#else
/* lunatix.h: Lunatix 5.3F for Worldgroup 3 DOS */
#include "gcomm.h"
#include "majorbbs.h"
#endif

/* unused_* members reserve bytes in the persisted patient layout. */
struct player {
    char userid[30]; /* +0x000 */
    char name[21]; /* +0x01E */
    char id[16]; /* +0x033 */
    char room_shape[11]; /* +0x043 */
    char room_color[11]; /* +0x04E */
    char ceiling_thing[11]; /* +0x059 */
    char pictured_person[21]; /* +0x064 */
    char room_adjective[11]; /* +0x079 */
    long gold; /* +0x084 */
    long bank; /* +0x088 */
    char sex; /* +0x08C */
    char flags[5]; /* +0x08D */
    short weapon; /* +0x092 */
    short armor; /* +0x094 */
#ifdef GCWINNT
    int hits; /* +0x098 */
    long exp; /* +0x09C */
    short level; /* +0x0A0 */
    short shadow_fights; /* +0x0A2 */
    short patient_fights; /* +0x0A4 */
    int kills; /* +0x0A8 */
    char guard_name[16]; /* +0x0AC */
    long guard_pay; /* +0x0BC */
    short idle_days; /* +0x0C0 */
    short notches; /* +0x0C2 */
    long file_pos; /* +0x0C4 */
    short illness; /* +0x0C8 */
    short room; /* +0x0CA */
    long scan_pos; /* +0x0CC */
    short scan_start; /* +0x0D0 */
    int return_step; /* +0x0D4 */
    long amount; /* +0x0D8 */
    long counter; /* +0x0DC */
    long unused_0d4[2]; /* +0x0E0 */
    int scan_mode; /* +0x0E8 */
    int scan_result; /* +0x0EC */
    int igm_return_step; /* +0x0F0 */
    int unused_0e2; /* +0x0F4 */
    char search[80]; /* +0x0F8 */
    char entry[80]; /* +0x148 */
    char stats[25]; /* +0x198 */
    short nurse_step; /* +0x1B2 */
    int hammer_wins; /* +0x1B4 */
    short escapes; /* +0x1B8 */
    char unused_1a3[13]; /* +0x1BA */
    int mail_ready; /* +0x1C8 */
    long unused_1b2; /* +0x1CC */
    int mail_sent; /* +0x1D0 */
    int held_armor; /* +0x1D4 */
    int held_level; /* +0x1D8 */
    int held_hits; /* +0x1DC */
    long unused_1be[3]; /* +0x1E0 */
    long loan; /* +0x1EC */
    char items[19]; /* +0x1F0 */
    char saved_room; /* +0x203 */
#else
    int hits; /* +0x096 */
    long exp; /* +0x098 */
    short level; /* +0x09C */
    short shadow_fights; /* +0x09E */
    short patient_fights; /* +0x0A0 */
    int kills; /* +0x0A2 */
    char guard_name[16]; /* +0x0A4 */
    long guard_pay; /* +0x0B4 */
    short idle_days; /* +0x0B8 */
    short notches; /* +0x0BA */
    long file_pos; /* +0x0BC */
    short illness; /* +0x0C0 */
    short room; /* +0x0C2 */
    long scan_pos; /* +0x0C4 */
    short scan_start; /* +0x0C8 */
    int return_step; /* +0x0CA */
    long amount; /* +0x0CC */
    long counter; /* +0x0D0 */
    long unused_0d4[2]; /* +0x0D4 */
    int scan_mode; /* +0x0DC */
    int scan_result; /* +0x0DE */
    int igm_return_step; /* +0x0E0 */
    int unused_0e2; /* +0x0E2 */
    char search[80]; /* +0x0E4 */
    char entry[80]; /* +0x134 */
    char stats[25]; /* +0x184 */
    short nurse_step; /* +0x19D */
    int hammer_wins; /* +0x19F */
    short escapes; /* +0x1A1 */
    char unused_1a3[13]; /* +0x1A3 */
    int mail_ready; /* +0x1B0 */
    long unused_1b2; /* +0x1B2 */
    int mail_sent; /* +0x1B6 */
    int held_armor; /* +0x1B8 */
    int held_level; /* +0x1BA */
    int held_hits; /* +0x1BC */
    long unused_1be[3]; /* +0x1BE */
    long loan; /* +0x1CA */
    char items[19]; /* +0x1CE */
    char saved_room; /* +0x1E1 */
#endif
};

struct script {
    long fight_limit; /* +0x000 */
    long loop_pos; /* +0x004 */
    long choices; /* +0x008 */
    int mode; /* +0x00C */
#ifdef GCWINNT
    long input_max; /* +0x010 */
    char label[13]; /* +0x014 */
    long file_end; /* +0x024 */
    long file_pos; /* +0x028 */
    long val[10]; /* +0x02C */
    char str[9][26]; /* +0x054 */
    long saved_pos; /* +0x140 */
    long saved_input_max; /* +0x144 */
    long saved_loop_pos; /* +0x148 */
    long saved_file_end; /* +0x14C */
    long resume_time; /* +0x150 */
#else
    long input_max; /* +0x00E */
    char label[13]; /* +0x012 */
    long file_end; /* +0x01F */
    long file_pos; /* +0x023 */
    long val[10]; /* +0x027 */
    char str[9][26]; /* +0x04F */
    long saved_pos; /* +0x139 */
    long saved_input_max; /* +0x13D */
    long saved_loop_pos; /* +0x141 */
    long saved_file_end; /* +0x145 */
    long resume_time; /* +0x149 */
#endif
};

struct letter {
    char first[16]; /* +0x000 */
    char second[16]; /* +0x010 */
    char text[80]; /* +0x020 */
    short value; /* +0x070 */
    short is_read; /* +0x072 */
    short age_days; /* +0x074 */
};

struct onrec {
    char userid[30]; /* +0x000 */
    char name[21]; /* +0x01E */
    char key[16]; /* +0x033 */
#ifdef GCWINNT
    short level; /* +0x044 */
    char time[10]; /* +0x046 */
    int room; /* +0x050 */
    char sex; /* +0x054 */
    char status[32]; /* +0x055 */
    short busy; /* +0x076 */
#else
    short level; /* +0x043 */
    char time[10]; /* +0x045 */
    int room; /* +0x04F */
    char sex; /* +0x051 */
    char status[32]; /* +0x052 */
    short busy; /* +0x072 */
#endif
};

struct sortrec {
    long pos; /* +0x000 */
    long exp; /* +0x004 */
};

#ifdef GCWINNT
extern int number_blocked, show_reg_names, allow_transfers, cycle_lines, cycle_threshold, prompt_hidden;
extern char bonus_trips;
extern int keep_colors, delete_days, mail_days, user_online, closet_fights, player_fights, max_players;
extern short game_won;
extern int elevator_igms;
extern short same_sex_flirts, adult_age;
extern int foe_weapon, foe_armor, foe_level, foe_hits, fight_room, stash_event, registered, two_user_license, online_count;
extern struct module lunatix_module;
extern char dashes[16], version[6], hospital_name[40], sysop_key[20], last_player[25], last_time[10], level_key[20], igm_text[275];
extern int unused_count;
extern char *news_format;
extern unsigned player_size;
extern int script_size;
extern char *color_buf, *line_buf, *file_text, *spare_buf;
extern char random_line1[300], random_line2[300];
extern int mail_limit;
extern short show_promo, allow_winner;
extern int module_state;
extern char *igm_command;
extern long *clock_ptr;
extern int max_igm_level, level_over, level_under, my_attack, foe_defense, my_defense, foe_damage, foe_attack, my_damage;
extern float my_factor, foe_factor, luck_low, luck_high;
extern long won_gold, won_exp, stolen_bank, stolen_exp;
extern short foe_new_level, my_new_level;
extern char text1[275], text2[275], text3[275], unused_text[100];
extern char wall_lines[16][256];
extern char color_key;
extern unsigned read_size;
extern struct user *target_user;
extern struct player lun, oth;
extern struct script igm;
extern struct letter mail;
extern struct onrec online[257];
extern struct sortrec sorts[502];
extern FILE *main_msgs, *room_msgs, *title_msgs, *save_file, *today_file, *yesterday_file, *unused_file, *work_file, *mail_file;
extern char reg_sysop[60], reg_bbs[60], reg_code1[20], reg_code2[20], activation_code[20], bbs_number[10];
extern int lunatix_state;
#else
/* LUNATIX.C defines the variables; the compiler addresses them through DS only where no extern came first */
#ifndef LUNATIX_GLOBALS
extern int number_blocked, show_reg_names, allow_transfers, cycle_lines, cycle_threshold, prompt_hidden;
extern char bonus_trips;
extern int keep_colors, delete_days, mail_days, user_online, closet_fights, player_fights, max_players;
extern short game_won;
extern int elevator_igms;
extern short same_sex_flirts, adult_age;
extern int foe_weapon, foe_armor, foe_level, foe_hits, fight_room, stash_event, registered, two_user_license, online_count;
extern struct module lunatix_module;
extern char dashes[16], game_version[6], hospital_name[40], sysop_key[20], last_player[25], last_time[10], level_key[20], igm_text[275];
extern int unused_count;
extern char *news_format;
extern unsigned player_size;
extern int script_size;
extern char *color_buf, *line_buf, *file_text, *spare_buf;
extern char random_line1[300], random_line2[300];
extern int mail_limit;
extern short show_promo, allow_winner;
extern int module_state;
extern char *igm_command;
extern long *clock_ptr;
extern int max_igm_level, level_over, level_under, my_attack, foe_defense, my_defense, foe_damage, foe_attack, my_damage;
extern float my_factor, foe_factor, luck_low, luck_high;
extern long won_gold, won_exp, stolen_bank, stolen_exp;
extern short foe_new_level, my_new_level;
extern char text1[275], text2[275], text3[275], unused_text[100];
extern char wall_lines[16][256];
extern char color_key;
extern unsigned read_size;
extern struct user *target_user;
extern struct player lun, oth;
extern struct script igm;
extern struct letter mail;
extern struct onrec online[257];
extern struct sortrec sorts[502];
extern FILE *main_msgs, *room_msgs, *title_msgs, *save_file, *today_file, *yesterday_file, *unused_file, *work_file, *mail_file;
extern char reg_sysop[60], reg_bbs[60], reg_code1[20], reg_code2[20], activation_code[20], bbs_number[10];
extern int lunatix_state;
#endif
#endif

void init__lunatix(void);
int lunatix_logon(void);
short lunret(void);
void lunsd(void);
int mainhandler(void);
int startgame(void);
int preplaymenu(void);
short inglobal(void);
int playgame(void);
void displayroom(short room);
void printcolor(char *p);
void lunatix_status(void);
void viewdaily(int flag);
void showmainprompt(void);
int attack(int flag);
void lunatix_huprou(void);
short findthelevel(long value);
void syscopy(char *from,char *to);
char *setstring(char *s,char *a,char *b);
void setinputlen(int n);
int special(void);
void viewstats(void);
void viewedit(void);
char *colorcode(char *text,int allow_same);
long goldfromeach(int n);
long expfromeach(int level);
int monminhp(int n);
void showroomprompt(short mode);
char *itemname(int item);
int processmail(void);
long weaponcost(short n);
char *pad(char *text, short width);
char *prefix(char *text, short width);
char *fixlen(char *text);
void escaped(int mode);
void listitems(void);
char *loanpaytext(unsigned char digit);
void initwall(void);
char *mcicode(char *text);
void loadplayer(char *text,int mode);
void findplayer(char *p);
int PlayerInit(char *text);
char *whereat(int room);
int buildigmlist(void);
void blankplayer(void);
int weaponadd(int n);
int defenseadd(int n);
long uptonext(int level);
int gethitlev(int first, int second, float low, float high);
void showedithelp(int n);
void changeplayer(void);
char *midstring(char *text,int first,int last);
void viewmap(void);
int hasitem(int n);
void giveitem(int n);
void removeitem(int n);
int hasstat(short n);
void givestat(short n);
void removestat(short n);
char *randomline(char *name);
char *readline(short n,char *name);
int issharedroom(int n);
void qswitch(int first, int second);
void qshell(int count);
int getigmval(char *text);
void cnfload(void);
void configedit(void);
void showeditcnf(int n);
void changecnf(void);
void cnfsave(void);
void setval(char *p);
int ifval(char *text);
int igmrand(char *text);
void copyto(char *text);
void swapcase(char *text, int mode);
void stripit(char *text);
void string_e(char *p);
void string_mid(char *s);
int string_endswith(char *text);
int string_beginswith(char *s);
int string_inside(char *text);
int string_sameas(char *p);
void hallfame(void);
void whoishere(void);
char *makecolor(int foreground, int background, int attribute);
void setcolor(int a,int b);
char *prompt(int n);
void writemail(char *first, char *second, char *text, int value);
void readmail(void);
void goigm(char *name, char *label, int save);
void begngame(void);
void reload(int which);
void position(int row,int column);
void listonline(void);
int isvowel(char c);
int validatename(char *text);
void tag(int reason);
void showtitle(void);
char *newcode(void);
void addonline(void);
char *monstername(int n);
int getrandom(int low,int high);
char *absolute(char *p);
char *removecolor(char *p);
long getlongvalue(long amount,float low,float high);
int getvalue(int a,float b,float c);
void saystuff(char *text, int mode, int room);
void showstart78(void);
void whisper(char *who,char *text);
void direct(char *who,char *text,int room);
void game_just_won(void);
void notifywin(void);
char *make_date(void);
char *make_time(void);
void action(char *text, char *message, char *success);
int getaction(void);
char *getdefuse(short n);
char getyesno(void);
char *getwepuse(short n);
void qmadlib(short n);
int background(int n);
int foreground(int n);
short getmaxhits(short level);
short healahit(int level);
char *nursename(short n);
char *getwepname(short n);
char *getdefname(short level);
char *hisher(char c);
void saveonlinestat(int n);
void removeonline(char *key, int notify);
char *alltrim(char *text);
void dotrim(char *text);
void maint(void);
char *replace(char *text, char from, char to);
void text_before(void);
void text_after(void);
char *ucase(char *s);
char *lcase(char *text);
char *ocase(char *text);
char *mcase(char *p);
char *makecode(char *text, int a, int b, int c);
void lun_compatible(int number, char *text);
void pressenter(void);
void memsave(void);
void memload(void);
void savegame(short n);
char *getclassname(short n);
void showstartmenu(void);
void exitgame(void);
