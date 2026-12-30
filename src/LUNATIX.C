#ifndef GCWINNT
#define LUNATIX_GLOBALS
#endif
#include "lunatix.h"

int number_blocked = 0;
int show_reg_names = 1;
int allow_transfers = 0;
int cycle_lines = 0;
int cycle_threshold = 10;
int prompt_hidden = 0;
char bonus_trips = 5;
int keep_colors = 0;
int delete_days = 15;
int mail_days = 5;
int user_online = 0;
int closet_fights = 20;
int player_fights = 1;
int max_players = 250;
short game_won = 0;
int elevator_igms = 0;
short same_sex_flirts = 0;
short adult_age = 18;
int foe_weapon = 0;
int foe_armor = 0;
int foe_level = 0;
int foe_hits = 0;
int fight_room = 0;
int stash_event = 0;
int registered = 0;
int two_user_license = 0;
int online_count = 0;

struct module lunatix_module = {
    "",
    lunatix_logon,
    lunret,
    lunatix_status,
    inglobal,
    0,
    lunatix_huprou,
    maint,
    0,
    lunsd
};

char dashes[16];
#ifdef GCWINNT
char version[6];
#else
char game_version[6];
#endif
char hospital_name[40];
char sysop_key[20];
char last_player[25];
char last_time[10];
char level_key[20];
char igm_text[275];
int unused_count; /* (sic) Unused storage fixes the original global layout. */
char *news_format;
unsigned player_size;
int script_size;
char *color_buf;
char *line_buf;
char *file_text;
char *spare_buf;
char random_line1[300];
char random_line2[300];
int mail_limit;
short show_promo;
short allow_winner;
int module_state;
char *igm_command;
long *clock_ptr;
int max_igm_level;
int level_over;
int level_under;
int my_attack;
int foe_defense;
int my_defense;
int foe_damage;
int foe_attack;
int my_damage;
float my_factor;
float foe_factor;
float luck_low;
float luck_high;
long won_gold;
long won_exp;
long stolen_bank;
long stolen_exp;
short foe_new_level;
short my_new_level;
char text1[275];
char text2[275];
char text3[275];
char unused_text[100]; /* (sic) Unused storage fixes the original global layout. */
char wall_lines[16][256];
char color_key;
unsigned read_size;
struct user *target_user;
struct player lun;
struct player oth;
struct script igm;
struct letter mail;
struct onrec online[257];
struct sortrec sorts[502];
FILE *main_msgs;
FILE *room_msgs;
FILE *title_msgs;
FILE *save_file;
FILE *today_file;
FILE *yesterday_file;
FILE *unused_file; /* (sic) Unused storage fixes the original global layout. */
FILE *work_file;
FILE *mail_file;
char reg_sysop[60];
char reg_bbs[60];
char reg_code1[20];
char reg_code2[20];
char activation_code[20];
char bbs_number[10];
int lunatix_state;

#ifdef GCWINNT
/* Open our files, read the options and register the hospital with the host.
 * Original address: 0x0040115C.
 */
#else
/* Open our files, read the options and register the hospital with the host.
 * Original address: 0002:0000.
 */
#endif
void init__lunatix(void)
{
    int a = 0, b = 0, c = 0, d = 0;
    stzcpy(lunatix_module.descrp, gmdnam("LUNATIX.MDF"), 25);
    shocst("Lunatix Version 5.3F", "Initialized Successfully");
    lunatix_state = register_module(&lunatix_module);
    module_state = lunatix_state;
    lun_compatible(lunatix_state, "Lunatix 5.3F");
    strcpy(dashes, "---");
    title_msgs = opnmsg("cwdtitle.mcv");
    room_msgs = opnmsg("cwdrooms.mcv");
    globalcmd(mainhandler);
    bbs_number[0] = bturno[0];
    bbs_number[1] = bturno[1];
    bbs_number[2] = bturno[2];
    bbs_number[3] = bturno[3];
    bbs_number[4] = bturno[4];
    bbs_number[5] = bturno[5];
    bbs_number[6] = bturno[6];
    bbs_number[7] = bturno[7];
    bbs_number[8] = 0;
    if (bbs_number[0] == '6' && bbs_number[3] == '4' &&
        bbs_number[5] == '7' && bbs_number[1] == '7' &&
        bbs_number[4] == '1' && bbs_number[6] == '6' &&
        bbs_number[2] == '9' && bbs_number[7] == '1') {
        number_blocked = 1;
        bbs_number[0] = '0';
        bbs_number[1] = '0';
        bbs_number[2] = '0';
        bbs_number[3] = '0';
        bbs_number[4] = '0';
        bbs_number[5] = '0';
        bbs_number[6] = '0';
        bbs_number[7] = '0';
    }
    srand(now() + today());
#ifdef GCWINNT
    strcpy(version, "5.3F");
#else
    strcpy(game_version, "5.3F");
#endif
    max_igm_level = 16;
    color_buf = alcmem(1048);
    line_buf = alcmem(275);
    file_text = alcmem(275);
    spare_buf = alcmem(275);
    main_msgs = opnmsg("cwdlunat.mcv");
    news_format = stgopt(54);
    while (b == 0) {
        a++;
        if (a > 10) catastro("the \"CWDLSAVE.DAT\" player save file could not initialize!");
        if ((save_file = fopen("cwdlsave.dat", "r+b")) == 0) {
            if ((save_file = fopen("cwdlsave.dat", "wb")) == 0)
                catastro("The \"CWDLSAVE.DAT\" player save file could not initialize!");
            fclose(save_file);
            save_file = 0;
        } else b = 1;
    }
    while (d == 0) {
        c++;
        if (c > 10) catastro("the \"CWDTODAY.TXT\" player save file could not initialize!");
        if ((today_file = fopen("cwdtoday.txt", "r+t")) == 0) {
            if ((today_file = fopen("cwdtoday.txt", "wt")) == 0)
                catastro("the \"CWDTODAY.TXT\" player save file could not initialize!");
            fclose(today_file);
            today_file = 0;
        } else d = 1;
    }
    d = 0;
    c = 0;
    while (d == 0) {
        c++;
        if (c > 10) catastro("the \"CWDYESTR.TXT\" player save file could not initialize!");
        if ((yesterday_file = fopen("cwdyestr.txt", "r+t")) == 0) {
            if ((yesterday_file = fopen("cwdyestr.txt", "wt")) == 0)
                catastro("the \"CWDYESTR.TXT\" player save file could not initialize!");
            fclose(yesterday_file);
            yesterday_file = 0;
        } else d = 1;
    }
    strncpy(line_buf, randomline("lun5data\\lunrand1.txt"), 79);
    strcpy(random_line1, colorcode(line_buf, 0));
    strncpy(line_buf, randomline("lun5data\\lunrand2.txt"), 79);
    strcpy(random_line2, colorcode(line_buf, 0));
    initwall();
    if ((mail_file = fopen("cwdlmail.dat", "r+b")) == 0) {
        if ((mail_file = fopen("cwdlmail.dat", "wb")) == 0)
            catastro("The \"CWDLMAIL.DAT\" player mail file could not initialize!");
    }
    if ((work_file = fopen("CwdLErr0.log", "r+t")) == 0) {
        if ((work_file = fopen("CwdLErr0.log", "wb")) == 0)
            catastro("The \"CWDLERR0.LOG\" error log file could not initialize!");
        else
            fprintf(work_file, "Lunatix IGM Script: Error Log\n");
    }
    fclose(work_file);
    tag(0);
    cnfload();
    registered = 0;
    strcpy(text3, makecode(reg_bbs, 2, 4, 15));
    strcpy(text1, makecode(reg_sysop, 2, 4, 15));
    strcpy(text2, makecode(bbs_number, 2, 4, 15));
    if (sameas(reg_code1, text1) && sameas(reg_code2, text3) &&
        sameas(activation_code, text2))
        registered = getrandom(1, 9999);
    if (registered == 0) {
        strcpy(text3, makecode(reg_bbs, 3, 5, 17));
        strcpy(text1, makecode(reg_sysop, 3, 5, 17));
        strcpy(text2, makecode(bbs_number, 3, 5, 17));
        if (sameas(reg_code1, text1) && sameas(reg_code2, text3) &&
            sameas(activation_code, text2)) {
            registered = getrandom(1, 9999);
            two_user_license = 1;
        }
    }
    player_size = sizeof(struct player);
    script_size = sizeof(struct script);
    dclvda(player_size + player_size + script_size + 1);
    elevator_igms = buildigmlist();
}

#ifdef GCWINNT
/* Check for news when a patient logs on.
 * Original address: 0x00401849.
 */
#else
/* Check for news when a patient logs on.
 * Original address: 0002:0673.
 */
#endif
int lunatix_logon(void)
{
    if (show_promo != 0) {
        setmbk(main_msgs);
        prfmsg(47);
        outprf(usrnum);
    }
    return 0;
}

#ifdef GCWINNT
/* Return control to the right hospital prompt.
 * Original address: 0x00401877.
 */
#else
/* Return control to the right hospital prompt.
 * Original address: 0002:06B0.
 */
#endif
short lunret(void)
{
 int n;
 if(number_blocked) {n=getrandom(1,40);if(n==3)return 0;}
 setmbk(main_msgs);
 if(game_won && usrptr->substt!=78) {
 notifywin();outprf(usrnum);
 if(usrptr->substt>0) {removestat(9);removeonline(lun.id,1);}
 usrptr->substt=78;
 return 1;
 }
 rstrin();
 if(strchr(input,*(unsigned char *)&color_key) && *(unsigned char *)&color_key!='`') {
 strncpy(text1,replace(input,color_key,96),250);strcpy(input,text1);
 }
 parsin();
 if(usrptr->substt>=0 && usrptr->substt<=15)return startgame();
 if(usrptr->substt>=18 && usrptr->substt<=19)return preplaymenu();
 if(usrptr->substt>=20 && usrptr->substt<=21)return playgame();
 if(usrptr->substt>=24 && usrptr->substt<=35){btuinj(usrnum,240);return 1;}
 if(usrptr->substt>=40 && usrptr->substt<=84)return special();
 return 1;
}

#ifdef GCWINNT
/* Close the hospital files when the host shuts down.
 * Original address: 0x00401A0B.
 */
#else
/* Close the hospital files when the host shuts down.
 * Original address: 0002:089B.
 */
#endif
void lunsd(void)
{
 if(save_file) { fclose(save_file); save_file=0; }
 if(main_msgs) { clsmsg(main_msgs); main_msgs=0; }
 if(room_msgs) { clsmsg(room_msgs); room_msgs=0; }
 if(title_msgs) { clsmsg(title_msgs); title_msgs=0; }
 if(today_file) { fclose(today_file); today_file=0; }
 if(yesterday_file) { fclose(yesterday_file); yesterday_file=0; }
 if(work_file) { fclose(work_file); work_file=0; }
 if(mail_file) { fclose(mail_file); mail_file=0; }
}

#ifdef GCWINNT
/* Send this line of input to the active part of the game.
 * Original address: 0x00401AF1.
 */
#else
/* Send this line of input to the active part of the game.
 * Original address: 0002:09CF.
 */
#endif
int mainhandler(void)
{
    if (margc == 2 && haskey(sysop_key) &&
        sameas(margv[0], "LUN") &&
        sameas(margv[1], "MAINT") &&
        usrptr->state != lunatix_state) {
        maint();
        printcolor("\n`!Lunatix `@Maintenance Program `!Has just been executed!\n");
        outprf(usrnum);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* Admit a patient and collect the details for a new character.
 * Original address: 0x00401B77.
 */
#else
/* Admit a patient and collect the details for a new character.
 * Original address: 0002:0A75.
 */
#endif
int startgame(void)
{
 char msg[256];
 char clean[22];
 if(usrptr->substt==0) {
  blankplayer();
  strncpy(lun.userid,usaptr,0x1e);
  btuxnf(usrnum,0,0x13);
  memsave();
  showtitle();
  outprf(usrnum);
  usrptr->substt=1;
  return 1;
 }
 if(usrptr->substt==1) {
  memload();
  strcpy(text2,pad(hospital_name,0x16));
  strcat(text2," ");
  prfmsg(1,text2);
  if(registered>0 && strlen(reg_sysop)>4 && strlen(reg_bbs)>4 && two_user_license==0) {
   if(show_reg_names!=0) sprintf(msg,"`@   Lunatix is `^REGISTERED `@to `$%s `@of `$%s`@.\n\n",reg_sysop,reg_bbs);
   else sprintf(msg,"`@   Lunatix has been `^REGISTERED `@on this BBS!!\n\n");
   printcolor(msg);
  } else if(registered>0 && strlen(reg_sysop)>4 && strlen(reg_bbs)>4) {
   if(show_reg_names!=0) sprintf(msg,"`@ Lunatix is `72-USER `^REGISTERED `@to `$%s `@of `$%s`@.\n\n",reg_sysop,reg_bbs);
   else sprintf(msg,"`@ Lunatix is `^REGISTERED `8(2-user license) `@on this BBS!!\n\n");
   printcolor(msg);
  } else {
   sprintf(msg,"\n%c[A     `8L`4unatix `8i`4s ```4UNREGISTERED ```8c`4urrently!\n\n",0x1b);
   printcolor(msg);
  }
  outprf(usrnum);
  lun.counter=0;
  usrptr->substt=0x20;
  memsave();
  loadplayer(usaptr,1);
  return 1;
 }
 if(usrptr->substt==2) {
  char c=color_key;
  memload();
  if(sameas(lun.name,"NEW!?!?!")) {
   prfmsg(5,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,(unsigned char)c,0x25);
   setcolor(0xe,0);
   usrptr->substt=5;
   setinputlen(0x14);
   goto ask_name; /* (sic) BCC shares this name-entry block; duplication changes emitted branches. */
  }
  lun.mail_ready=0;
  lun.room=0;
  if(strchr(lun.name,0x25)!=0) {
   strcpy(msg,replace(lun.name,0x25,0x5e));
   strcpy(lun.name,msg);
  }
  memsave();
  if(online_count>=2 && two_user_license!=0) {
   showstart78();
   usrptr->substt=0x4e;
   return 1;
  }
  addonline();
  saveonlinestat(1);
  showstartmenu();
  usrptr->substt=0x12;
  return 1;
 }
ask_name:
 if(usrptr->substt==5) {
  memload();
  setinputlen(0x14);
  printcolor("\n`$Who ya wanna be? `6(Your Patient Name)`$: ");
  usrptr->substt=3;
  outprf(usrnum);
  return 1;
 }
 if(usrptr->substt==3) {
  char unused_buf[512];
  char tmp[21]=" ";
  int err;
  strcpy(clean,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
  setcolor(3,0);
  unused_buf[0]=0; /* (sic) Dead store preserves the original stack/code layout. */
  memload();
  rstrin();
  strncpy(tmp,input,0x14);
  strcpy(clean,fixlen(tmp));
  if(strlen(clean)<1) {
   exitgame();
   return 0;
  }
  err=validatename(clean);
  if(err==1) printcolor("`!No... your name cannot contain any spaces!!!\n");
  if(err==2) printcolor("`!No... your name must be at least 2 letters long!\n");
  if(err!=0) {
   printcolor("\n`$Who ya wanna be? `6(Think about it...)`$: ");
   usrptr->substt=3;
   outprf(usrnum);
   return 1;
  }
  strcpy(lun.entry,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
  strncpy(lun.entry,clean,0x14);
  usrptr->substt=4;
  lun.counter=3;
  memsave();
  loadplayer(lun.entry,5);
  return 1;
 }
 if(usrptr->substt==4) {
  char c;
  memload();
  c=getyesno();
  if(c!='Y') {
   usrptr->substt=5;
   setinputlen(0x14);
   goto ask_name; /* (sic) BCC shares this name-entry block; duplication changes emitted branches. */
  }
#ifdef GCWINNT
  lun.sex=usaptr[0xd5];
#else
  lun.sex=usaptr->sex;
#endif
  strcpy(lun.name,lun.entry);
  usrptr->substt=6;
  memsave();
 }
ask_illness:
 if(usrptr->substt==6) {
  memload();
  prfmsg(6,hospital_name);
  setcolor(0xe,0);
  prf("---> ");
  usrptr->substt=7;
  outprf(usrnum);
  return 1;
 }
 if(usrptr->substt==7) {
  char ch;
  memload();
  rstrin();
  ch=input[0];
  usrptr->substt=6;
  if(ch=='H' || ch=='h') { lun.illness=1; usrptr->substt=8; }
  if(ch=='M' || ch=='m') { lun.illness=2; usrptr->substt=8; }
  if(ch=='P' || ch=='p') { lun.illness=3; usrptr->substt=8; }
  if(usrptr->substt==6) goto ask_illness; /* (sic) BCC shares this illness-entry block; duplication changes emitted branches. */
  prfmsg(8,hospital_name);
  qmadlib(1);
  outprf(usrnum);
  usrptr->substt=9;
  memsave();
  return 1;
 }
 if(usrptr->substt==9) {
  memload();
  rstrin();
  if(strlen(input)<3) {
   qmadlib(1);
   outprf(usrnum);
   usrptr->substt=9;
   return 1;
  }
  strncpy(lun.room_shape,input,0xa);
  usrptr->substt=0xa;
  qmadlib(2);
  outprf(usrnum);
  memsave();
  return 1;
 }
 if(usrptr->substt==0xa) {
  memload();
  rstrin();
  if(strlen(input)<3) {
   qmadlib(2);
   outprf(usrnum);
   usrptr->substt=0xa;
   return 1;
  }
  strncpy(lun.room_color,input,0xa);
  usrptr->substt=0xb;
  qmadlib(3);
  outprf(usrnum);
  memsave();
  return 1;
 }
 if(usrptr->substt==0xb) {
  memload();
  rstrin();
  if(strlen(input)<3) {
   qmadlib(3);
   outprf(usrnum);
   usrptr->substt=0xb;
   return 1;
  }
  strncpy(lun.ceiling_thing,input,0xa);
  usrptr->substt=0xc;
  qmadlib(4);
  outprf(usrnum);
  memsave();
  return 1;
 }
 if(usrptr->substt==0xc) {
  memload();
  rstrin();
  if(strlen(input)<3) {
   qmadlib(4);
   outprf(usrnum);
   usrptr->substt=0xc;
   return 1;
  }
  strncpy(lun.pictured_person,input,0x14);
  usrptr->substt=0xd;
  qmadlib(5);
  outprf(usrnum);
  memsave();
  return 1;
 }
 if(usrptr->substt==0xd) {
  memload();
  rstrin();
  if(strlen(input)<3) {
   qmadlib(5);
   outprf(usrnum);
   usrptr->substt=0xd;
   return 1;
  }
  strncpy(lun.room_adjective,input,0xa);
  usrptr->substt=0xe;
  memsave();
  printcolor("\n`3Dr. Hammer looks over his notes and asks `2\"Is this correct?\"\n\n");
  sprintf(msg,"`6%s, %s, %s, %s, and %s?\n\n",lun.room_shape,lun.room_color,lun.ceiling_thing,lun.pictured_person,lun.room_adjective);
  printcolor(msg);
  setinputlen(1);
  printcolor("`3He intently waits for your answer. Is this information correct? `$(Y/N): ");
  outprf(usrnum);
  return 1;
 }
 if(usrptr->substt==0xe) {
  char c;
  memload();
  c=getyesno();
  if(c!='Y') {
   prf("\n");
   usrptr->substt=9;
   qmadlib(1);
   outprf(usrnum);
   return 1;
  }
  setinputlen(0x80);
  if(strchr(lun.name,0x25)!=0) {
   strcpy(msg,replace(lun.name,0x25,0x5e));
   strcpy(lun.name,msg);
  }
  lun.mail_ready=0;
  fseek(save_file,0L,2);
  lun.file_pos=ftell(save_file);
  memsave();
  fwrite(lun.userid,player_size,1,save_file);
  fseek(save_file,0L,0);
  strcpy(text2,hisher(lun.sex));
  strcpy(msg,randomline("lun5data\\lunbegin.txt"));
  strcpy(text3,setstring(msg,lun.name,text2));
  fseek(today_file,0L,2);
  fprintf(today_file,"`@A new patient, `$%s`h`(, `@was brought to `#%s `@today!\n",lun.name,hospital_name);
  fprintf(today_file,"%s",text3);
  fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
  if(online_count>=2 && two_user_license!=0) {
   showstart78();
   usrptr->substt=0x4e;
   return 1;
  }
  addonline();
  showstartmenu();
  usrptr->substt=0x12;
  return 1;
 }
 return 0;
}

#ifdef GCWINNT
/* Handle the menu before a patient enters the hospital.
 * Original address: 0x0040277A.
 */
#else
/* Handle the menu before a patient enters the hospital.
 * Original address: 0002:15AE.
 */
#endif
int preplaymenu(void)
{
 memload();
 lun.room=0;
 memsave();
 if(usrptr->substt==0x12) {
  if(margc==0) {
  show_menu_prompt:
   setcolor(9,0);
   prf(prompt(7));
   usrptr->substt=0x12;
   outprf(usrnum);
   return 1;
  }
  if(sameas(margv[0],"FIND")) {
   listonline();
#ifdef GCWINNT
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
   {
       setcolor(9,0);
       prf(prompt(7));
       usrptr->substt=0x12;
       outprf(usrnum);
       return 1;
   }
#endif
  }
  if(sameas(margv[0],"ITEMS")) {
   listitems();
#ifdef GCWINNT
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
   {
       setcolor(9,0);
       prf(prompt(7));
       usrptr->substt=0x12;
       outprf(usrnum);
       return 1;
   }
#endif
  }
  if(margv[0][0]=='/' && strlen(margv[0])>1 && margc>=2) {
   strcpy(text1,midstring(margv[0],1,strlen(margv[0])));
   rstrin();
   whisper(text1,margv[1]);
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
  }
  if(sameas(margv[0],"SAY")) {
   if(margc==1) {
    usrptr->substt=0x39;
    lun.return_step=0x12;
    memsave();
    strcpy(text1,prompt(0x39));
    printcolor(text1);
    outprf(usrnum);
    return 1;
   }
   rstrin();
   saystuff(margv[1],0,-1);
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
  }
  if(sameas(margv[0],"LUNREGINFO")) {
   if(registered>0) {
    sprintf(text1,"`3Registered to `8[`^%s`8] `3of `8[`^%s`8]`3.\n",reg_sysop,reg_bbs);
    printcolor(text1);
    if(two_user_license==0) printcolor("`9(Unlimited user license)\n");
    if(two_user_license!=0) printcolor("`9(2-user license)\n");
   } else {
    printcolor("`7Lunatix is not registered on this BBS.\n");
   }
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
  }
  if(margc==1) {
   if(sameas(margv[0],"?")) {
    prompt_hidden=1;
    showstartmenu();
    prompt_hidden=0;
    usrptr->substt=0x12;
    return 1;
   }
   if(sameto("ACTION",margv[0])) {
    if(lun.illness==1) prfmsg(0x4d);
    if(lun.illness==2) prfmsg(0x4e);
    if(lun.illness==3) prfmsg(0x4f);
    pressenter();
    usrptr->substt=0x13;
    outprf(usrnum);
    return 1;
   }
   if(sameas(margv[0],"V")) {
    viewstats();
    usrptr->substt=0x13;
    return 1;
   }
   if(sameas(margv[0],"S")) {
    if(haskey(sysop_key)) {
     prfmsg(0x44);
     pressenter();
     outprf(usrnum);
     usrptr->substt=0x13;
     return 1;
    }
    strncpy(line_buf,randomline("lun5data\\lunsysno.txt"),0x4f);
    printcolor(line_buf);
#ifdef GCWINNT
    goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
    {
        setcolor(9,0);
        prf(prompt(7));
        usrptr->substt=0x12;
        outprf(usrnum);
        return 1;
    }
#endif
   }
   if(sameas(margv[0],"C")) {
    usrptr->substt=0x13;
    strcpy(igm.str[8],"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    igm.saved_pos=0;
    igm.saved_input_max=0;
    igm.saved_loop_pos=0;
    goigm("lun5docs\\whatsnew.doc","\0",1); /* (sic) Explicit terminator preserves Borland string pooling. */
    return 1;
   }
   if(sameas(margv[0],"I")) {
    usrptr->substt=0x13;
    strcpy(igm.str[8],"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    igm.saved_pos=0;
    igm.saved_input_max=0;
    igm.saved_loop_pos=0;
    goigm("lun5data\\lundoc.txt","\0",1); /* (sic) Explicit terminator preserves Borland string pooling. */
    return 1;
   }
   if(sameas(margv[0],"L")) {
    usrptr->substt=0x13;
    lun.counter=10;
    loadplayer(" ",4);
    prfmsg(4);
    outprf(usrnum);
    return 1;
   }
   if(sameas(margv[0],"X")) {
    exitgame();
    return 0;
   }
   if(sameas(margv[0],"G")) {
    if(lun.hits>0) {
     printcolor("`!... `7What? You're not dead? `!...\n");
     goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
    }
    givestat(0xc);
    memsave();
    savegame(0);
    goto enter_hospital; /* (sic) BCC shares this admission tail; inlining changes emitted branches. */
   }
   if(sameas(margv[0],"BUSY")) {
    if(!hasstat(0x14)) {
     prfmsg(0x48);
     givestat(0x14);
    } else {
     prfmsg(0x49);
     removestat(0x14);
    }
    memsave();
    saveonlinestat(5);
#ifdef GCWINNT
    goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
    {
        setcolor(9,0);
        prf(prompt(7));
        usrptr->substt=0x12;
        outprf(usrnum);
        return 1;
    }
#endif
   }
   if(sameas(margv[0],"MODE")) {
    if(!hasstat(0x15)) {
     printcolor("\n`5Expert mode is now `$ON. `5Type `#MODE `5to turn it back off.\n");
     printcolor("`6Menus will no longer be shown so you can play quicker now.\n");
     printcolor("`6To see a menu in expert mode, you can still use `$? `6to re-display.\n\n");
     givestat(0x15);
    } else {
     printcolor("\n`5Expert mode is now `$OFF. `5Type `#MODE `5to turn it back on.\n");
     printcolor("`6use `$? `6to re-show your menu if needed now.\n\n");
     removestat(0x15);
    }
    memsave();
#ifdef GCWINNT
    goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
    {
        setcolor(9,0);
        prf(prompt(7));
        usrptr->substt=0x12;
        outprf(usrnum);
        return 1;
    }
#endif
   }
   if(sameas(margv[0],"B")) {
    removestat(0xc);
    memsave();
    savegame(0);
   enter_hospital:
    lun.room=1;
    saveonlinestat(1);
    memsave();
    usrptr->substt=0x40;
    if(lun.idle_days>0 && lun.guard_pay>0) lun.guard_pay=-1;
    readmail();
    return 1;
   }
   if(sameas(margv[0],"D")) {
    lun.mail_ready=1;
    memsave();
    usrptr->substt=0x13;
    viewdaily(1);
    return 1;
   }
   if(sameas(margv[0],"Y")) {
    usrptr->substt=0x13;
    viewdaily(0);
    return 1;
   }
  }
  my_damage=getaction();
  if(my_damage==1) {
   action(margv[1],text2,text3);
#ifdef GCWINNT
   goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
   {
       setcolor(9,0);
       prf(prompt(7));
       usrptr->substt=0x12;
       outprf(usrnum);
       return 1;
   }
#endif
  }
#ifdef GCWINNT
  if(my_damage==2) goto show_menu_prompt; /* (sic) BCC shares this menu epilogue; inlining changes emitted branches. */
#else
  if(my_damage==2) { setcolor(9,0);
   prf(prompt(7));
   usrptr->substt=0x12;
   outprf(usrnum);
   return 1; }
#endif
 }
 if(usrptr->substt==0x13) {
  showstartmenu();
  usrptr->substt=0x12;
  return 1;
 }
 prfmsg(0x25);
 setcolor(9,0);
 prf(prompt(7));
 usrptr->substt=0x12;
 outprf(usrnum);
 return 1;
}

#ifdef GCWINNT
/* Tell the host whether this patient is still in the game.
 * Original address: 0x00402F57.
 */
#else
/* Tell the host whether this patient is still in the game.
 * Original address: 0002:1D52.
 */
#endif
short inglobal(void)
{
 target_user=usroff(othusn);
 if(target_user->substt==47)return 0;
 if(target_user->substt==56)return 0;
 if(target_user->substt==5)return 0;
 if(target_user->substt==3)return 0;
 if(target_user->substt==4)return 0;
 btuxmn(othusn,prfbuf);target_user->flags|=INJOIP;return 1;
}

#ifdef GCWINNT
/* Handle commands in the hospital rooms.
 * Original address: 0x00402FCB.
 */
#else
/* Handle commands in the hospital rooms.
 * Original address: 0002:1DDC.
 */
#endif
int playgame(void)
{
    memload();
    if (usrptr->substt == 0x14) {
        if (!margc) {
            if (lun.room == 0x17) {
                sprintf(text1, "`!Each line you type will be `3mailed `!to `&%s`h`(.\n", oth.name);
                printcolor(text1);
                printcolor("`3Type a line to send or type `^SEND `3by itself to return to your room.\n");
                setinputlen(0x4c);
            }
            whoishere();
            showmainprompt();
            return 1;
        }
        if (margc) {
            if (margv[0][0] == '/' && strlen(margv[0]) > 1 && margc >= 2) {
                strcpy(text1, midstring(margv[0], 1, strlen(margv[0])));
                rstrin();
                whisper(text1, margv[1]);
                showmainprompt();
                return 1;
            }
            if (margv[0][0] == '>' && strlen(margv[0]) > 1 && margc >= 2 && issharedroom(lun.room)) {
                strcpy(text1, midstring(margv[0], 1, strlen(margv[0])));
                rstrin();
                direct(text1, margv[1], lun.room);
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "SAY")) {
                if (margc == 1) {
                    usrptr->substt = 0x39;
                    strcpy(text1, prompt(0x39));
                    printcolor(text1);
                    outprf(usrnum);
                    return 1;
                }
                rstrin();
                saystuff(margv[1], 0, -1);
                showmainprompt();
                return 1;
            }
        }
        if (margc >= 1 || lun.room == 0x17) {
            if (sameas(margv[0], "?")) {
                if (lun.room == 0x1c) {
                    igm.file_pos = igm.loop_pos;
                    memsave();
                    btuinj(usrnum, 0xf0);
                    usrptr->substt = 0x1b;
                    return 1;
                }
                prompt_hidden = 1;
                displayroom(lun.room);
                prompt_hidden = 0;
                outprf(usrnum);
                usrptr->substt = 0x14;
                return 1;
            }
            if (sameas(margv[0], "V")) {
                viewstats();
                usrptr->substt = 0x15;
                return 1;
            }
            if (sameto("ACTION", margv[0])) {
                if (lun.illness == 1) {
                    prfmsg(0x4d);
                }
                if (lun.illness == 2) {
                    prfmsg(0x4e);
                }
                if (lun.illness == 3) {
                    prfmsg(0x4f);
                }
                pressenter();
                usrptr->substt = 0x15;
                outprf(usrnum);
                return 1;
            }
            if (sameas(margv[0], "ITEMS")) {
                listitems();
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "FIND")) {
                listonline();
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "HELP")) {
                if (lun.room != 0x1c && lun.room != 0x1e && lun.room != 0x1f) {
                    usrptr->substt = 0x15;
                    strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                    igm.saved_pos = 0L;
                    igm.saved_input_max = 0L;
                    igm.saved_loop_pos = 0L;
                    goigm("lun5data\\lundoc.txt", "\0", 1); /* (sic) Explicit terminator preserves Borland string pooling. */
                    return 1;
                }
                printcolor("`&Naaah... `&You don't `&need any `&help... `&now `&do you???\n");
                outprf(usrnum);
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "MAP")) {
                viewmap();
                usrptr->substt = 0x15;
                return 1;
            }
            if (sameas(margv[0], "LIST") && (lun.room == 0x17 || lun.room == 0xd || lun.room == 0xe || lun.room == 0x11 || lun.room == 0x1e || lun.room == 0x20)) {
                printcolor("\n`5Don't worry about that right now....\n");
                printcolor("`5It would only cause problems....\n\n");
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "BUSY")) {
                if (!hasstat(0x14)) {
                    prfmsg(0x48);
                    givestat(0x14);
                } else {
                    prfmsg(0x49);
                    removestat(0x14);
                }
                memsave();
                saveonlinestat(5);
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "MODE")) {
                if (!hasstat(0x15)) {
                    printcolor("\n`5Expert mode is now `$ON. `5Type `#MODE `5to turn it back off.\n");
                    printcolor("`6Menus will no longer be shown so you can play quicker now.\n");
                    printcolor("`6To see a menu in expert mode, you can still use `$? `6to re-display.\n\n");
                    givestat(0x15);
                } else {
                    printcolor("\n`5Expert mode is now `$OFF. `5Type `#MODE `5to turn it back on.\n");
                    printcolor("`6use `$? `6to re-show your menu if needed now.\n\n");
                    removestat(0x15);
                }
                memsave();
                showmainprompt();
                return 1;
            }
            if (sameas(margv[0], "LIST")) {
                usrptr->substt = 0x15;
                lun.counter = 0xaL;
                loadplayer(" ", 4);
                prfmsg(4);
                outprf(usrnum);
                return 1;
            }
            if (sameas(margv[0], "LUN") && lun.room != 1 && haskey(sysop_key)) {
                printcolor("`4-- `3You must be in \"Your Room\" to use Sysop Commands.\n");
                showmainprompt();
                return 1;
            }
            if (lun.room == 1) {
                if (sameas(margv[0], "T")) {
                    strcpy(text1, colorcode(lun.guard_name, 0));
                    if (!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) {
                        prfmsg(0x50);
                        showmainprompt();
                        return 1;
                    }
                    if (!allow_transfers) {
                        prfmsg(0x51, text1);
                        showmainprompt();
                        return 1;
                    }
                    if (!hasstat(0x16)) {
                        prfmsg(0x52, text1);
                        showmainprompt();
                        return 1;
                    }
                    printcolor("`3To whom do you wish to transfer Crazy Bucks?\n");
                    printcolor("`9(Enter full or partial name): `$");
                    usrptr->substt = 0x52;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "D")) {
                    usrptr->substt = 0x15;
                    viewdaily(1);
                    return 1;
                }
                if (sameas(margv[0], "Y")) {
                    usrptr->substt = 0x15;
                    viewdaily(0);
                    return 1;
                }
                if (sameas(margv[0], "C")) {
                    usrptr->substt = 0x14;
                    lun.room = 6;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    usrptr->substt = 0x14;
                    lun.room = 2;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "H")) {
                    if (lun.guard_pay) {
                        strcpy(text1, colorcode(lun.guard_name, 0));
                        prfmsg(0x24, text1);
                        showmainprompt();
                        return 1;
                    }
                    usrptr->substt = 0x2c;
                    sprintf(text1, "`@How much will you pay your guard? `4(`50`6=`5nevermind`6, `5%s`6=`5maximum`4): `$", l2as(lun.gold));
                    printcolor(text1);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "M")) {
                    usrptr->substt = 0x2f;
                    printcolor(prompt(0x2f));
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "G")) {
                    short notch_count;
                    notch_count = lun.notches;
                    if (notch_count >= 0x32) sprintf(text1, "`6-- You RULE!!! You have `$%s `6notches in our bedpost!!!\n", l2as((long)notch_count));
                    else if (notch_count >= 0x19) sprintf(text1, "`6-- Excellent! You have `$%s `6bedpost notches now.\n", l2as((long)notch_count));
                    else if (notch_count >= 0xa) sprintf(text1, "`6-- You player you... you have `$%s `6bedpost notches.\n", l2as((long)notch_count));
                    else if (notch_count) sprintf(text1, "`6-- You see `$%s `6notches in your bedpost.\n", l2as((long)notch_count));
                    else sprintf(text1, "`6-- Your bedpost is smooth and bare of any notches.  Hahahahaha!!!\n");
                    printcolor(text1);
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "L")) {
                    if (!lun.hits && hasstat(0xc)) {
                        printcolor("\n`4Don't go out there... you might scare somebody...\n\n");
                        showmainprompt();
                        return 1;
                    }
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "E")) {
                    strcpy(text1, "a ");
                    strcpy(text3, "a ");
                    if (isvowel(lun.room_shape[0])) {
                        strcpy(text1, "an ");
                    }
                    if (isvowel(lun.ceiling_thing[0])) {
                        strcpy(text3, "an ");
                    }
                    prfmsg(9, text1, lun.room_shape, lun.room_color, text3, lun.ceiling_thing, lun.pictured_person, lun.room_adjective);
                    pressenter();
                    outprf(usrnum);
                    usrptr->substt = 0x15;
                    return 1;
                }
                if (sameas(margv[0], "W")) {
                    printcolor("`3To whom do you wish to write mail?\n");
                    printcolor("`9(Enter full or partial name): `$");
                    usrptr->substt = 0x3f;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "K")) {
                    printcolor(prompt(0x4d));
                    outprf(usrnum);
                    usrptr->substt = 0x4d;
                    return 1;
                }
                if (sameas(margv[0], "X")) {
                    if (hasstat(0xc) && !lun.hits) {
                        printcolor("\n`7Your `8ghostly `7presence begins to evaporate, and you disappear into\n");
                        printcolor("`7the `8nothingness `7that once was your life.\n");
                    } else {
                        printcolor("\n`3You crawl into bed and pull the covers up over your head.\n");
                        if (lun.guard_pay > 0L) {
                            sprintf(text1, "`3You can sleep easier knowing that `^%s `3Is guarding you.\n", lun.guard_name);
                            printcolor(text1);
                        }
                        if (lun.gold > 0L) {
                            sprintf(text1, "`3You clutch `$%s `3crazy bucks in your hand.\n", l2as(lun.gold));
                            printcolor(text1);
                        }
                        sprintf(text1, "`2Sleep well, little %s... `2sleep well.\n", lun.name);
                        printcolor(text1);
                    }
                    prf("\n\n");
                    pressenter();
                    outprf(usrnum);
                    usrptr->substt = 0x3b;
                    return 1;
                }
                if (sameas(margv[0], "LUN") && haskey(sysop_key)) {
                    if (margc >= 3) {
                        if (sameas(margv[1], "EDIT")) {
                            rstrin();
                            strcpy(text1, margv[2]);
                            strcpy(input, text1);
                            parsin();
                            usrptr->substt = 0x21;
                            igm.fight_limit = (long)lun.room;
                            memsave();
                            findplayer(input);
                            return 1;
                        }
                        if (sameas(margv[1], "LOG")) {
                            int log_day;
                            log_day = -1;
                            if (sameas(margv[2], "0")) {
                                log_day = 0;
                                printcolor("\n`4Error Log for: `$TODAY\n");
                            }
                            if (sameas(margv[2], "1")) {
                                log_day = 1;
                                printcolor("\n`4Error Log for: `$YESTERDAY\n");
                            }
                            if (sameas(margv[2], "2")) {
                                log_day = 2;
                                printcolor("\n`4Error Log for: `$DAY BEFORE YESTERDAY\n");
                            }
                            if (sameas(margv[2], "3")) {
                                log_day = 3;
                                printcolor("\n`4Error Log for: `$THREE DAYS AGO\n");
                            }
                            outprf(usrnum);
                            clrmlt();
                            if (log_day >= 0) {
                                usrptr->substt = 0x15;
                                strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                                igm.saved_pos = 0L;
                                igm.saved_input_max = 0L;
                                igm.saved_loop_pos = 0L;
                                sprintf(text1, "CwdlErr%d.Log", log_day);
                                goigm(text1, "\0", 1); /* (sic) Explicit terminator preserves Borland string pooling. */
                                clrmlt();
                                return 1;
                            }
                            outprf(usrnum);
                            clrmlt();
                        }
                    }
                    if (margc == 2 && sameto("CONFIG", margv[1])) {
                        usrptr->substt = 0x14;
                        lun.room = 0x1f;
                        memsave();
                        displayroom(lun.room);
                        outprf(usrnum);
                        return 1;
                    }
                }
            }
            if (lun.room == 2) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "M")) {
                    if (!lun.hits && hasstat(0xc)) {
                        printcolor("\n`4You can't make shadow puppets because `@YOU HAVE NO HANDS!!!\n");
                        printcolor("`4in fact `@YOU HAVE NO BODY! `4You're a ghost, ya know.\n\n");
                        showmainprompt();
                        return 1;
                    }
                    lun.room = 0xb;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "L")) {
                    int shadow_weapon;
                    int shadow_armor;
                    int shadow_level;
                    int shadow_hits;
                    int story_number;
                    if (!lun.hits && hasstat(0xc)) {
                        printcolor("\n`4That wouldn't be fair to the poor little closet monsters...\n");
                        printcolor("`4How would they kill somebody who's already dead?\n\n");
                        showmainprompt();
                        return 1;
                    }
                    if (lun.shadow_fights <= 0) {
                        printcolor("`@You feel much too weak to fight any more shadows now.\n");
                        showmainprompt();
                        return 1;
                    }
#ifdef GCWINNT
                    shadow_weapon = 0;
                    shadow_armor = 0;
#endif
                    if (getrandom(1, 9) == 5) {
                        story_number = getrandom(1, 7);
                        sprintf(text1, "lun5data\\lunclo%d.txt", story_number);
                        usrptr->substt = 0x15;
                        strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                        igm.saved_pos = 0L;
                        igm.saved_input_max = 0L;
                        igm.saved_loop_pos = 0L;
                        goigm(text1, "\0", 1); /* (sic) Explicit terminator preserves Borland string pooling. */
                        return 1;
                    } else {
                        lun.shadow_fights--;
                        shadow_weapon = getrandom(0, (lun.level - 1)) + getrandom(0, 2);
                        shadow_armor = (getrandom(-1, 1) + shadow_weapon);
                        if (getrandom(1, 2) == 1) {
                            shadow_weapon = lun.level;
                            shadow_armor = lun.level;
                        }
                        if (lun.level <= 2) {
                            shadow_weapon = lun.level;
                            shadow_armor = lun.level;
                        }
                        if (shadow_weapon < 1) {
                            shadow_weapon = 1;
                        }
                        if (shadow_weapon > 0xc) {
                            shadow_weapon = 0xc;
                        }
                        if (shadow_armor < 1) {
                            shadow_armor = 1;
                        }
                        if (shadow_armor > 0xc) {
                            shadow_armor = 0xc;
                        }
                        strncpy(oth.name, monstername(shadow_weapon), 0x14);
                        shadow_hits = getvalue(monminhp(shadow_weapon), 0.25f, 1.0f);
                        shadow_level = shadow_weapon;
                        oth.weapon = shadow_weapon;
                        oth.armor = shadow_armor;
                        oth.level = shadow_level;
                        oth.hits = shadow_hits;
                        lun.room = 0xa;
                        memsave();
                        displayroom(lun.room);
                        outprf(usrnum);
                        return 1;
                    }
                }
            }
            if (lun.room == 3) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "E")) {
                    text_before();
                    return 1;
                }
                if (sameas(margv[0], "G")) {
                    usrptr->substt = 0x14;
                    lun.room = 4;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    usrptr->substt = 0x14;
                    lun.room = 0x15;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "B")) {
                    printcolor("`3Which player's room would you like to break into?\n");
                    printcolor("`9(Enter full or partial name): `$");
                    usrptr->substt = 0x30;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "P")) {
                    printcolor("`3To whom do you wish to write a romantic note?\n");
                    printcolor("`9(Enter full or partial name): `$");
                    usrptr->substt = 0x4a;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "Y")) {
                    usrptr->substt = 0x14;
                    if (lun.sex == 'F') {
                        lun.room = 0x13;
                    } else {
                        lun.room = 0xf;
                    }
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "A")) {
                    if (!hasstat(1)) {
                        if (hasitem(1)) {
                            printcolor("\n`9 Using your `3CodeBreaker `9You are able to attempt another escape!\n\n\n");
                            pressenter();
                            removeitem(1);
                            lun.room = 0x16;
                            usrptr->substt = 0x15;
                            memsave();
                            outprf(usrnum);
                            return 1;
                        }
                        prfmsg(0x1f);
                        prf("\n");
                        lun.room = 1;
                        memsave();
                        pressenter();
                        outprf(usrnum);
                        usrptr->substt = 0x15;
                        return 1;
                    }
                    usrptr->substt = 0x14;
                    lun.room = 0x16;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "L")) {
                    usrptr->substt = 0x15;
                    lun.counter = 0xaL;
                    loadplayer(" ", 4);
                    prfmsg(4);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "H")) {
                    usrptr->substt = 0x15;
                    hallfame();
                    return 1;
                }
            }
            if (lun.room == 4) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    usrptr->substt = 0x14;
                    lun.room = 5;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "N")) {
                    usrptr->substt = 0x14;
                    lun.room = 9;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "T")) {
                    usrptr->substt = 0x14;
                    lun.room = 0xc;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "G")) {
                    usrptr->substt = 0x14;
                    lun.room = 0x1d;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "A")) {
                    long next_level_exp;
                    long exp_needed;
                    char number_text[12];
                    char nurse_name[80];
                    char exp_needed_text[12];
                    char unbeaten_nurse_name[80];
                    next_level_exp = uptonext(lun.level);
                    exp_needed = 0L;
                    if (lun.level >= 0xc) {
                        printcolor("`9No way... she looks way too mean to mess with...\n");
                        outprf(usrnum);
                        showmainprompt();
                        return 1;
                    }
                    exp_needed = (next_level_exp - lun.exp);
                    strcpy(number_text, l2as(exp_needed));
                    strcpy(nurse_name, nursename(lun.level));
                    if (exp_needed > 0L) {
                        strcpy(exp_needed_text, l2as(exp_needed));
                        strcpy(unbeaten_nurse_name, nursename(lun.level));
                        prfmsg(0x1e, unbeaten_nurse_name, exp_needed_text);
                        showmainprompt();
                        return 1;
                    }
                    if ((!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) && lun.level >= 5) {
                        printcolor("\n`$The cafeteria lady pounds you into the ground roughly and snickers.\n");
                        printcolor("\n`@'You cannot advance past your current level while ```4UNREGISTERED```@.'\n\n");
                        showmainprompt();
                        return 1;
                    }
                    if (lun.level >= 5 && !haskey(level_key) && !sameas(level_key, "DISABLE")) {
                        prfmsg(0x4c);
                        showmainprompt();
                        return 1;
                    }
                    lun.level++;
                    if (lun.level > 0xc) {
                        lun.level = 0xc;
                    }
                    saveonlinestat(2);
                    strcpy(number_text, l2as((long)lun.level));
                    prfmsg(0x23, nurse_name, number_text);
                    fseek(today_file, 0L, 2);
                    fprintf(today_file, "`!%s`h`( `3attacked `@%s`3`h`( and went up to level `$%s`2!\n", lun.name, nurse_name, number_text);
                    fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                    memsave();
                    showmainprompt();
                    return 1;
                }
            }
            if (lun.room == 5) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 4;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "B")) {
                    usrptr->substt = 0x14;
                    lun.room = 7;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    long sale_price;
                    char weapon_name[32];
                    sale_price = weaponcost(lun.weapon);
                    if (!lun.weapon) {
                        printcolor("`@You waste my time, eh? `5Socrates mumbles. `@You have no weapon.\n");
                        showmainprompt();
                        return 1;
                    }
                    sale_price = (sale_price / 2L);
                    strcpy(weapon_name, getwepname(lun.weapon));
                    sprintf(text1, "`@Your %s is worth $%s to me, `5Socrates states.\n", weapon_name, l2as(sale_price));
                    printcolor(text1);
                    strcpy(text1, prompt(0x32));
                    printcolor(text1);
                    lun.amount = sale_price;
                    strcpy(lun.search, weapon_name);
                    memsave();
                    usrptr->substt = 0x32;
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 6) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "D")) {
                    printcolor("`6Deposit how much into your stash? (1=ALL): ");
                    usrptr->substt = 0x28;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "W")) {
                    printcolor("`6Withdraw how much from your stash? (1=ALL): ");
                    usrptr->substt = 0x2a;
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 7) {
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 5;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (strlen(margv[0]) == 1) {
                    short weapon_choice;
                    long price;
                    char weapon_name[32];
                    char weapon_use[80];
                    strcpy(line_buf, margv[0]);
                    weapon_choice = line_buf[0];
                    if (weapon_choice >= 0x61) {
                        weapon_choice -= 0x20;
                    }
                    weapon_choice -= 0x40;
                    if (weapon_choice >= 1 && weapon_choice <= 0xc) {
                        price = weaponcost(weapon_choice);
                        if (lun.weapon) {
                            printcolor("`2Whoa there, chief. You already have a weapon. Maybe you need to`` sell`` it?\n");
                            showmainprompt();
                            return 1;
                        }
                        if (price > lun.gold) {
                            printcolor("`0Socrates pats you on the head and rolls his eyes in disdain.\n");
                            showmainprompt();
                            return 1;
                        }
                        lun.weapon = weapon_choice;
                        lun.gold -= price;
                        strcpy(weapon_name, getwepname(lun.weapon));
                        strcpy(weapon_use, getwepuse(lun.weapon));
                        prfmsg(0xa, weapon_name, weapon_use);
                        prf("\n");
                        pressenter();
                        usrptr->substt = 0x15;
                        lun.room = 4;
                        memsave();
                        outprf(usrnum);
                        return 1;
                    }
                }
            }
            if (lun.room == 8) {
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 9;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (strlen(margv[0]) == 1) {
                    short armor_choice;
                    long price;
                    char armor_name[32];
                    char armor_use[80];
                    strcpy(line_buf, margv[0]);
                    armor_choice = line_buf[0];
                    if (armor_choice >= 0x61) {
                        armor_choice -= 0x20;
                    }
                    armor_choice -= 0x40;
                    if (armor_choice >= 1 && armor_choice <= 0xc) {
                        price = weaponcost(armor_choice);
                        if (lun.armor) {
                            printcolor("`0You are zo zilly! `2Napoleon says. `0You alreadee HAVE a defenze!\n");
                            showmainprompt();
                            return 1;
                        }
                        if (price > lun.gold) {
                            printcolor("`0You are zo zilly! `2Napoleon says. `0You cannot eeven afford that defenze!\n");
                            showmainprompt();
                            return 1;
                        }
                        lun.armor = armor_choice;
                        lun.gold -= price;
                        strcpy(armor_name, getdefname(lun.armor));
                        strcpy(armor_use, getdefuse(lun.armor));
                        prfmsg(0xb, armor_name, armor_use);
                        prf("\n");
                        pressenter();
                        usrptr->substt = 0x15;
                        lun.room = 4;
                        memsave();
                        outprf(usrnum);
                        return 1;
                    }
                }
            }
            if (lun.room == 9) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 4;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "B")) {
                    usrptr->substt = 0x14;
                    lun.room = 8;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    long sale_price;
                    char armor_name[32];
                    sale_price = weaponcost(lun.armor);
                    if (!lun.armor) {
                        printcolor("`@You cannot zell to me zat wheech you do not have! `5exclaims Napoleon.\n");
                        showmainprompt();
                        return 1;
                    }
                    sale_price = (sale_price / 2L);
                    strcpy(armor_name, getdefname(lun.armor));
                    sprintf(text1, "`@Your %s eez worth $%s to me, `5Napoleon states.\n", armor_name, l2as(sale_price));
                    printcolor(text1);
                    strcpy(text1, prompt(0x33));
                    printcolor(text1);
                    lun.amount = sale_price;
                    strcpy(lun.search, armor_name);
                    memsave();
                    usrptr->substt = 0x33;
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0xa) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 2;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "A") || sameas(margv[0], "D")) {
                    int fight_result;
                    fight_result = 0;
                    if (sameas(margv[0], "A")) {
                        fight_result = attack(0);
                    }
                    if (sameas(margv[0], "D")) {
                        fight_result = attack(1);
                    }
                    if (!fight_result) {
                        showmainprompt();
                        return 1;
                    }
                    if (fight_result > 0) {
                        lun.room = 2;
                        memsave();
                        usrptr->substt = 0x15;
                        outprf(usrnum);
                        return 1;
                    }
                    memsave();
                    usrptr->substt = 0x3a;
                    prf("\n");
                    pressenter();
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0xc) {
                int verb_chosen;
                verb_chosen = 0;
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 4;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (margc == 2 && sameas(margv[0], "LIV") && sameas(margv[1], "TYLER")) {
                    if (hasstat(0x12)) {
                        printcolor("\n`9Something cool just happened...\n\n");
                        lun.stats[15] = 0x30;
                        removestat(0x12);
                        memsave();
                        showmainprompt();
                        return 1;
                    }
                    printcolor("`5Only once a day...\n");
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "1")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "says");
                    strcpy(lun.entry, "say");
                    lun.scan_result = 1;
                }
                if (sameas(margv[0], "2")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "asks");
                    strcpy(lun.entry, "ask");
                    lun.scan_result = 2;
                }
                if (sameas(margv[0], "3")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "replies");
                    strcpy(lun.entry, "reply");
                    lun.scan_result = 3;
                }
                if (sameas(margv[0], "4")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "adds");
                    strcpy(lun.entry, "add");
                    lun.scan_result = 4;
                }
                if (sameas(margv[0], "5")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "screams");
                    strcpy(lun.entry, "scream");
                    lun.scan_result = 5;
                }
                if (sameas(margv[0], "6")) {
                    verb_chosen = 1;
                    strcpy(lun.search, "snickers");
                    strcpy(lun.entry, "snicker");
                    lun.scan_result = 6;
                }
                if (verb_chosen) {
                    memsave();
                    usrptr->substt = 0x38;
                    printcolor(prompt(0x38));
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0xd) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "P")) {
                    int used_doll;
                    used_doll = 0;
                    if (!hasstat(6) && hasitem(7)) {
                        givestat(6);
                        used_doll = 1;
                        printcolor("\n`9You quickly inflate the `3DOLL `9and hide behind it as you approach\n");
                        printcolor("`9the victim's bed. It allows you to get close enough to try another prank.\n\n\n");
                        removeitem(7);
                    }
                    if (!hasstat(6)) {
                        strcpy(text1, colorcode(oth.name, 0));
                        prfmsg(0x14, text1, text1, text1);
                        prf("\n");
                        pressenter();
                        usrptr->substt = 0x15;
                        lun.room = 3;
                        memsave();
                        outprf(usrnum);
                        return 1;
                    }
                    if (used_doll) {
                        usrptr->substt = 0x15;
                        lun.room = 0x11;
                        memsave();
                        pressenter();
                        outprf(usrnum);
                        return 1;
                    }
                    usrptr->substt = 0x14;
                    lun.room = 0x11;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "G")) {
                    strcpy(text1, colorcode(oth.name, 0));
                    prfmsg(0x18, text1, oth.notches);
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "E")) {
                    char adjective_article[6];
                    strcpy(text1, removecolor(oth.name));
                    strcpy(text3, "a ");
                    strcpy(text2, "a ");
                    strcpy(adjective_article, "a ");
                    if (isvowel(oth.room_shape[0])) {
                        strcpy(text3, "an ");
                    }
                    if (isvowel(oth.ceiling_thing[0])) {
                        strcpy(text2, "an ");
                    }
                    if (isvowel(oth.room_adjective[0])) {
                        strcpy(adjective_article, "an ");
                    }
                    if (oth.sex == 'M') {
                        prfmsg(0x20, text1, text1, text1, text3, oth.room_shape, oth.room_color, text1, text2, oth.ceiling_thing, text1, oth.pictured_person, text1, adjective_article, oth.room_adjective);
                    }
                    if (oth.sex == 'F') {
                        prfmsg(0x21, text1, text1, text1, text3, oth.room_shape, oth.room_color, text1, text2, oth.ceiling_thing, text1, oth.pictured_person, text1, adjective_article, oth.room_adjective);
                    }
                    pressenter();
                    outprf(usrnum);
                    usrptr->substt = 0x15;
                    return 1;
                }
                if (sameas(margv[0], "A")) {
                    reload(1);
                    user_online = instat(oth.userid, lunatix_state);
                    if (user_online) {
                        strcpy(text1, colorcode(oth.name, 0));
                        prfmsg(0x33, text1, text1);
                        showmainprompt();
                        return 1;
                    }
                    if ((lun.level - oth.level) > 1) {
                        sprintf(text1, "`!%s `(`h`@is MUCH to weak to fight you!\n", oth.name);
                        printcolor(text1);
                        showmainprompt();
                        return 1;
                    }
                    if ((oth.level - lun.level) > 1) {
                        sprintf(text1, "`!%s `h`(`@would beat your scrawny booty! Don't even bother!\n", oth.name);
                        printcolor(text1);
                        showmainprompt();
                        return 1;
                    }
                    if (oth.hits < 1) {
                        sprintf(text1, "`!%s `@`h`(is like... ALREADY dead or something...\n", oth.name);
                        printcolor(text1);
                        showmainprompt();
                        return 1;
                    }
                    if (lun.patient_fights < 1) {
                        printcolor("`@You are much too weak now to fight another player. Sorry.\n");
                        showmainprompt();
                        return 1;
                    }
                    strcpy(lun.entry, getwepname(oth.weapon));
                    if (!oth.weapon) {
                        strcpy(lun.entry, "nothing");
                    }
                    memsave();
                    strcpy(text1, prompt(0x37));
                    printcolor(text1);
                    usrptr->substt = 0x37;
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0xe) {
                user_online = instat(oth.userid, lunatix_state);
                if (user_online) {
                    lun.room = 3;
                    lun.hits = 1;
                    memsave();
                    usrptr->substt = 0x15;
                    strcpy(text2, colorcode(oth.name, 0));
                    prfmsg(0x34, text2);
                    pressenter();
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    fseek(today_file, 0L, 2);
                    fprintf(today_file, "`5%s`h`( `@broke into `5%s`h`('s`@ room today! The mighty power of\n", lun.name, oth.name);
                    fprintf(today_file, "`5%s`h`(, `@however, prevailed, and `5%s`h`( `@ran away scared!\n", oth.name, lun.name);
                    fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "A") || sameas(margv[0], "D")) {
                    int fight_result;
                    fight_result = 0;
                    if (sameas(margv[0], "A")) {
                        fight_result = attack(0);
                    }
                    if (sameas(margv[0], "D")) {
                        fight_result = attack(1);
                    }
                    if (!fight_result) {
                        showmainprompt();
                        return 1;
                    }
                    if (fight_result > 0) {
                        lun.room = 3;
                        memsave();
                        usrptr->substt = 0x15;
                        outprf(usrnum);
                        return 1;
                    }
                    memsave();
                    usrptr->substt = 0x3a;
                    prf("\n");
                    pressenter();
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0x11) {
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 0xd;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (strlen(margv[0]) == 1) {
                    short prank_choice;
                    short roll;
                    char prank_format[256];
                    prank_choice = 0;
                    strcpy(line_buf, margv[0]);
                    prank_choice = line_buf[0];
                    prank_choice -= 0x30;
                    if (prank_choice >= 1 && prank_choice <= 9) {
                        removestat(6);
                        memsave();
                        strcpy(text1, colorcode(oth.name, 0));
                        roll = getrandom(1, 3);
                        if (roll != 1) {
                            prfmsg(0x1b, text1, text1);
                            prf("\n");
                            pressenter();
                            usrptr->substt = 0x15;
                            lun.room = 0xd;
                            memsave();
                            outprf(usrnum);
                            return 1;
                        }
                        strcpy(prank_format, readline(prank_choice, "lun5data\\LUNJOKES.TXT"));
                        sprintf(line_buf, prank_format, oth.name);
                        fseek(today_file, 0L, 2);
                        fprintf(today_file, "%s", line_buf);
                        fprintf(today_file, "`2 Reports say %s`h`( `2was spotted leaving the room!", lun.name);
                        sprintf(text2, "`2 Reports say %s`h`( `2was spotted leaving the room!", lun.name);
                        fprintf(today_file, "\n");
                        fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                        sprintf(text1, "`6---- `$Excerpt from the Daily News: `@%s `6----", ncdate(today()));
                        writemail(lun.id, oth.id, text1, 4);
                        strcpy(text3, absolute(line_buf));
                        writemail(lun.id, oth.id, text3, 4);
                        writemail(lun.id, oth.id, text2, 4);
                        writemail(lun.id, oth.id, "  ", 4);
                        roll = getrandom(1, 4);
                        if (roll == 1) {
                            lun.shadow_fights += 5;
                        }
                        if (roll == 2) {
                            lun.patient_fights++;
                        }
                        if (roll == 3) {
                            lun.gold += getlongvalue((goldfromeach(lun.level) * 6L), 0.5f, 1.0f);
                        }
                        if (roll == 4) {
                            lun.exp += getlongvalue((expfromeach(lun.level) * 6L), 0.5f, 1.0f);
                        }
                        roll = getrandom(1, 3);
                        if (roll == 1) {
                            givestat(1);
                        }
                        if (roll == 2) {
                            givestat(3);
                        }
                        if (roll == 3) {
                            givestat(5);
                        }
                        strcpy(text1, colorcode(oth.name, 0));
                        prfmsg(0x15, text1);
                        prf("\n");
                        pressenter();
                        usrptr->substt = 0x15;
                        lun.room = 3;
                        memsave();
                        outprf(usrnum);
                        return 1;
                    }
                }
            }
            if (lun.room == 0xf || lun.room == 0x13) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "T")) {
                    unsigned char color_mark;
                    char *plain_name;
                    char nurse_name[10];
                    color_mark = color_key;
                    plain_name = removecolor(lun.name);
                    strcpy(nurse_name, "Kandi");
                    if (lun.sex == 'F') {
                        strcpy(nurse_name, "Todd");
                    }
                    prfmsg(0x41, nurse_name, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark, 0x25, color_mark, color_mark, color_mark, color_mark, plain_name, color_mark, color_mark, color_mark, color_mark, color_mark, color_mark);
                    pressenter();
                    usrptr->substt = 0x15;
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "B")) {
                    if (!hasstat(5)) {
                        if (hasitem(2)) {
                            printcolor("\n`9 Using your `!Valentine `9You are able to flirt again!\n\n\n");
                            pressenter();
                            removeitem(2);
                            lun.room++;
                            usrptr->substt = 0x15;
                            memsave();
                            outprf(usrnum);
                            return 1;
                        }
                        if (lun.sex == 'M') {
                            prfmsg(0xe);
                        }
                        if (lun.sex == 'F') {
                            prfmsg(0x11);
                        }
                        showmainprompt();
                        return 1;
                    }
                    lun.room++;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "D")) {
                    int roll;
                    long reward;
#ifdef GCWINNT
                    roll = 0;
#endif
                    if (!hasstat(3)) {
                        printcolor("`3The nurse warns you with a solid stare to stop your silly antics!\n");
                        showmainprompt();
                        return 1;
                    }
                    removestat(3);
                    prf("\n");
                    strncpy(text1, randomline("lun5data\\luncrazy.txt"), 0x4f);
                    printcolor(text1);
                    roll = getrandom(1, 2);
                    if (roll == 2) {
                        strcpy(text3, "his");
                        if (lun.sex == 'M') {
                            strcpy(text3, "her");
                        }
                        sprintf(text1, "`6The nurse rolls %s eyes and pats you on the head. NOT very impressive.\n", text3);
                        printcolor(text1);
                        memsave();
                        showmainprompt();
                        return 1;
                    }
                    printcolor("`!The nurse seems truly impressed with your wild display of lunacy!\n");
                    roll = getrandom(1, 4);
                    if (roll == 1) {
                        lun.shadow_fights += 3;
                        printcolor("`3The encouragement prompts you to fight 3 more shadows today!\n\n");
                    }
                    if (roll == 2) {
                        lun.patient_fights++;
                        printcolor("`3The encouragement prompts you to fight another patient today!\n\n");
                    }
                    if (roll == 3) {
                        reward = getlongvalue((goldfromeach(lun.level) * 4L), 0.25f, 1.0f);
                        lun.gold += reward;
                        sprintf(text3, l2as(reward));
                        sprintf(text1, "`3The nurse gives you %s ``Crazy Bucks ``for the entertainment!!!\n\n", text3);
                        printcolor(text1);
                    }
                    if (roll == 4) {
                        reward = getlongvalue((expfromeach(lun.level) * 4L), 0.25f, 1.0f);
                        lun.exp += reward;
                        sprintf(text3, l2as(reward));
                        sprintf(text1, "`3The praise gives you %s ``Experience ``points!!!\n\n", text3);
                        printcolor(text1);
                    }
                    memsave();
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "A")) {
                    int advice_given;
                    advice_given = 0;
                    prf("\n");
                    if (lun.weapon < lun.level) {
                        printcolor("`2In case you haven't noticed, a LOT of crazy freaks are roaming the hospital.\n");
                        printcolor("`2You need a weapon that matches or exceeds your skill level!\n\n");
                        advice_given = 1;
                    }
                    if (lun.armor < lun.level) {
                        printcolor("`2Your defense isn't capable of protecting you well enough. Upgrade it!\n\n");
                        advice_given = 1;
                    }
                    if (!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) {
                        printcolor("`2My advice is to encourage your Sysop to register Lunatix! When registered,\n");
                        printcolor("`2Money in your stash gains 10-percent interest EACH DAY, you can rise\n");
                        printcolor("`2above level `35 `2and win the game, you can change your name if you need,\n");
                        printcolor("`2and more! When registered, Lunatix also includes more secrets & bonuses!!\n\n");
                        advice_given = 1;
                    }
                    if (!advice_given) {
                        printcolor("`2You don't seem to need any advice right now. Best of luck!!\n\n");
                    }
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "C")) {
                    if (!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) {
                        strcpy(text1, "He");
                        strcpy(text3, "his");
                        if (lun.sex == 'M') {
                            strcpy(text1, "She");
                            strcpy(text3, "her");
                        }
                        printcolor("\n`$'I'm Sorry,' `6says the nurse as you slyly ask to change your name.\n");
                        sprintf(text2, "`6%s puts %s patient roster away and snickers. `$'It appears that Lunatix\n", text1, text3);
                        printcolor(text2);
                        printcolor("`$is not registered. Please ask your sysop to look at `0REGISTER.TXT `$for\n");
                        printcolor("`$information about obtaining a `%key `$to the registered version!!'\n");
                        printcolor("`6You nod, admitting that it is the proper thing to do.\n\n");
                        showmainprompt();
                        return 1;
                    }
                    strcpy(text1, prompt(0x3c));
                    printcolor(text1);
                    usrptr->substt = 0x3c;
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0x10 || lun.room == 0x14) {
                long gold_gain;
                long exp_gain;
                short reward_factor;
                int flirt_choice;
                char factor_text[12];
                char gold_text[12];
                char exp_text[12];
#ifdef GCWINNT
                gold_gain = 0L;
                exp_gain = 0L;
                reward_factor = 5;
#endif
                flirt_choice = 0;
                if (sameas(margv[0], "S")) {
                    flirt_choice = 1;
                }
                if (sameas(margv[0], "W")) {
                    flirt_choice = 2;
                }
                if (sameas(margv[0], "K")) {
                    flirt_choice = 3;
                }
                if (sameas(margv[0], "G")) {
                    flirt_choice = 4;
                }
                if (sameas(margv[0], "T")) {
                    flirt_choice = 5;
                }
                if (sameas(margv[0], "I")) {
                    flirt_choice = 6;
                }
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    if (lun.sex == 'F') {
                        lun.room = 0x13;
                    }
                    if (lun.sex == 'M') {
                        lun.room = 0xf;
                    }
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (flirt_choice > lun.nurse_step) {
                    if (lun.sex == 'M') {
                        prfmsg(0xf);
                    }
                    if (lun.sex == 'F') {
                        prfmsg(0x10);
                    }
                    lun.nurse_step--;
                    if (lun.nurse_step < 1) {
                        lun.nurse_step = 1;
                    }
                    prf("\n");
                    pressenter();
                    usrptr->substt = 0x15;
                    if (lun.sex == 'F') {
                        lun.room = 0x13;
                    }
                    if (lun.sex == 'M') {
                        lun.room = 0xf;
                    }
                    removestat(5);
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
                if (!flirt_choice) {
                    printcolor("`5The nurse merely pats you on the head and says `#NOT ANYMORE!!\n");
                    printcolor("`5You start to ask what that means, but you decide against it.\n");
                    showmainprompt();
                    return 1;
                }
                if (flirt_choice && flirt_choice < 6) {
                    if (lun.sex == 'M') {
                        prfmsg(0x12);
                    } else {
                        prfmsg(0x13);
                    }
                    if (lun.nurse_step == flirt_choice) {
                        lun.nurse_step++;
                    }
                    prf("\n");
                    pressenter();
                    usrptr->substt = 0x15;
                    if (lun.sex == 'F') {
                        lun.room = 0x13;
                    }
                    if (lun.sex == 'M') {
                        lun.room = 0xf;
                    }
                    lun.hits = getmaxhits(lun.level);
                    removestat(5);
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
                reward_factor = getrandom(4, 0xf);
                gold_gain = getlongvalue((goldfromeach(lun.level) * (long)reward_factor), 0.5f, 1.0f);
                exp_gain = getlongvalue((expfromeach(lun.level) * (long)reward_factor), 0.5f, 1.0f);
                lun.gold += gold_gain;
                lun.exp += exp_gain;
                lun.notches++;
                strcpy(factor_text, l2as((long)reward_factor));
                strcpy(gold_text, l2as(gold_gain));
                strcpy(exp_text, l2as(exp_gain));
                if (lun.sex == 'M') {
                    strcpy(text1, "Kandi");
                    prfmsg(0x16, text1, text1, text1, factor_text, gold_text, exp_text);
                    lun.room = 0xf;
                } else {
                    strcpy(text1, "Todd");
                    prfmsg(0x17, text1, text1, text1, factor_text, gold_text, exp_text);
                    lun.room = 0x13;
                }
                sprintf(text3, "Nurse %s", text1);
                fseek(today_file, 0L, 2);
                fprintf(today_file, news_format, lun.name, text3);
                fprintf(today_file, "\n%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                lun.hits = getmaxhits(lun.level);
                removestat(5);
                lun.nurse_step = 1;
                memsave();
                prf("\n");
                pressenter();
                usrptr->substt = 0x15;
                outprf(usrnum);
                return 1;
            }
            if (lun.room == 0x15) {
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "WYNDO") || sameas(margv[0], "AKISS")) {
                    printcolor("\n`@ACK! `4A couple priveleged people are sworn to secrecy with this\n");
                    printcolor("`4trick, and in the space of a few days EVERYBODY knows, so it no longer\n");
                    printcolor("`4does anything at all. Sorry. :( :( :( :( :(\n\n");
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "C")) {
                    int roll;
                    int used_rope;
                    roll = 1;
                    used_rope = 0;
                    if (!hasstat(0xb) && hasitem(0x11)) {
                        removeitem(0x11);
                        givestat(0xb);
                        printcolor("\n`9Using the `!ROPE `9you set a booby trap for Dr. Hammer and attempt to\n");
                        printcolor("`9create another potion. But it might not work...\n\n");
                        used_rope = 1;
                    }
                    if (!hasstat(0xb)) {
                        printcolor("\n`0LEAVE THE CHEMICALS ALONE!`2 at least until tomorrow.\n\n");
                        showmainprompt();
                        return 1;
                    }
                    roll = getrandom(1, 3);
                    removestat(0xb);
                    if (roll == 2) {
                        printcolor("`2\nAs you are mixing chemicals together, Dr. Hammer sneaks up behind you!\n");
                        printcolor("`2Quickly you scurry back out into the hallway.\n\n");
                        pressenter();
                        lun.room = 3;
                        memsave();
                        usrptr->substt = 0x15;
                        outprf(usrnum);
                        return 1;
                    }
                    lun.room = getrandom(0x18, 0x1b);
                    memsave();
                    if (used_rope) {
                        prf("\n");
                        pressenter();
                        usrptr->substt = 0x15;
                        outprf(usrnum);
                        return 1;
                    }
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0x16) {
                int digit_index;
                int has_bad_digit;
                int correct_digits;
                unsigned char bad_digit;
                has_bad_digit = 0;
                correct_digits = 0;
                bad_digit = 0x2a;
                if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (strlen(margv[0]) != 4) {
                    printcolor("`#Uhm... NO. You need to type in a 4-DIGIT binary number such as 1001.\n");
                    printcolor("`6Or you can use `$Q `6to quit and return to the hallway.\n");
                    showmainprompt();
                    return 1;
                }
                strcpy(text1, margv[0]);
                strcpy(lun.search, text1);
                for (digit_index = 0; digit_index <= 3; digit_index++) {
                    if (text1[digit_index] != '1' && text1[digit_index] != '0') {
                        has_bad_digit = 1;
                        bad_digit = text1[digit_index];
                    }
                    if (text1[digit_index] == lun.flags[digit_index]) {
                        correct_digits++;
                    }
                }
                if (has_bad_digit) {
                    sprintf(text1, "`7I've certainly never seen a binary number with a `$%c `7in it...\n", bad_digit);
                    printcolor(text1);
                    printcolor("`7Try again or something, slick. Use `%Q `7to cancel.\n");
                    showmainprompt();
                    return 1;
                }
                removestat(1);
                memsave();
                if (correct_digits < 4) {
                    sprintf(text1, "`3You entered `!%d `3numbers correctly.\n", correct_digits);
                    if (!correct_digits) {
                        sprintf(text1, "`3You entered `!No Numbers `3correctly!\n");
                    }
                    if (correct_digits == 1) {
                        sprintf(text1, "`3You entered `!1 `3number correctly.\n");
                    }
                    printcolor(text1);
                    prf("\n");
                    pressenter();
                    usrptr->substt = 0x15;
                    lun.room = 3;
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
                strcpy(lun.flags, newcode());
                if (lun.level < 0xc) {
                    prfmsg(0x22, lun.search);
                    lun.hammer_wins++;
                    givestat(4);
                    prf("\n");
                    pressenter();
                    usrptr->substt = 0x15;
                    lun.room = 3;
                    memsave();
                    outprf(usrnum);
                    return 1;
                }
                lun.escapes++;
                escaped(lun.escapes);
                if (allow_winner && lun.escapes >= 3) {
                    prfmsg(0x39);
                    fclose(save_file);
                    if ((save_file = fopen("cwdlsave.dat", "wb")) == 0) {
                        catastro("The \"CWDLSAVE.DAT\" player save file could not RESET!");
                    }
                    fclose(save_file);
                    fclose(mail_file);
                    if ((mail_file = fopen("cwdlmail.dat", "wb")) == 0) {
                        catastro("The \"CWDLMAIL.DAT\" player mail file could not RESET!");
                    }
                    fclose(mail_file);
                    if ((save_file = fopen("cwdlsave.dat", "r+b")) == 0) {
                        catastro("The \"CWDLSAVE.DAT\" player save file could not RESTART!");
                    }
                    if ((mail_file = fopen("cwdlmail.dat", "r+b")) == 0) {
                        catastro("The \"CWDLMAIL.DAT\" player mail file could not RESTART!");
                    }
                    if ((work_file = fopen("lun5data\\winners.txt", "rt")) == 0) {
                        work_file = fopen("lun5data\\winners.txt", "wt");
                    }
                    if (work_file) {
                        fclose(work_file);
                    }
                    if ((work_file = fopen("lun5data\\winners.txt", "r+t")) != 0) {
                        fseek(work_file, 0L, 2);
                        strcpy(text1, ncdate(today()));
                        fprintf(work_file, "`^%s `7(%s) `!Escaped from `@%s `!on `@%s\n", lun.name, lun.userid, hospital_name, text1);
                        fclose(work_file);
                    }
                    outprf(usrnum);
                    online_count = 0;
                    game_won = 1;
                    strcpy(last_player, lun.name);
                    strcpy(last_time, make_time());
                    usrptr->substt = 0x4e;
                    rtkick(0x708, game_just_won);
                    return 1;
                }
                prfmsg(0x38);
                printcolor("`#   Please press <enter> ");
                lun.gold = 0xc8L;
                lun.bank = 0L;
                strcpy(lun.flags, newcode());
                lun.weapon = 0;
                lun.armor = 0;
                lun.hits = 0x14;
                lun.exp = 0L;
                lun.level = 1;
                lun.shadow_fights = closet_fights;
                lun.patient_fights = player_fights;
                lun.guard_pay = 0L;
                lun.loan = 0L;
                lun.stats[14] = 0x30;
                lun.stats[15] = 0x30;
                lun.stats[19] = 0;
                givestat(1);
                givestat(2);
                givestat(3);
                givestat(0xb);
                givestat(5);
                givestat(6);
                givestat(7);
                givestat(8);
                givestat(0x10);
                givestat(0x16);
                for (my_damage = 0; my_damage <= 0x12; my_damage++) {
                    removeitem(level_under);
                }
                lun.room = 3;
                memsave();
                saveonlinestat(2);
                savegame(0);
                outprf(usrnum);
                usrptr->substt = 0x15;
                return 1;
            }
            if (lun.room == 0x17) {
                if (margc == 1 && (sameas(margv[0], "SEND") || sameas(margv[0], "X") || sameas(margv[0], "/S"))) {
                    if (lun.scan_mode) {
                        writemail(lun.id, oth.id, lun.name, 3);
                    }
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (lun.mail_sent >= mail_limit) {
                    printcolor("\n`!Woops! You already met your quota!\n");
                    sprintf(text1, "`3You may only write `@%d `3lines per day. Sorry.\n", mail_limit);
                    printcolor(text1);
                    printcolor("`7Please type `%SEND `7now.\n\n");
                    showmainprompt();
                    return 1;
                }
                if (!lun.scan_mode) {
                    lun.scan_mode++;
                    sprintf(text1, "`@>> `!%s`h`( `3wrote you a letter! `@<<", lun.name);
                    writemail(lun.id, oth.id, text1, 2);
                    memsave();
                }
                rstrin();
                lun.mail_sent++;
                memsave();
                if (lun.mail_sent >= mail_limit) {
                    printcolor("\n`3Due to space limitations in the hospital's post office, that will be\n");
                    printcolor("`3the last line you may send today. Sorry. Write more tomorrow!\n\n");
                }
                strncpy(text1, input, 0x4d);
                writemail(lun.id, oth.id, text1, 1);
                showmainprompt();
                return 1;
            }
            if (lun.room >= 0x18 && lun.room <= 0x1b) {
                if (sameas(margv[0], "X") || sameas(margv[0], "Q") || sameas(margv[0], "R")) {
                    printcolor("\n`@Not so fast! You made the potion... now you DO something with it!\n\n");
                    showmainprompt();
                    return 1;
                }
                if (sameas(margv[0], "O")) {
                    printcolor("`3To which player would you like to donate this potion?\n");
                    printcolor("`9(Enter full or partial name): `$");
                    usrptr->substt = 0x42;
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "D")) {
                    int outcome;
                    long amount;
                    int potion_room;
                    long gold_lost;
                    long exp_lost;
                    outcome = getrandom(1, 2);
                    potion_room = lun.room;
                    if (potion_room == 0x18 && outcome == 1) {
                        printcolor("`^\nThe LIFE potion is GOOD!!!!\n");
                        givestat(0xa);
                        memsave();
                    }
                    if (potion_room == 0x18 && outcome == 2) {
                        printcolor("`^\nYou have made a DEATH potion!!!!\n");
                        lun.hits = 0;
                        gold_lost = (lun.gold / 2L);
                        exp_lost = (lun.exp / 0xaL);
                        lun.gold -= gold_lost;
                        if (lun.gold < 0L) {
                            lun.gold = 0L;
                        }
                        lun.exp -= exp_lost;
                        if (lun.exp < 0L) {
                            lun.exp = 0L;
                        }
                        fseek(today_file, 0L, 2);
                        strcpy(text2, "himself");
                        if (lun.sex == 'F') {
                            strcpy(text2, "herself");
                        }
                        fprintf(today_file, "`!%s`h`( `3killed `!%s`h`( `3with a `^death potion!\n", lun.name, text2);
                        fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                        memsave();
                        usrptr->substt = 0x3a;
                        prf("\n");
                        pressenter();
                        outprf(usrnum);
                        return 1;
                    }
                    if (potion_room == 0x19 && outcome == 1) {
                        printcolor("`0\nThe MONEY potion is GOOD!\n");
                        amount = getlongvalue((goldfromeach(lun.level) * 6L), 0.3f, 1.0f);
                        sprintf(text1, "`2You gain `0%s `2Crazy Bucks!\n", l2as(amount));
                        lun.gold += amount;
                        printcolor(text1);
                    }
                    if (potion_room == 0x19 && outcome == 2) {
                        printcolor("`0\nThe MONEY potion is BAD!\n");
                        amount = getlongvalue((goldfromeach(lun.level) * 6L), 0.3f, 1.0f);
                        sprintf(text1, "`2You have lost `0%s `2Crazy Bucks!\n", l2as(amount));
                        lun.gold -= amount;
                        if (lun.gold < 0L) {
                            lun.gold = 0L;
                        }
                        printcolor(text1);
                    }
                    if (potion_room == 0x1a && outcome == 1) {
                        printcolor("`0\nThe LOVE potion is GOOD!\n");
                        printcolor("`6Now... I wonder what that did?\n");
                        lun.nurse_step = 6;
                    }
                    if (potion_room == 0x1a && outcome == 2) {
                        printcolor("`0\nThe LOVE potion is BAD!\n");
                        printcolor("`6Now... I wonder what that did?\n");
                        lun.nurse_step = 1;
                    }
                    if (potion_room == 0x1b && outcome == 1) {
                        printcolor("`0\nThe EXPERIENCE potion is GOOD!\n");
                        amount = getlongvalue((expfromeach(lun.level) * 6L), 0.3f, 1.0f);
                        sprintf(text1, "`2You gain `0%s `2Experience!\n", l2as(amount));
                        lun.exp += amount;
                        printcolor(text1);
                    }
                    if (potion_room == 0x1b && outcome == 2) {
                        printcolor("`0\nThe EXPERIENCE potion is BAD!\n");
                        amount = getlongvalue((expfromeach(lun.level) * 6L), 0.3f, 1.0f);
                        sprintf(text1, "`2You have lost `0%s `2Experience!\n", l2as(amount));
                        lun.exp -= amount;
                        if (lun.exp < 0L) {
                            lun.exp = 0L;
                        }
                        printcolor(text1);
                    }
                    prf("\n");
                    pressenter();
                    lun.room = 3;
                    memsave();
                    usrptr->substt = 0x15;
                    outprf(usrnum);
                    return 1;
                }
            }
            if (lun.room == 0x1c) {
                int used_pass;
                int menu_choice;
                int trip_count;
                char trips_text[12];
                used_pass = 0;
                if (sameas(lun.entry, "CWD5IGMS.TXT")) {
#ifdef GCWINNT
                    menu_choice = 0;
#endif
                    if (sameas(margv[0], "Q") || sameas(margv[0], "R") || sameas(margv[0], "X")) {
                        usrptr->substt = 0x14;
                        lun.room = 3;
                        memsave();
                        displayroom(lun.room);
                        outprf(usrnum);
                        return 1;
                    }
                    menu_choice = atol(margv[0]);
                    if (menu_choice >= 1 && menu_choice <= elevator_igms) {
                        trips_text[0] = lun.stats[15];
                        trips_text[1] = 0;
                        trip_count = atol(trips_text);
                        if ((!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) && !haskey("MASTER") && trip_count >= 3 && !hasitem(0xa)) {
                            printcolor("\n`2You press the button and suddenly the elevator grunts and groans.\n");
                            printcolor("`2You punch it again... same thing. For the next few minutes you try to\n");
                            printcolor("`2get the elevator to do something `0besides `2grunt and groan, but it\n");
                            printcolor("`2just won't. Then you notice a small sign hanging from the button.\n");
                            printcolor("`2It reads, in bright red: `@Lunatix is ```4UNREGISTERED.``\n");
                            printcolor("`0DOH!! `2you say to yourself, realizing you only get 3 trips per day\n");
                            printcolor("`2until the sysop `0registers `2Lunatix for this BBS. Then you get MORE!!\n\n");
                            showmainprompt();
                            return 1;
                        }
                        if (lun.stats[19] == ' ') {
                            lun.stats[19] = 0;
                        }
                        if (trip_count >= 5 && lun.stats[19] >= bonus_trips) {
                            if (hasitem(0xa)) {
                                used_pass = 1;
                                removeitem(0xa);
                                memsave();
                                savegame(0);
                            } else {
                                printcolor("\n`2You've used the elevator enough for one day. Try tomorrow.\n\n");
                                showmainprompt();
                                return 1;
                            }
                        }
                        if (!used_pass) {
                            if (trip_count < 5) {
                                trip_count++;
                                strcpy(trips_text, l2as((long)trip_count));
                                lun.stats[15] = trips_text[0];
                            } else {
                                lun.stats[19]++;
                            }
                        }
                        memsave();
                        if ((work_file = fopen("Cwd5Elev.dat", "rt")) == 0) {
                            catastro("the LUNATIX IGM DATA file could not be used!");
                        }
                        for (trip_count = 1; trip_count <= menu_choice; trip_count++) {
                            file_text = fgets(text1, 0xfa, work_file);
                        }
                        strcpy(line_buf, text1);
                        fclose(work_file);
                        sprintf(text2, "LUN5ELEV\\%s", line_buf);
                        strcpy(text2, absolute(text2));
                        usrptr->substt = 0x51;
                        text_after();
                        memsave();
                        goigm(text2, "\0", 1); /* (sic) Explicit terminator preserves Borland string pooling. */
                        return 1;
                    }
                    my_damage = getaction();
                    if (my_damage == 1) {
                        action(margv[1], text2, text3);
                        showmainprompt();
                        return 1;
                    }
                    printcolor("`@The elevator groans as you press that button... Button?\n");
                    outprf(usrnum);
                    showmainprompt();
                    return 1;
                }
                strcpy(text1, margv[0]);
                if (strlen(text1) == 1) {
#ifdef GCWINNT
                    int choice = atol(text1);
                    if (choice >= 1 && choice <= igm.choices) {
                        sprintf(text1, "/%dCHOICE", choice);
#else
                    menu_choice = atol(text1);
                    if (menu_choice >= 1 && menu_choice <= igm.choices) {
                        sprintf(text1, "/%dCHOICE", menu_choice);
#endif
                        strcpy(igm.label, text1);
                        igm.mode = 1;
                        memsave();
                        btuinj(usrnum, 0xf0);
                        usrptr->substt = 0x1b;
                        return 1;
                    }
                }
                if (!igm.choices) {
                    rstrin();
                    strncpy(igm.str[1], input, 0x19);
                    memsave();
                    btuinj(usrnum, 0xf0);
                    usrptr->substt = 0x1b;
                    return 1;
                }
            }
            if (lun.room == 0x1d) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 4;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "T")) {
                    if (lun.loan) {
                        printcolor("\n`9Ghengis Khan reminds you that you ``already ``owe him in the sum of\n");
                        sprintf(text1, "`$%s `9Crazy Bucks. It comes due `0%s`9!\n", l2as(lun.loan), loanpaytext(*(int *)&lun.stats[14]));
                        printcolor(text1);
                        printcolor("`9He reminds you that the penalty for non-payment is pretty severe. Heh heh.\n\n");
                        showmainprompt();
                        return 1;
                    }
                    printcolor(prompt(0x46));
                    outprf(usrnum);
                    usrptr->substt = 0x46;
                    memsave();
                    return 1;
                }
                if (sameas(margv[0], "P")) {
                    if (!lun.loan) {
                        prfmsg(0x3e);
                        showmainprompt();
                        return 1;
                    }
                    if (lun.gold < lun.loan) {
                        strcpy(text1, l2as(lun.gold));
                        strcpy(text2, l2as(lun.loan));
                        prfmsg(0x3f, text1, text2);
                        showmainprompt();
                        return 1;
                    }
                    strcpy(text1, l2as(lun.loan));
                    prfmsg(0x40, text1);
                    lun.gold -= lun.loan;
                    lun.loan = 0L;
                    lun.stats[14] = 0x30;
                    memsave();
                    showmainprompt();
                    return 1;
                }
            }
            if (lun.room == 0x1e) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = igm.fight_limit;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "SAVE")) {
                    usrptr->substt = 0x14;
                    user_online = instat(oth.userid, lunatix_state);
                    if (user_online) {
                        printcolor("\n`9The player is currently IN Lunatix. Please ask them to leave\n");
                        printcolor("`9in order to save these changes.\n\n");
                        showmainprompt();
                        return 1;
                    }
                    lun.room = igm.fight_limit;
                    memsave();
                    savegame(1);
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                user_online = atol(margv[0]);
                if (user_online < 1 || user_online > 0x27) {
                    printcolor("`9Please enter a valid `!number `9From `61`9 to `639`9.\n");
                    showmainprompt();
                    return 1;
                }
                if ((!registered || strlen(reg_sysop) < 5 || strlen(reg_bbs) < 5) && (user_online == 0x10 || user_online == 0xf || user_online == 8 || user_online == 9)) {
                    printcolor("\n`a`$That status can only be edited after Lunatix has been REGISTERED.`h\n");
                    printcolor("`9For information on registering, see REGISTER.TXT\n\n");
                    showmainprompt();
                    return 1;
                }
                igm.mode = user_online;
                usrptr->substt = 0x48;
                showedithelp(user_online);
                setinputlen((int)igm.input_max);
                memsave();
                outprf(usrnum);
                return 1;
            }
            if (lun.room == 0x1f) {
                if (sameas(margv[0], "R") || sameas(margv[0], "X")) {
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    cnfload();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "SAVE")) {
                    usrptr->substt = 0x14;
                    lun.room = 1;
                    memsave();
                    cnfsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                user_online = atol(margv[0]);
                if (user_online < 1 || user_online > 0x17) {
                    printcolor("`9Please enter a valid `!number `9From `61`9 to `623`9.\n");
                    showmainprompt();
                    return 1;
                }
                igm.mode = user_online;
                usrptr->substt = 0x49;
                showeditcnf(user_online);
                setinputlen((int)igm.input_max);
                memsave();
                outprf(usrnum);
                return 1;
            }
            if (lun.room == 0x20) {
                int note_choice;
                note_choice = 0;
                if (sameas(margv[0], "R") || sameas(margv[0], "X") || sameas(margv[0], "Q")) {
                    usrptr->substt = 0x14;
                    lun.room = 3;
                    memsave();
                    displayroom(lun.room);
                    outprf(usrnum);
                    return 1;
                }
                if (sameas(margv[0], "S")) {
                    note_choice = 1;
                }
                if (sameas(margv[0], "I")) {
                    note_choice = 2;
                }
                if (note_choice && !hasstat(0x10) && hasitem(0xe)) {
                    removeitem(0xe);
                    givestat(0x10);
                    memsave();
                    savegame(0);
                    printcolor("\n`9Using the `!POSTAGE STAMP `9you are able to write another romantic note.\n\n");
                }
                if (note_choice && !hasstat(0x10)) {
                    strcpy(text1, colorcode(oth.name, 0));
                    prfmsg(0x46, text1);
                    showmainprompt();
                    return 1;
                }
                if (note_choice) {
                    if (note_choice == 2 && lun.stats[17] != '5') {
                        printcolor("`9You haven't been `3romantic `9enough to do that yet!\n");
                        showmainprompt();
                        return 1;
                    }
                    lun.scan_mode = note_choice;
                    memsave();
                    usrptr->substt = 0x4b;
                    printcolor(prompt(0x4b));
                    outprf(usrnum);
                    return 1;
                }
            }
        }
    }
    if (usrptr->substt == 0x15) {
        if (!lun.hits) {
            if (hasstat(0xa)) {
                removestat(0xa);
                lun.hits = getmaxhits(lun.level);
                memsave();
            } else {
                if (!hasstat(0xc)) {
                    setmbk(room_msgs);
                    prfmsg(0x1e);
                    pressenter();
                    outprf(usrnum);
                    usrptr->substt = 0x3b;
                    return 1;
                }
            }
        }
        usrptr->substt = 0x14;
        displayroom(lun.room);
        outprf(usrnum);
        return 1;
    }
    my_damage = getaction();
    if (my_damage == 1) {
        action(margv[1], text2, text3);
        showmainprompt();
        return 1;
    }
    if (my_damage == 2) {
        showmainprompt();
        return 1;
    }
    if (issharedroom(lun.room)) {
        rstrin();
        sprintf(text2, "\r`!%s`3 says: `2", lun.name);
        strcat(text2, input);
        saystuff(text2, 1, lun.room);
        showmainprompt();
        return 1;
    }
    prfmsg(0x25);
    setcolor(9, 0);
    showroomprompt(lun.room);
    usrptr->substt = 0x14;
    outprf(usrnum);
    return 1;
}

#ifdef GCWINNT
/* Show the room and apply its entry effects.
 * Original address: 0x00408FE5.
 */
#else
/* Show the room and apply its entry effects.
 * Original address: 0002:7ED7.
 */
#endif
void displayroom(short room)
{
    memload();
    if (lun.hits == 0) {
        if (hasstat(10)) {
            removestat(10);
            lun.hits = getmaxhits(lun.level);
            memsave();
#ifdef GCWINNT
        } else if (!hasstat(12)) {
#else
            goto show_living_room; /* (sic) BCC retains a dead jump here; using else removes that instruction. */
        }
        if (!hasstat(12)) {
#endif
            setmbk(room_msgs);
            prfmsg(30);
            pressenter();
            outprf(usrnum);
            clrmlt();
            usrptr->substt = 59;
            goto finish_room; /* (sic) BCC shares the message-bank epilogue; early return changes emitted branches. */
        }
    }
#ifndef GCWINNT
show_living_room:
#endif
    if (lun.idle_days != 0) {
        lun.idle_days = 0;
        memsave();
    }
    saveonlinestat(1);
    setinputlen(128);
    setmbk(room_msgs);
    if (hasstat(21) && prompt_hidden == 0 && room != 23 && room != 28 &&
        room != 12 && room != 30 && room != 31 && room != 0) {
        strcpy(text1, whereat(room));
        sprintf(text2, "\n`7LOCATION: `^%s\n\n", text1);
        printcolor(text2);
        if (lun.guard_pay == -1L) {
            lun.guard_pay = 0L;
            sprintf(text2, "`2Your door guard, `6%s`2, sees you wake up and quietly leaves.\n\n", lun.guard_name);
            printcolor(text2);
            lun.guard_pay = 0L;
            memsave();
        }
        if (room != 11) goto after_rooms; /* (sic) BCC shares this room-exit tail; inlining changes emitted branches. */
    }
    if (room == 1) {
        strcpy(text1, random_line1);
        if (lun.guard_pay == -1L) {
            sprintf(text2, "`$Your door guard, %s, `$sees you wake up and quietly leaves.", lun.guard_name);
            strcpy(text1, colorcode(text2, 0));
            lun.guard_pay = 0L;
            memsave();
        }
#ifdef GCWINNT
        prfmsg(0, version, text1);
#else
        prfmsg(0, game_version, text1);
#endif
        setcolor(13, 0);
    }
    if (room == 2) {
#ifdef GCWINNT
        if (lun.illness == 1) prfmsg(1, version);
        if (lun.illness == 2) prfmsg(2, version);
        if (lun.illness == 3) prfmsg(3, version);
#else
        if (lun.illness == 1) prfmsg(1, game_version);
        if (lun.illness == 2) prfmsg(2, game_version);
        if (lun.illness == 3) prfmsg(3, game_version);
#endif
    }
    if (room == 3) {
#ifdef GCWINNT
        prfmsg(4, version, random_line2);
#else
        prfmsg(4, game_version, random_line2);
#endif
        setcolor(14, 0);
    }
    if (room == 4) {
#ifdef GCWINNT
        prfmsg(5, version);
#else
        prfmsg(5, game_version);
#endif
        setcolor(12, 0);
    }
    if (room == 5) {
#ifdef GCWINNT
        prfmsg(6, version);
#else
        prfmsg(6, game_version);
#endif
        setcolor(6, 0);
    }
    if (room == 6) {
#ifdef GCWINNT
        prfmsg(7, version);
#else
        prfmsg(7, game_version);
#endif
        setcolor(13, 0);
    }
    if (room == 7) {
#ifdef GCWINNT
        prfmsg(8, version);
#else
        prfmsg(8, game_version);
#endif
        setcolor(9, 0);
    }
    if (room == 8) {
#ifdef GCWINNT
        prfmsg(9, version);
#else
        prfmsg(9, game_version);
#endif
        setcolor(10, 0);
    }
    if (room == 9) {
#ifdef GCWINNT
        prfmsg(10, version);
#else
        prfmsg(10, game_version);
#endif
        setcolor(10, 0);
    }
    if (room == 10) {
#ifdef GCWINNT
        prfmsg(11, version, oth.name);
#else
        prfmsg(11, game_version, oth.name);
#endif
        setcolor(6, 0);
    }
    if (room == 11) {
        long gold;
        long cost;
#ifdef GCWINNT
        int hp, max_hp, diff, healed = 0;
#else
        int hp, max_hp, diff, healed = 0, full;
#endif
        if (!hasstat(21) || prompt_hidden != 0)
#ifdef GCWINNT
            prfmsg(12, version);
#else
            prfmsg(12, game_version);
#endif
        setcolor(13, 0);
        max_hp = getmaxhits(lun.level);
        gold = lun.gold;
        cost = healahit(lun.level);
        hp = lun.hits;
#ifdef GCWINNT
        diff = getmaxhits(lun.level) - hp;
#else
        full = getmaxhits(lun.level);
        diff = full - hp;
#endif
        sprintf(text1, "`2It costs `0%s `2crazy bucks to heal `01 `2hit point.\n", l2as(cost));
        printcolor(text1);
        if (diff <= 0) {
            printcolor("`9You are already as healthy as you can get.\n\n");
            pressenter();
#ifdef GCWINNT
        } else {
            while (gold >= cost && hp < max_hp) {
                gold -= cost;
                hp++;
                healed++;
            }
            sprintf(text1, "`!%s `3hit points have been healed for `!%s `3crazy bucks.\n\n", l2as((long)healed), l2as(lun.gold - gold));
            printcolor(text1);
            lun.gold = gold;
            lun.hits = hp;
#else
            goto healed_up; /* (sic) BCC shares this healing epilogue; inlining changes emitted branches. */
#endif
        }
#ifndef GCWINNT
        while (gold >= cost && hp < max_hp) {
            gold -= cost;
            hp++;
            healed++;
        }
        sprintf(text1, "`!%s `3hit points have been healed for `!%s `3crazy bucks.\n\n", l2as((long)healed), l2as(lun.gold - gold));
        printcolor(text1);
        lun.gold = gold;
        lun.hits = hp;
healed_up:
#endif
        pressenter();
        usrptr->substt = 21;
        lun.room = 2;
        memsave();
        goto finish_room; /* (sic) BCC shares the message-bank epilogue; early return changes emitted branches. */
    }
    if (room == 12) {
        int i;
        strcpy(line_buf, "  ");
        if ((work_file = fopen("cwdlwall.dat", "rt")) == 0) {
            sprintf(text1, "The file CWDLWALL.DAT could not be opened!");
            catastro(text1);
        }
        for (i = 0; i < 16; i++) {
            file_text = fgets(text1, 250, work_file);
            strcpy(text3, colorcode(text1, 0));
            strcpy(wall_lines[i], text3);
        }
        fclose(work_file);
        prfmsg(13, wall_lines[0], wall_lines[1], wall_lines[2], wall_lines[3],
               wall_lines[4], wall_lines[5], wall_lines[6], wall_lines[7],
               wall_lines[8], wall_lines[9], wall_lines[10], wall_lines[11],
               wall_lines[12], wall_lines[13], wall_lines[14], wall_lines[15]);
        setcolor(12, 0);
    }
    if (room == 13) {
        char him_her[6];
        strcpy(him_her, "him");
        if (oth.sex == 'F') strcpy(him_her, "her");
        strcpy(text1, removecolor(oth.name));
#ifdef GCWINNT
        prfmsg(14, version, text1, text1, him_her, him_her);
#else
        prfmsg(14, game_version, text1, text1, him_her, him_her);
#endif
        setcolor(9, 0);
    }
    if (room == 14) {
        char him_her[6], he_she[6], his_her[6];
        strcpy(him_her, "him");
        strcpy(he_she, "he");
        strcpy(his_her, "his");
        if (oth.sex == 'F') {
            strcpy(him_her, "her");
            strcpy(he_she, "she");
            strcpy(his_her, "her");
        }
        strcpy(text1, colorcode(oth.name, 0));
        prfmsg(15, text1, him_her, he_she, his_her);
        setcolor(9, 0);
    }
#ifdef GCWINNT
    if (room == 15) { prfmsg(16, version); setcolor(10, 0); }
    if (room == 16) { prfmsg(17, version); setcolor(10, 0); }
    if (room == 17) { prfmsg(18, version); setcolor(10, 0); }
    if (room == 19) { prfmsg(19, version); setcolor(10, 0); }
    if (room == 20) { prfmsg(20, version); setcolor(10, 0); }
    if (room == 21) { prfmsg(21, version); setcolor(10, 0); }
    if (room == 22) { prfmsg(22, version); setcolor(11, 0); }
#else
    if (room == 15) { prfmsg(16, game_version); setcolor(10, 0); }
    if (room == 16) { prfmsg(17, game_version); setcolor(10, 0); }
    if (room == 17) { prfmsg(18, game_version); setcolor(10, 0); }
    if (room == 19) { prfmsg(19, game_version); setcolor(10, 0); }
    if (room == 20) { prfmsg(20, game_version); setcolor(10, 0); }
    if (room == 21) { prfmsg(21, game_version); setcolor(10, 0); }
    if (room == 22) { prfmsg(22, game_version); setcolor(11, 0); }
#endif
    if (room == 23) {
        setinputlen(76);
        strcpy(text1, colorcode(oth.name, 0));
        prfmsg(23, text1);
        setcolor(11, 0);
    }
#ifdef GCWINNT
    if (room == 24) { prfmsg(24, version); setcolor(11, 0); }
    if (room == 25) { prfmsg(25, version); setcolor(11, 0); }
    if (room == 26) { prfmsg(26, version); setcolor(11, 0); }
    if (room == 27) { prfmsg(27, version); setcolor(11, 0); }
#else
    if (room == 24) { prfmsg(24, game_version); setcolor(11, 0); }
    if (room == 25) { prfmsg(25, game_version); setcolor(11, 0); }
    if (room == 26) { prfmsg(26, game_version); setcolor(11, 0); }
    if (room == 27) { prfmsg(27, game_version); setcolor(11, 0); }
#endif
    if (room == 28) {
        igm.file_pos = igm.loop_pos;
        memsave();
        btuinj(usrnum, 240);
        usrptr->substt = 27;
        goto finish_room; /* (sic) BCC shares the message-bank epilogue; early return changes emitted branches. */
    }
#ifdef GCWINNT
    if (room == 29) { prfmsg(28, version); setcolor(11, 0); }
#else
    if (room == 29) { prfmsg(28, game_version); setcolor(11, 0); }
#endif
    if (room == 30) { viewedit(); setcolor(13, 0); }
    if (room == 31) { configedit(); setcolor(13, 0); }
    if (room == 32) {
        strcpy(text1, colorcode(oth.name, 0));
        strcpy(text3, "him");
        if (oth.sex == 'F') strcpy(text3, "her");
#ifdef GCWINNT
        prfmsg(29, version, text1, text3, text3);
#else
        prfmsg(29, game_version, text1, text3, text3);
#endif
        setcolor(11, 0);
    }
after_rooms:
    whoishere();
    showroomprompt(room);
    savegame(0);
finish_room:
    setmbk(main_msgs);
}

#ifdef GCWINNT
/* Expand our color codes and print the text.
 * Original address: 0x004099E2.
 */
#else
/* Expand our color codes and print the text.
 * Original address: 0002:88A1.
 */
#endif
void printcolor(char *p)
{
 char buffer[1048];strcpy(buffer,colorcode(p,keep_colors));prf(buffer);
}

#ifdef GCWINNT
/* Continue a pending player scan or IGM command.
 * Original address: 0x00409A1D.
 */
#else
/* Continue a pending player scan or IGM command.
 * Original address: 0002:88DE.
 */
#endif
void lunatix_status(void)
{
    int flag = 0;
    char buf[256];
    char patient_name[40], guard_label[40], num[12];
    if (game_won && usrptr->substt != 0x4e) {
        notifywin();
        outprf(usrnum);
        if (usrptr->substt > 0) {
            removestat(9);
            removeonline(lun.id, 1);
        }
        usrptr->substt = 0x4e;
        return;
    }
    if (status == 5) {
        memload();
        if (usrptr->substt == 0x14) {
            btuoes(usrnum, 0);
            clrmlt();
            return;
        }
        clrmlt();
        return;
    }
    if (status == 0xf0) {
        setmbk(main_msgs);
        memload();
        if (usrptr->substt == 0x18) {
            if (lun.scan_start) {
                lun.scan_start = 0;
                flag = 1;
                memsave();
            }
            if (lun.scan_mode) {
                fseek(today_file, lun.scan_pos, 0);
                file_text = mdfgets(buf, 250, today_file);
            } else {
                fseek(yesterday_file, lun.scan_pos, 0);
                file_text = mdfgets(buf, 250, yesterday_file);
            }
            if (((today_file->flags & 0x20) && lun.scan_mode != 0) || ((yesterday_file->flags & 0x20) && lun.scan_mode == 0) || strlen(buf) < 1) {
                if (flag) printcolor("`4\376\376\376`@\376\376\376 `5The daily news is... BLANK!!! ARGH!!! NO!!!! IS THIS THE END???`@\376\376\376`4\376\376\376\n");
                prf("\n\n");
                pressenter();
                usrptr->substt = lun.return_step;
                outprf(usrnum);
                return;
            }
            strcpy(file_text, buf);
            setcolor(3, 0);
            printcolor(file_text);
            setcolor(3, 0);
            outprf(usrnum);
            if (lun.scan_mode) lun.scan_pos = ftell(today_file);
            else lun.scan_pos = ftell(yesterday_file);
            lun.counter++;
            memsave();
            if (lun.counter > 19L) {
                usrptr->substt = 0x35;
                printcolor("`@Reading the news... `$<Enter>`7=`!Continue`7, `$<Q>`7=`!Quit `8:`7:");
                outprf(usrnum);
                return;
            }
            usrptr->substt = 0x18;
            btuinj(usrnum, 0xf0);
            return;
        }
        if (usrptr->substt == 0x1a) {
            fseek(save_file, lun.scan_pos, 0);
            read_size = fread(oth.userid, 1, player_size, save_file);
            lun.scan_result = 0;
            lun.scan_pos = ftell(save_file);
            memsave();
            if (read_size < player_size || read_size > player_size || (feof(save_file))) {
                if (lun.scan_mode == 3) {
                    printcolor("`!Er... are you trying to `%invent `!new players?\n");
                    usrptr->substt = (int)lun.amount;
                    outprf(usrnum);
                    btuinj(usrnum, 0xf0);
                    return;
                }
                if (lun.scan_mode == 4) {
                    oth.weapon = (int)lun.amount;
                    oth.armor = lun.held_armor;
                    oth.level = lun.held_level;
                    oth.hits = lun.held_hits;
                    strcpy(oth.name, lun.search);
                    prf("\n\n");
                    pressenter();
                    outprf(usrnum);
                }
                if (lun.scan_mode == 5) {
                    printcolor(lun.entry);
                    printcolor("`6 <-- Is This Correct `6(`$Y`6/`$N`6): ");
                    usrptr->substt = lun.return_step;
                    outprf(usrnum);
                    return;
                }
                memsave();
                usrptr->substt = lun.return_step;
                btuinj(usrnum, 0xf0);
                return;
            }
            memload();
            if (lun.scan_mode == 1) {
                lun.counter++;
                memsave();
                if (lun.counter >= max_players) {
                    strcpy(text2, l2as(max_players));
                    usrptr->substt = 0x45;
                    prfmsg(0x37, text2);
                    pressenter();
                    outprf(usrnum);
                    return;
                }
            }
            strcpy(buf, removecolor(oth.name));
            if (sameas(oth.userid, lun.search) && lun.scan_mode == 1) lun.scan_result = 1;
            if (sameas(oth.id, lun.search) && lun.scan_mode == 2) lun.scan_result = 1;
            if (samein(lun.search, buf) && lun.scan_mode == 3) lun.scan_result = 1;
            if (sameas(lun.search, buf) && lun.scan_mode == 5) lun.scan_result = 1;
            memsave();
            if (lun.scan_mode == 4 && oth.idle_days < 0xfa) {
#ifdef GCWINNT
                int i = 0;
#else
                int i;
#endif
                strcpy(buf, "```%  ```# ```%   ``");
                if (oth.sex == 'M') buf[9] = '9';
                buf[10] = oth.sex;
                if (oth.stats[9] == '*') {
                    buf[4] = 0xfe;
                    buf[5] = 0xf9;
                    buf[15] = 0xf9;
                    buf[16] = 0xfe;
                }
                printcolor(buf);
                i = strlen(oth.name) - strlen(removecolor(oth.name)) + 21;
                strcpy(buf, pad(oth.name, i));
                printcolor("`$");
                printcolor(buf);
                strcpy(buf, prefix(l2as(oth.level), 3));
                printcolor("`!");
                printcolor(buf);
                strcpy(buf, prefix(l2as(oth.exp), 12));
                printcolor("`!");
                printcolor(buf);
                strcpy(buf, "`%    YES   ");
                if (oth.hits < 1) strcpy(buf, "`4    NO!   ");
                printcolor(buf);
                strcpy(buf, prefix(l2as(oth.kills), 5));
                printcolor("`7");
                printcolor(buf);
                strcpy(buf, prefix(l2as(oth.hammer_wins), 7));
                printcolor("`7");
                printcolor(buf);
                strcpy(buf, prefix(l2as(oth.escapes), 7));
                if (oth.escapes) printcolor("`$");
                else printcolor("`7");
                printcolor(buf);
                strcpy(buf, "`%  ERROR");
                if (oth.illness == 1) strcpy(buf, "`0  Hom M");
                if (oth.illness == 2) strcpy(buf, "`!  Man D");
                if (oth.illness == 3) strcpy(buf, "`@  Par S");
                printcolor(buf);
                lun.counter++;
                prf("\n");
                outprf(usrnum);
            }
            memsave();
            if (lun.scan_mode == 3 && lun.scan_result) {
                unsigned char c;
                c = '9';
                if (oth.sex == 'f' || oth.sex == 'F') c = '#';
                sprintf(buf, "`3Do you mean: `^%s`(`h `8(`%c%c`8)`3?  `!(`^Y`@es`!/`^N`@o`!/`7Q`4uit`!)`3? ", oth.name, c, oth.sex);
                printcolor(buf);
                usrptr->substt = 0x31;
                outprf(usrnum);
                return;
            }
            if (lun.scan_mode == 5 && lun.scan_result) {
                strcpy(buf, removecolor(lun.name));
                strcpy(text2, removecolor(lun.entry));
                if (!sameas(buf, text2)) {
                    printcolor(lun.entry);
                    printcolor("`6 Is ALREADY a player in Lunatix!\n");
                    printcolor("\n`$Pick a different name: ");
                    usrptr->substt = (int)lun.counter;
                    outprf(usrnum);
                    return;
                }
                lun.scan_result = 0;
            }
            if (lun.scan_result) {
                usrptr->substt = lun.return_step;
                btuinj(usrnum, 0xf0);
                return;
            }
            if (lun.scan_mode == 4 && lun.counter > 19L) {
                usrptr->substt = 0x36;
                printcolor("`@Player Listing... `$<Enter>`7=`!Continue`7, `$<Q>`7=`!Quit `8:`7:");
                outprf(usrnum);
                return;
            }
            usrptr->substt = 0x1a;
            btuoes(usrnum, 0);
            clrmlt();
            btuinj(usrnum, 0xf0);
            return;
        }
        if (usrptr->substt == 0x1b) {
            if (igm.resume_time > 0L) {
                if (time(clock_ptr) >= igm.resume_time) {
                    igm.resume_time = 0L;
                    memsave();
                } else goto finish_igm_cycle; /* (sic) BCC shares the IGM cycle tail; restructuring changes nesting and register weights. */
            }
            if ((work_file = fopen(lun.entry, "r+t")) == 0) {
                sprintf(buf, "The IGM file \"%s\" could not be used!\n", lun.entry);
                prf(buf);
                prf("Please notify your sysop of this message.\n");
                prf("After writing down this message, press <Enter>\n");
                lun.return_step = 0x15;
                return;
            }
            cycle_lines = 0;
#ifdef GCWINNT
        do {
#else
        next_igm_command:
#endif
            cycle_lines++;
            if (igm.file_pos >= igm.file_end) {
                fclose(work_file);
                printcolor("\n`#Please press `$<enter> `#to continue: ");
                usrptr->substt = lun.igm_return_step;
                lun.room = lun.saved_room;
                memsave();
                saveonlinestat(1);
                strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                saveonlinestat(4);
                outprf(usrnum);
                cycle_lines = 0;
                btuinj(usrnum, 0xf0);
                return;
            }
            fseek(work_file, igm.file_pos, 0);
            strcpy(line_buf, "  ");
            file_text = fgets(buf, 258, work_file);
            strcpy(line_buf, buf);
            igm.file_pos = ftell(work_file);
            if (cycle_lines >= cycle_threshold) fclose(work_file);
            my_damage = getigmval(line_buf);
            memsave();
            if (my_damage != 0) {
                if (my_damage == 1) {
                    usrptr->substt = 0x43;
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    outprf(usrnum);
                    clrmlt();
                    cycle_lines = 0;
                    return;
                }
                if (my_damage == 3) {
                    usrptr->substt = 0x44;
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    outprf(usrnum);
                    clrmlt();
                    cycle_lines = 0;
                    return;
                }
                if (my_damage == 4) {
                    usrptr->substt = lun.igm_return_step;
                    lun.room = lun.saved_room;
                    memsave();
                    outprf(usrnum);
                    clrmlt();
                    saveonlinestat(1);
                    strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                    saveonlinestat(4);
                    btuinj(usrnum, 0xf0);
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    cycle_lines = 0;
                    return;
                }
                if (my_damage == 5) {
                    usrptr->substt = 0x14;
                    lun.room = 0x1c;
                    memsave();
                    saveonlinestat(1);
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    outprf(usrnum);
                    clrmlt();
                    showmainprompt();
                    cycle_lines = 0;
                    return;
                }
                if (my_damage == 6) {
                    memsave();
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    outprf(usrnum);
                    clrmlt();
                    cycle_lines = 0;
                    goigm(lun.entry, "\0", 0); /* (sic) Explicit terminator preserves Borland string pooling. */
                    return;
                }
                if (my_damage == 7) {
                    strcpy(lun.entry, igm.str[8]);
                    igm.file_pos = igm.saved_pos;
                    igm.input_max = igm.saved_input_max;
                    igm.loop_pos = igm.saved_loop_pos;
                    igm.file_end = igm.saved_file_end;
                    strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
                    igm.saved_pos = 0L;
                    igm.saved_input_max = 0L;
                    igm.saved_loop_pos = 0L;
                    if (cycle_lines < cycle_threshold) fclose(work_file);
                    outprf(usrnum);
                    clrmlt();
                    memsave();
                    cycle_lines = 0;
                    btuinj(usrnum, 0xf0);
                    return;
                }
            }
        finish_igm_cycle:
            if (cycle_lines < cycle_threshold && igm.resume_time <= 0L) {
                outprf(usrnum);
                clrmlt();
#ifdef GCWINNT
                continue;
#else
                goto next_igm_command; /* (sic) BCC keeps this back edge outside a loop; loop nesting changes register weights. */
#endif
            }
            cycle_lines = 0;
            if (work_file != 0) fclose(work_file);
            usrptr->substt = 0x1b;
            outprf(usrnum);
            btuinj(usrnum, 0xf0);
            return;
#ifdef GCWINNT
        } while (1);
#endif
        }
        if (usrptr->substt == 0x19) {
            fseek(mail_file, lun.scan_pos, 0);
            read_size = fread(mail.first, 1, 0x76, mail_file);
            if (((feof(mail_file)) && lun.scan_mode != 0) || read_size < 0x76) {
                if (lun.scan_start) {
                    if (lun.amount > 0L) prf("\n");
                    printcolor("\r`4\376\376\376`@\376\376\376 `!You have no mail today. Sorry. `@\376\376\376`4\376\376\376\n");
                }
                prf("\n\n");
                pressenter();
                usrptr->substt = lun.return_step;
                outprf(usrnum);
                return;
            }
            if (mail.is_read == 0) {
                int n;
                n = processmail();
                if ((mail.value == 5 || mail.value == 6) && n) {
                    lun.scan_pos = ftell(mail_file);
                    memsave();
                    usrptr->substt = 0x4c;
                    outprf(usrnum);
                    return;
                }
            }
            lun.scan_pos = ftell(mail_file);
            if (lun.amount >= 20L) {
                printcolor("`&...");
                lun.amount = 0L;
            }
            memsave();
            if (lun.counter > 19L) {
                usrptr->substt = 0x41;
                printcolor("`@Reading your mail... `$<Enter>`7=`!Continue`7:");
                outprf(usrnum);
                return;
            }
            outprf(usrnum);
            usrptr->substt = 0x19;
            btuinj(usrnum, 0xf0);
            return;
        }
        if (usrptr->substt == 0x20) {
            memload();
            if (lun.scan_result == 0) PlayerInit(usaptr);
            else memmove( lun.userid,oth.userid, player_size);
            if (lun.idle_days >= 0xfa) {
                printcolor("`9I'm sorry. Your player committed `3SUICIDE `9Today.\n");
                printcolor("`9You must wait until tomorrow to start a new character.\n");
                printcolor("\n`4Please press <ENTER> To return to the realm of the dead: ");
                outprf(usrnum);
                usrptr->substt = 0x4e;
                return;
            }
            pressenter();
            outprf(usrnum);
            lun.room = 1;
            usrptr->substt = 2;
            memsave();
            outprf(usrnum);
            return;
        }
        if (usrptr->substt == 0x1c) {
            if (lun.scan_result) {
                if (sameas(lun.name, oth.name)) {
                    printcolor("`@Don't break into your ```5own ```@room, silly!\n");
                    showmainprompt();
                    return;
                }
                user_online = instat(oth.userid, lunatix_state);
                if (user_online) {
                    strcpy(buf, colorcode(oth.name, 0));
                    prfmsg(0x31, buf, buf, buf);
                    showmainprompt();
                    return;
                }
                if (oth.guard_pay) {
                    long cost;
                    cost = oth.guard_pay << 3;
                    strcpy(patient_name, colorcode(oth.name, 0));
                    strcpy(guard_label, colorcode(oth.guard_name, 0));
                    strcpy(num, l2as(cost));
                    if (lun.gold < cost) {
                        sprintf(buf, "\n`6%s `6is guarding `6%s's `6room!\n", oth.guard_name, oth.name);
                        printcolor(buf);
                        strncpy(buf, randomline("lun5data\\lunguard.txt"), 0x4f);
                        strcpy(text3, setstring(buf, oth.guard_name, oth.guard_name));
                        sprintf(text2, "%s\n", text3);
                        printcolor(text2);
                        if (hasitem(5)) {
                            strcpy(buf, colorcode(oth.guard_name, 0));
                            strcpy(text2, colorcode(oth.name, 0));
                            prfmsg(0x32, buf, text2);
                            prf("\n");
                            pressenter();
                            removeitem(5);
                            lun.room = 0xd;
                            usrptr->substt = 0x15;
                            memsave();
                            outprf(usrnum);
                            return;
                        }
                        showmainprompt();
                        return;
                    }
                    prfmsg(0x19, patient_name, guard_label, patient_name, guard_label, num);
                    usrptr->substt = 0x34;
                    strcpy(buf, prompt(0x34));
                    printcolor(buf);
                    outprf(usrnum);
                    memsave();
                    return;
                }
                usrptr->substt = 0x14;
                lun.room = 0xd;
                memsave();
                displayroom(lun.room);
                outprf(usrnum);
                return;
            }
            showmainprompt();
            return;
        }
        if (usrptr->substt == 0x21) {
            if (lun.scan_result) {
                if (sameas(lun.name, oth.name)) {
                    printcolor("\n`!I'm sorry, you cannot edit yourself.\n");
                    printcolor("`!That would be too much like cheating.\n\n");
                    showmainprompt();
                    return;
                }
                usrptr->substt = 0x14;
                lun.room = 0x1e;
                memsave();
                displayroom(lun.room);
                outprf(usrnum);
                return;
            }
            showmainprompt();
            return;
        }
        if (usrptr->substt == 0x23) {
            if (lun.scan_result) {
                if (sameas(lun.name, oth.name)) {
                    printcolor("\n`!As luck would have it, you don't need any of your own Crazy Bucks.\n\n");
                    showmainprompt();
                    return;
                }
                printcolor("`8--`5 ");
                printcolor(removecolor(oth.name));
                sprintf(buf, "`5%s`(`h is at level `#%d`5.\n", oth.name, oth.level);
                printcolor(buf);
                sprintf(buf, "   `5You have `#%s `5Crazy Bucks onhand.\n", l2as(lun.gold));
                printcolor(buf);
                printcolor(prompt(0x53));
                outprf(usrnum);
                usrptr->substt = 0x53;
                memsave();
                return;
            }
            showmainprompt();
            return;
        }
        if (usrptr->substt == 0x22) {
            if (lun.scan_result) {
                if (sameas(lun.name, oth.name)) {
                    printcolor("\n\"`!Heh, babeh\" `3You say to yourself. `!\"You're lookin' mighty fine.\"\n");
                    printcolor("`3After a few moments, you haven't responded to yourself, so you give up.\n\n");
                    showmainprompt();
                    return;
                }
                if (lun.sex == oth.sex && same_sex_flirts == 0) {
                    printcolor("\n`!Dr. Hammer would certainly disapprove of that...\n");
                    printcolor("`!Please choose somebody of the opposite sex...\n\n");
                    showmainprompt();
                    return;
                }
                usrptr->substt = 0x14;
                lun.room = 0x20;
                memsave();
                displayroom(lun.room);
                outprf(usrnum);
                return;
            }
            showmainprompt();
            return;
        }
        if (usrptr->substt == 0x1d) {
            if (lun.scan_result) {
                if (sameas(lun.name, oth.name)) {
                    printcolor("\n`!First it's talking to yourself, then it's writing mail to yourself...\n");
                    printcolor("`!What's next? Inviting yourself out on a date?  `9Sheesh...\n\n");
                    showmainprompt();
                    return;
                }
                usrptr->substt = 0x14;
                lun.scan_mode = 0;
                lun.room = 0x17;
                memsave();
                displayroom(lun.room);
                outprf(usrnum);
                return;
            }
            showmainprompt();
            return;
        }
        if (usrptr->substt == 0x1e) {
            if (lun.scan_result) {
                int r;
                long amt;
                int kind;
                r = getrandom(1, 2);
                kind = lun.room;
                if (sameas(lun.name, oth.name)) {
                    printcolor("\n`!uhm... wouldn't that just be the same as taking it yourself...?\n\n");
                    showmainprompt();
                    return;
                }
                user_online = instat(oth.userid, lunatix_state);
                if (user_online) {
                    sprintf(buf, "\n`3%s`h`( `9does not wish to accept the potion. sorry.\n\n", oth.name);
                    printcolor(buf);
                    showmainprompt();
                    return;
                }
                if (kind == 0x18 && r == 1) {
                    printcolor("`^\nThe LIFE potion is GOOD!!!!\n");
                    sprintf(buf, "`7I bet %s`h`( `7will be overjoyed to get it!\n", oth.name);
                    printcolor(buf);
                    oth.stats[10] = '*';
                    memsave();
                    sprintf(buf, "`^---- `$%s`h`( `@accidentally sent you a `^LIFE `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x18 && r == 2) {
                    printcolor("`^\nYou have made a DEATH potion!!!!\n");
                    sprintf(buf, "`7I bet %s`h`( `7will be outraged because of this!\n", oth.name);
                    printcolor(buf);
                    oth.hits = 0;
                    fseek(today_file, 0L, 2);
                    fprintf(today_file, "`!%s`h`( `3killed `!%s`h`( `3with a `^death potion!\n", lun.name, oth.name);
                    fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                    memsave();
                    sprintf(buf, "`^---- `$%s`h`( `@has KILLED you with a `^DEATH `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "`7You did NOT loose any experience or money though.", 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x19 && r == 1) {
                    printcolor("`0\nThe MONEY potion is GOOD!\n");
                    amt = getlongvalue(goldfromeach(oth.level) * 6, 0.3f, 1.0f);
                    sprintf(buf, "`0%s`h`( `2gains `0%s `2Crazy Bucks!\n", oth.name, l2as(amt));
                    oth.gold += amt;
                    printcolor(buf);
                    sprintf(buf, "`^---- `$%s`h`( `@accidentally sent you a `0GOOD MONEY `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x19 && r == 2) {
                    printcolor("`0\nThe MONEY potion is BAD!\n");
                    amt = getlongvalue(goldfromeach(oth.level) * 6, 0.3f, 1.0f);
                    sprintf(buf, "`0%s`h`( `2has lost lost `0%s `2Crazy Bucks!\n", oth.name, l2as(amt));
                    oth.gold -= amt;
                    if (oth.gold < 0L) oth.gold = 0L;
                    printcolor(buf);
                    sprintf(buf, "`^---- `$%s`h`( `@sent you a `@BAD MONEY `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x1a && r == 1) {
                    printcolor("`0\nThe LOVE potion is GOOD!\n");
                    sprintf(buf, "`6Now... I wonder what that did for %s`h`(?\n", oth.name);
                    printcolor(buf);
                    oth.nurse_step = 6;
                    sprintf(buf, "`^---- `$%s`h`( `@accidentally sent you a `#GOOD LOVE `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x1a && r == 2) {
                    printcolor("`0\nThe LOVE potion is BAD!\n");
                    sprintf(buf, "`6Now... I wonder what that did to %s`h`(?\n", oth.name);
                    printcolor(buf);
                    oth.nurse_step = 1;
                    sprintf(buf, "`^---- `$%s`h`( `@sent you a `#BAD LOVE `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x1b && r == 1) {
                    printcolor("`0\nThe EXPERIENCE potion is GOOD!\n");
                    amt = getlongvalue(expfromeach(oth.level) * 6, 0.3f, 1.0f);
                    sprintf(buf, "`0%s`h`( `2has gained `0%s `2Experience!\n", oth.name, l2as(amt));
                    oth.exp += amt;
                    printcolor(buf);
                    sprintf(buf, "`^---- `$%s`h`( `@accidentally sent you a `!GOOD EXPERIENCE `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                if (kind == 0x1b && r == 2) {
                    printcolor("`0\nThe EXPERIENCE potion is BAD!\n");
                    amt = getlongvalue(expfromeach(oth.level) * 6, 0.3f, 1.0f);
                    sprintf(buf, "`0%s`h`( `2has lost `0%s `2Experience!\n", oth.name, l2as(amt));
                    oth.exp -= amt;
                    if (oth.exp < 0L) oth.exp = 0L;
                    printcolor(buf);
                    sprintf(buf, "`^---- `$%s`h`( `@sent you a `!BAD EXPERIENCE `@potion!", lun.name);
                    writemail(lun.id, oth.id, buf, 4);
                    writemail(lun.id, oth.id, "  ", 4);
                }
                prf("\n");
                pressenter();
                lun.room = 3;
                memsave();
                savegame(1);
                usrptr->substt = 0x15;
                outprf(usrnum);
                return;
            }
            showmainprompt();
            return;
        }
    }
    dfsthn();
}

#ifdef GCWINNT
/* Show today's or yesterday's hospital news.
 * Original address: 0x0040B9BC.
 */
#else
/* Show today's or yesterday's hospital news.
 * Original address: 0002:A8E0.
 */
#endif
void viewdaily(int flag)
{
 lun.return_step=usrptr->substt;
 lun.scan_start=1;
 lun.scan_pos=0L;
 lun.scan_mode=flag;
 lun.counter=6;
 if(lun.scan_mode) prfmsg(39,hospital_name);
 else prfmsg(40,hospital_name);
 outprf(usrnum);
 memsave();
 btuinj(usrnum,240);
 usrptr->substt=24;
}

#ifdef GCWINNT
/* Print the command prompt for this room.
 * Original address: 0x0040BA53.
 */
#else
/* Print the command prompt for this room.
 * Original address: 0002:A978.
 */
#endif
void showmainprompt(void) { setcolor(9,0); showroomprompt(lun.room); usrptr->substt=20; outprf(usrnum); }

#ifdef GCWINNT
/* Play a round of combat and settle the result.
 * Original address: 0x0040BA89.
 */
#else
/* Play a round of combat and settle the result.
 * Original address: 0002:A9B6.
 */
#endif
int attack(int flag)
{
 int rounds=0;
 int special;
 stash_event=0;
 fight_room=0;
 foe_weapon=0;
 foe_armor=0;
 foe_level=0;
 foe_hits=0;
 memload();
 prf("-- ATTACK!! --\n");
 foe_weapon=oth.weapon;
 foe_armor=oth.armor;
 foe_level=oth.level;
 foe_hits=oth.hits;
 fight_room=lun.room;
#ifdef GCWINNT
for(;;) {
#else
do {
#endif
  special=0;
  rounds++;
  if(fight_room==14 && oth.items[16]=='*') {
   sprintf(text1,"`9\376\376\376 `#%s`#`h`( IS ON A `3SUGAR RUSH `#AND GETS THE FIRST HIT!`3!\n",oth.name);
   printcolor(text1);
  } else {
   luck_low=0.95f;
   if(fight_room==10) luck_low=0.5f;
   luck_high=1.0f;
   my_factor=0.7f;
   foe_factor=0.5f;
   level_over=lun.level-foe_level+1;
   if(level_over<0) level_over=0;
   level_under=foe_level-lun.level+1;
   if(level_under<0) level_under=0;
   my_attack=weaponadd(lun.weapon);
   foe_defense=getvalue(defenseadd(foe_armor),luck_low,luck_high);
   my_factor=(double)my_factor+level_over*0.5f;
   my_attack=my_attack*my_factor;
   if(fight_room==14 && hasstat(4)) {
    sprintf(text1,"`7\376\376\376 `9YOU USE YOUR `3UNFAIR ADVANTAGE `9AGAINST `3%s!\n",oth.name);
    printcolor(text1);
    removestat(4);
    memsave();
    my_attack=(14-lun.level)*my_attack;
   }
   foe_factor=(double)foe_factor+level_under*0.5f;
   foe_defense=foe_defense*foe_factor;
   my_damage=gethitlev(my_attack,foe_defense,0.75f,1.0f);
   if(fight_room==14) my_damage=gethitlev(my_attack,foe_defense,0.25f,0.75f);
#ifdef GCWINNT
   if(fight_room==10 && hasitem(0)) my_damage=my_damage*3+3;
#else
   if(fight_room==10 && hasitem(0)) my_damage=(my_damage+1)*3;
#endif
   my_damage=getrandom(1,2)*my_damage;
   if(lun.weapon==0) my_damage=my_damage/2;
  }
  my_factor=1.0f;
  foe_factor=1.0f;
  level_over=lun.level-foe_level+1;
  if(level_over<0) level_over=0;
  level_under=foe_level-lun.level+1;
  if(level_under<0) level_under=0;
  my_defense=defenseadd(lun.armor);
  foe_attack=getvalue(weaponadd(foe_weapon),luck_low,luck_high);
  my_factor=(double)my_factor+level_over*0.5f;
  my_defense=my_defense*my_factor;
  if(fight_room==14 && oth.items[12]=='*') {
   special=1;
   foe_attack=(14-oth.level)*foe_attack;
  }
  foe_factor=(double)foe_factor+level_under*0.5f;
  foe_attack=foe_attack*foe_factor;
  foe_damage=gethitlev(foe_attack,my_defense,0.25f,1.0f);
  if(fight_room==14) {
   foe_damage=gethitlev(foe_attack,my_defense,0.25f,0.75f);
   foe_damage=getrandom(1,2)*foe_damage;
  }
  if(fight_room==14 && oth.items[16]=='*') {
   oth.items[16]=' ';
   memsave();
   savegame(1);
  } else {
   if(my_damage<=0) {
    sprintf(text1,"`0-- `2You Miss `0%s`h`( `2Completely!\n",oth.name);
    printcolor(text1);
   }
   if(my_damage>0) {
    sprintf(text1,"`!-- `2You hit `0%s`h`( `2for `4%s `2damage!\n",oth.name,l2as((long)my_damage));
    printcolor(text1);
    foe_hits-=my_damage;
    if(foe_hits<=0) {
     sprintf(text1,"```9-- ```7YOU HAVE KILLED `!%s`h`(!!!\n",oth.name);
     printcolor(text1);
     if(fight_room==10) {
      if(foe_weapon<0) foe_weapon=0;
      if(foe_weapon>12) foe_weapon=12;
      won_gold=getlongvalue(goldfromeach(foe_weapon),0.7f,1.0f);
      won_exp=getlongvalue(expfromeach(foe_weapon),0.7f,1.0f);
      if(hasitem(3)) won_gold*=2L;
      sprintf(text1,"`9-- `7You find `$%s `7crazy bucks as the shadow vanishes!\n",l2as(won_gold));
      printcolor(text1);
      sprintf(text1,"`9-- `6You gain `$%s `6experience points for defeating it!\n\n",l2as(won_exp));
      printcolor(text1);
      lun.gold+=won_gold;
      lun.exp+=won_exp;
      lun.room=2;
      memsave();
      pressenter();
      return 1;
     }
     if(fight_room==14) {
      int changed;
      changed=0;
      won_gold=oth.gold/2L;
      stolen_bank=oth.bank/10L;
      stolen_exp=oth.exp/10L;
      if(won_gold>0L) {
       sprintf(text1,"`9-- `$You find`6 %s `$Crazy Bucks clutched in the victim's hand.\n",l2as(won_gold));
       printcolor(text1);
      }
      stash_event=getrandom(1,4);
      if(stash_event==1 && stolen_bank>0L) {
       sprintf(text1,"`9-- `0You steal`6 %s `0Crazy Bucks from the victims stash!\n",l2as(stolen_bank));
       printcolor(text1);
       oth.bank-=stolen_bank;
       lun.gold+=stolen_bank;
      }
      sprintf(text1,"`9-- `$You gain `6%s `$experience points for defeating %s`h`(!",l2as(stolen_exp),oth.name);
      printcolor(text1);
      lun.gold+=won_gold;
      oth.gold-=won_gold;
      lun.exp+=stolen_exp;
      oth.exp-=stolen_exp;
      lun.kills++;
      oth.hits=0;
      flag=0; if(flag) {}
      fseek(today_file,0L,2);
      fprintf(today_file,"`!%s`h`( `3killed `!%s`h`( `3in a player fight!\n",lun.name,oth.name);
      if(stash_event==1 && stolen_bank>0L) fprintf(today_file,"`@%s `3crazy bucks were stolen from the stash!\n",l2as(stolen_bank));
      foe_new_level=findthelevel(oth.exp);
      if(foe_new_level<oth.level) {
       fprintf(today_file,"`#%s `3was knocked DOWN to level `!%s!\n",oth.name,l2as((long)foe_new_level));
       oth.level=foe_new_level;
       changed=1;
      }
      sprintf(text1,"`!%s`h`( `9Broke into your room and attacked you!!!",lun.name);
      writemail(lun.id,oth.id,text1,4);
      sprintf(text1,"`9You have been killed by `!%s`h`(!!",lun.name);
      writemail(lun.id,oth.id,text1,4);
      if(won_gold>0L) {
       sprintf(text1,"`9You lost `$%s `9Crazy Bucks when you died!",l2as(won_gold));
       writemail(lun.id,oth.id,text1,4);
      }
      sprintf(text1,"`9You lost `$%s `9Experience points in this battle!",l2as(stolen_exp));
      writemail(lun.id,oth.id,text1,4);
      if(stash_event==1 && stolen_bank>0L) {
       sprintf(text1,"`$%s `9Crazy Bucks were stolen from your stash!!!",l2as(stolen_bank));
       writemail(lun.id,oth.id,text1,4);
      }
      if(changed) {
       sprintf("`9You have been knocked `!DOWN `9to level `$%s`9!",l2as((long)foe_new_level));
       writemail(lun.id,oth.id,text1,4);
      }
      memsave();
      savegame(1);
      strcpy(text1,randomline("lun5data\\lundeath.txt"));
      strcpy(text3,setstring(text1,oth.name,lun.name));
      fprintf(today_file,text3);
      fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
      prf("\n\n\n");
      pressenter();
      lun.room=3;
      memsave();
      return 1;
     }
    }
   }
  }
  if(foe_hits>0) {
   if(special) {
    sprintf(text1,"`7\376\376\376 `3%s`h`( `9USES `$ANTIMATTER `9AGAINST YOU!\n",oth.name);
    printcolor(text1);
    oth.items[12]=' ';
    memsave();
    savegame(1);
   }
   if(foe_damage<=0) {
    sprintf(text1,"`!-- `0%s`h`( `2misses you completely!\n",oth.name);
    printcolor(text1);
   }
   if(foe_damage>0) {
    sprintf(text1,"`@-- `0%s`h`( `2hits you for `4%s `2damage!\n",oth.name,l2as((long)foe_damage));
    printcolor(text1);
    lun.hits-=foe_damage;
    if(lun.hits<1) lun.hits=0;
    if(lun.hits==0) {
     sprintf(text1,"```9-- ```$You have been killed by `0%s`h`(!\n\n",oth.name);
     printcolor(text1);
     if(fight_room==10) {
      fseek(today_file,0L,2);
      fprintf(today_file,"`!%s`h`( `3was killed by `!%s`h`(!\n",lun.name,oth.name);
     }
     won_gold=lun.gold/2L;
     won_exp=lun.exp/10L;
     lun.gold-=won_gold;
     if(lun.gold<0L) lun.gold=0L;
     if(fight_room==14) oth.gold+=won_gold;
     lun.exp-=won_exp;
     if(lun.exp<0L) lun.exp=0L;
     foe_new_level=lun.level;
     my_new_level=findthelevel(lun.exp);
     if(my_new_level<=lun.level) {
      lun.level=my_new_level;
      saveonlinestat(2);
     }
     if(fight_room==14) {
      oth.exp+=won_exp;
      oth.kills++;
      oth.hits=getmaxhits(oth.level);
      lun.hits=0;
      fseek(today_file,0L,2);
      fprintf(today_file,"`!%s`h`( `3killed `!%s`h`( `3in self-defense!\n",oth.name,lun.name);
      sprintf(text1,"`!%s`h`( `9Broke into your room and attacked you!!!",lun.name);
      writemail(lun.id,oth.id,text1,4);
      sprintf(text1,"`9You have killed `!%s`h`( `9in SELF DEFENSE!!!",lun.name);
      writemail(lun.id,oth.id,text1,4);
      if(won_gold>0L) {
       sprintf(text1,"`9You took `$%s `9Crazy Bucks from the dead corpse of `!%s`9.",l2as(won_gold),lun.name);
       writemail(lun.id,oth.id,text1,4);
      }
      sprintf(text1,"`9You gained `$%s `9Experience points for the battle!",l2as(won_exp));
      writemail(lun.id,oth.id,text1,4);
      memsave();
      savegame(1);
     }
     if(lun.level<foe_new_level) {
      fseek(today_file,0L,2);
      sprintf(text1,"`!%s `3was knocked DOWN to level `!%s!\n",lun.name,l2as((long)lun.level));
      fprintf(today_file,text1);
     }
     strcpy(text1,randomline("lun5data\\lundeath.txt"));
     strcpy(text3,setstring(text1,lun.name,oth.name));
     fprintf(today_file,text3);
     fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
     flag=0; if(flag) {}
     memsave();
     return -1;
    }
   }
  }
  if(flag && rounds>=15) {
   strcpy(text1,colorcode(oth.name,0));
   prfmsg(58,text1,text1,text1);
   flag=0;
  }
#ifdef GCWINNT
  if(!flag) break;
 }
oth.weapon=foe_weapon;
#else
 } while(flag);
 oth.weapon=foe_weapon;
#endif
 oth.armor=foe_armor;
 oth.level=foe_level;
 oth.hits=foe_hits;
 memsave();
 return 0;
}

#ifdef GCWINNT
/* Save the patient when the connection drops.
 * Original address: 0x0040C909.
 */
#else
/* Save the patient when the connection drops.
 * Original address: 0002:B7F2.
 */
#endif
void lunatix_huprou(void)
{
 if(usrptr->state==lunatix_state) {memload();exitgame();}
}

#ifdef GCWINNT
/* Find the level earned by this much experience.
 * Original address: 0x0040C926.
 */
#else
/* Find the level earned by this much experience.
 * Original address: 0002:B818.
 */
#endif
short findthelevel(long value)
{
    short result = 1;
    short n;
    for (n = 1; n < 12; n++) {
        if (uptonext(n) <= value) result = n + 1;
    }
    return result;
}

#ifdef GCWINNT
/* Copy a game file using the shared file buffer.
 * Original address: 0x0040C956.
 */
#else
/* Copy a game file using the shared file buffer.
 * Original address: 0002:B852.
 */
#endif
void syscopy(char *from,char *to)
{
 FILE *input;
 FILE *out;
 unsigned char ch;
#ifdef GCWINNT
 if((input=fopen(from,"rb"))!=0) {
  if((out=fopen(to,"wb"))==0) {
   sprintf(color_buf,"File %s could not be opened as destination for %s!",to,from);
   catastro(color_buf);
  }
  while(!(feof(input))) {
   ch=fgetc(input);
   if(!(feof(input))) fputc(ch,out);
  }
  fclose(input);
  fclose(out);
#else
 if((input=fopen(from,"rb"))==0) return;
 if((out=fopen(to,"wb"))==0) {
  sprintf(color_buf,"File %s could not be opened as destination for %s!",to,from);
  catastro(color_buf);
#endif
 }
#ifndef GCWINNT
 while(!(feof(input))) {
  ch=fgetc(input);
  if(!(feof(input))) fputc(ch,out);
 }
 fclose(input);
 fclose(out);
#endif
}

#ifdef GCWINNT
/* Fill in the patient and hospital names in a message.
 * Original address: 0x0040C9E2.
 */
#else
/* Fill in the patient and hospital names in a message.
 * Original address: 0002:B925.
 */
#endif
char * setstring(char *s,char *a,char *b)
{
 char ch[2];
 ch[1]=0;
 *color_buf=0;
 while(*s) {
  ch[0]=*s;
  if(strlen(color_buf)>240) return color_buf;
  if(ch[0]=='*') {
   s++;
   if(*s=='1') strcat(color_buf,a);
   if(*s=='2') strcat(color_buf,b);
  } else strcat(color_buf,ch);
  s++;
 }
 return color_buf;
}

#ifdef GCWINNT
/* Set the host's input limit for the next answer.
 * Original address: 0x0040CA70.
 */
#else
/* Set the host's input limit for the next answer.
 * Original address: 0002:B9C5.
 */
#endif
void setinputlen(int n) { int result; result=btumil(usrnum,n); btuxnf(usrnum,0,19); if(result) { } }

#ifdef GCWINNT
/* Continue the hospital's purchases, questions and special encounters.
 * Original address: 0x0040CAA0.
 */
#else
/* Continue the hospital's purchases, questions and special encounters.
 * Original address: 0002:BA06.
 */
#endif
int special(void)
{
#ifdef GCWINNT
    int i, j;
#else
    int i;
#endif
    long amount;
    memload();
    if (usrptr->substt == 0x40) {
        begngame();
        return 1;
    }
    if (usrptr->substt == 0x4f) {
        usrptr->substt = 20;
        displayroom(lun.room);
        outprf(usrnum);
        return 1;
    }
    if (usrptr->substt == 0x50) {
        prf("\033[2J");
        listonline();
        prf("\n");
        pressenter();
        outprf(usrnum);
        usrptr->substt = 0x4f;
    }
    if (usrptr->substt == 0x28) {
        rstrin();
        amount = atol(input);
        if (amount == 1L) amount = lun.gold;
        if (amount < 0L) amount = 0L;
        if (amount > lun.gold) amount = lun.gold;
        if (amount == 0L) {
            special_reset:
            setinputlen(128);
            setcolor(9, 0);
            showroomprompt(lun.room);
            usrptr->substt = 20;
            outprf(usrnum);
            return 1;
        }
        prfmsg(0x29, l2as(amount));
        lun.amount = amount;
        memsave();
        outprf(usrnum);
        usrptr->substt = 0x29;
        return 1;
    }
    if (usrptr->substt == 0x29) {
        unsigned char c;
        c = getyesno();
        if (c != 'Y') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        lun.bank += lun.amount;
        lun.gold -= lun.amount;
        memsave();
        prfmsg(0x2b, l2as(lun.amount));
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x2a) {
        rstrin();
        amount = atol(input);
        if (amount == 1L) amount = lun.bank;
        if (amount < 0L) amount = 0L;
        if (amount > lun.bank) amount = lun.bank;
        if (amount == 0L) {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        prfmsg(0x2a, l2as(amount));
        lun.amount = amount;
        memsave();
        outprf(usrnum);
        usrptr->substt = 0x2b;
        return 1;
    }
    if (usrptr->substt == 0x2b) {
        unsigned char c;
        c = getyesno();
        if (c != 'Y') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        lun.bank -= lun.amount;
        lun.gold += lun.amount;
        memsave();
        prfmsg(0x2c, l2as(lun.amount));
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x2c) {
        rstrin();
        amount = atol(input);
        if (amount <= 0L) amount = 0L;
        if (amount > lun.gold) {
            printcolor("`6You don't `$HAVE `6that much money on hand, you `@silly goober!!!\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if (amount == 0L) {
            prfmsg(0x1d);
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        sprintf(text1, "`@Your door guard's name: `6(<Enter> = `7%s`6)`$: ", lun.guard_name);
        printcolor(text1);
        lun.amount = amount;
        memsave();
        setinputlen(14);
        outprf(usrnum);
        usrptr->substt = 0x2d;
        return 1;
    }
    if (usrptr->substt == 0x2d) {
        setcolor(3, 0);
        rstrin();
        if (strlen(input) != 0) strncpy(lun.search, input, 15);
        else strcpy(lun.search, lun.guard_name);
        sprintf(text1, "`@Bribe `0%s `@for `0%s `@Crazy Bucks? `6(`$Y`6/`$N`6): `$", lun.search, l2as(lun.amount));
        setinputlen(1);
        printcolor(text1);
        outprf(usrnum);
        usrptr->substt = 0x2e;
        memsave();
        return 1;
    }
    if (usrptr->substt == 0x2e) {
        unsigned char c;
        c = getyesno();
        setinputlen(128);
        if (c != 'Y') {
            sprintf(text1, "`2You hear `0%s `2grumble as you change your mind. Oh well.\n", lun.search);
            printcolor(text1);
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        } else {
            lun.gold -= lun.amount;
            lun.guard_pay = lun.amount;
            strcpy(lun.guard_name, lun.search);
            sprintf(text1, "`@%s `@counts the money, smiles, and steps outside your door.\n", lun.guard_name);
            printcolor(text1);
            givestat(0x16);
            memsave();
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
    }
    if (usrptr->substt == 0x4b) {
        rstrin();
        if (strlen(input) < 3) {
            printcolor("`2You change your mind and write nothing...\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        strncpy(text3, input, 0x4e);
        if (lun.scan_mode == 1) {
            unsigned char c;
            i = 0;
            sprintf(text1, "`4\003\003\003\003\003\003 `#%s`h`( `@wrote you a `5ROMANTIC `@little note. `4\003\003\003\003\003\003", lun.name);
            writemail(lun.id, oth.id, text1, 4);
            sprintf(text1, "`^\"`3%s`^\"", text3);
            writemail(lun.id, oth.id, text1, 4);
            writemail(lun.id, oth.id, lun.name, 11);
            sprintf(text1, "`8(`^1`8)`7=`3You are happy   `8(`^2`8)`7=`3You ignore it: `$");
            writemail(lun.id, oth.id, text1, 5);
            c = lun.stats[17];
            lun.stats[17] = '0';
            if (c == '4' || c == '5') { c = '5'; i = 1; }
            if (c == '3') { c = '4'; i = 1; }
            if (c == '2') { c = '3'; i = 1; }
            if (c == '1') { c = '2'; i = 1; }
            if (c == ' ' || c == '0') { c = '1'; i = 1; }
            if (i != 0) lun.stats[17] = c;
        }
        if (lun.scan_mode == 2) {
            sprintf(text1, "`^\003\003\003\003\003\003 `#%s`h`( `@invites you up for a `5PASSIONATE `@evening! `^\003\003\003\003\003\003", lun.name);
            writemail(lun.id, oth.id, text1, 4);
            sprintf(text1, "`^\"`3%s`^\"", text3);
            writemail(lun.id, oth.id, text1, 4);
            writemail(lun.id, oth.id, lun.name, 11);
            sprintf(text1, "`8(`^1`8)`7=`3You accept   `8(`^2`8)`7=`3You decline: `$");
            writemail(lun.id, oth.id, text1, 6);
            lun.stats[17] = '0';
        }
        setinputlen(128);
        setcolor(9, 0);
        printcolor("\n`3Your note has now been posted!\n\n");
        removestat(16);
        pressenter();
        lun.room = 3;
        usrptr->substt = 0x15;
        memsave();
        outprf(usrnum);
        return 1;
    }
    if (usrptr->substt == 0x2f) {
        rstrin();
        if (strlen(input) < 3) {
            printcolor("`2Not feeling very `0talkative today, eh? Maybe the `0medicine is starting to `0work!\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        } else {
            fseek(today_file, 0L, 2);
            fprintf(today_file, "`$%s`h`( `2made the following statement to reporters today:\n", lun.name);
            fprintf(today_file, "%s\n%s\n", input, "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
            printcolor("\n`@The reporter jots down your statement and trots away to go print it.\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
    }
    if (usrptr->substt == 0x4c) {
        long xp;
        if (margc == 0) {
            strcpy(text1, prompt(0x4c));
            printcolor(text1);
            outprf(usrnum);
            return 1;
        }
        if (margc == 1) {
            if (lun.scan_result == 1) {
                lun.counter = 0L;
                if (sameas(margv[0], "1")) {
                    xp = expfromeach(lun.level) / 2L;
                    lun.exp += xp;
                    sprintf(text1, "`2---------------------------- `4\003 `2----------------------------");
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`0%s`( `2was happy to get your romantic note!", lun.name);
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`3You have gained `!*1 `3experience points!");
                    writemail(lun.id, lun.entry, text1, 7);
                    writemail(lun.id, lun.entry, "   ", 4);
                    sprintf(text1, "`6You have gained `$%s`6 experience points!\n\n", l2as(xp));
                    printcolor(text1);
                    outprf(usrnum);
                    memsave();
                    usrptr->substt = 0x19;
                    btuinj(usrnum, 0xf0);
                    return 1;
                }
                if (sameas(margv[0], "2")) {
                    sprintf(text1, "`2---------------------------- `8\003 `2----------------------------");
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`0%s`( `2totally ignored your romantic note! You were dissed!", lun.name);
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`3You have LOST `!*1 `3experience points!");
                    writemail(lun.id, lun.entry, text1, 8);
                    writemail(lun.id, lun.entry, "   ", 4);
                    sprintf(text1, "`6You have `$dissed `6the note. The sender will `$loose `6some experience. :)\n\n");
                    printcolor(text1);
                    outprf(usrnum);
                    usrptr->substt = 0x19;
                    btuinj(usrnum, 0xf0);
                    return 1;
                }
                printcolor("`9Uhm... no. You must answer with a `!1 `9or a `!2`9 please.\n");
                strcpy(text1, prompt(0x4c));
                printcolor(text1);
                outprf(usrnum);
                return 1;
            } else if (lun.scan_result == 2) {
                lun.counter = 0L;
                if (sameas(margv[0], "1")) {
                    xp = expfromeach(lun.level) * 2L;
                    lun.exp += xp;
                    sprintf(text1, "`^---------------------------- `4\003 `^----------------------------");
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`0%s`( `2was happy to get your invitation!", lun.name);
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`2You make some wild, passionate love, then go your separate ways.");
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`3You have gained `!*1 `3experience points!");
                    writemail(lun.id, lun.entry, text1, 9);
                    writemail(lun.id, lun.entry, "   ", 4);
                    strcpy(text1, colorcode(oth.search, 0));
                    prfmsg(0x47, text1, text1);
                    lun.counter += 7L;
                    sprintf(text1, "`6You have gained `$%s`6 experience points!\n\n", l2as(xp));
                    printcolor(text1);
                    fseek(today_file, 0L, 2);
                    fprintf(today_file, news_format, lun.name, oth.search);
                    fprintf(today_file, "\n%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                    outprf(usrnum);
                    memsave();
                    usrptr->substt = 0x19;
                    btuinj(usrnum, 0xf0);
                    return 1;
                }
                if (sameas(margv[0], "2")) {
                    sprintf(text1, "`2---------------------------- `8\003 `2----------------------------");
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`0%s`( `2does not WANT to go to your room. Sorry. Hahahahah.", lun.name);
                    writemail(lun.id, lun.entry, text1, 4);
                    sprintf(text1, "`3You have LOST `!*1 `3experience points!");
                    writemail(lun.id, lun.entry, text1, 10);
                    writemail(lun.id, lun.entry, "   ", 4);
                    sprintf(text1, "`6You have `$dissed `6the note. The sender will `$loose `6some experience. :)\n\n");
                    printcolor(text1);
                    fseek(today_file, 0L, 2);
                    sprintf(text1, "`7%s `3got `2COLD `0DISSED `3by `7%s `3today.", oth.search, lun.name);
                    fprintf(today_file, text1);
                    fprintf(today_file, "\n%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
                    outprf(usrnum);
                    usrptr->substt = 0x19;
                    btuinj(usrnum, 0xf0);
                    return 1;
                }
#ifdef GCWINNT
                printcolor("`9Uhm... no. You must answer with a `!1 `9or a `!2`9 please.\n");
                strcpy(text1, prompt(0x4c));
                printcolor(text1);
                outprf(usrnum);
                return 1;
#endif
            } else {
                usrptr->substt = 0x19;
                btuinj(usrnum, 0xf0);
                return 1;
            }
#ifdef GCWINNT
        } else {
            printcolor("`9Uhm... no. You must answer with a `!1 `9or a `!2`9 please.\n");
            strcpy(text1, prompt(0x4c));
            printcolor(text1);
            outprf(usrnum);
            return 1;
#endif
        }
#ifndef GCWINNT
        printcolor("`9Uhm... no. You must answer with a `!1 `9or a `!2`9 please.\n");
        strcpy(text1, prompt(0x4c));
        printcolor(text1);
        outprf(usrnum);
        return 1;
#endif
    }
    if (usrptr->substt == 0x39) {
        rstrin();
        saystuff(input, 0, -1);
        if (lun.return_step == 0x12) {
            setcolor(9, 0);
            prf(prompt(7));
            usrptr->substt = 0x12;
            outprf(usrnum);
            return 1;
        }
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x38) {
#ifdef GCWINNT
        int raw_length;
        int visible_length;
        i = 0;
        j = 0;
#else
        int width, raw_length, visible_length;
#endif
        rstrin();
        if (strlen(input) < 3) {
            printcolor("`4Not feeling very `@talkative `4I see... Maybe later then? Don't be shy!!!\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if ((work_file = fopen("cwdlwall.dat", "rt")) == 0) {
            sprintf(text1, "The file CWDLWALL.DAT could not be opened for input!");
            catastro(text1);
        }
        file_text = fgets(text1, 250, work_file);
        file_text = fgets(text1, 250, work_file);
        i = 0;
        do {
            file_text = fgets(text1, 250, work_file);
            strcpy(wall_lines[i], text1);
            i++;
        } while (i < 14);
        fclose(work_file);
        sprintf(text3, "`^...`!%s`h`(`6 %s\n", lun.name, lun.search);
        strcpy(wall_lines[14], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        strcpy(wall_lines[14], text3);
        strcpy(text1, input);
        raw_length = strlen(text1);
        visible_length = strlen(removecolor(text1));
#ifdef GCWINNT
        j = raw_length - visible_length + 75;
#else
        width = raw_length - visible_length + 75;
#endif
        sprintf(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        sprintf(line_buf, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
#ifdef GCWINNT
        line_buf = strncat(text3, input, j);
#else
        line_buf = strncat(text3, input, width);
#endif
        strcpy(text3, line_buf);
        if (lun.scan_result == 5) {
            sprintf(text3, "`!%s", ucase(text1));
        }
        strcpy(text1, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        sprintf(text1, "%s`7`h\n\0", text3); /* (sic) Explicit terminator preserves Borland string pooling. */
        strcpy(wall_lines[15], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        strcpy(wall_lines[15], text1);
        if ((work_file = fopen("cwdlwall.dat", "wt")) == 0) {
            sprintf(text1, "The file CWDLWALL.DAT could not be opened for output!");
            catastro(text1);
        }
        for (i = 0; i <= 15; i++) {
            fprintf(work_file, "%s", wall_lines[i]);
        }
        fclose(work_file);
        printcolor("`5Your comment has been duly noted. Thank you. Please Drive Thru.\n\n");
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x3f) {
        rstrin();
        usrptr->substt = 0x1d;
        findplayer(input);
        return 1;
    }
    if (usrptr->substt == 0x42) {
        rstrin();
        usrptr->substt = 0x1e;
        findplayer(input);
        return 1;
    }
    if (usrptr->substt == 0x30) {
        rstrin();
        usrptr->substt = 0x1c;
        findplayer(input);
        return 1;
    }
    if (usrptr->substt == 0x4a) {
        rstrin();
        usrptr->substt = 0x22;
        findplayer(input);
        return 1;
    }
    if (usrptr->substt == 0x52) {
        rstrin();
        usrptr->substt = 0x23;
        findplayer(input);
        return 1;
    }
    if (usrptr->substt == 0x31) {
        unsigned char c;
        if (margc == 1 && (sameas(margv[0], "Q") || sameas(margv[0], "QUIT"))) {
            printcolor("`4You have ``STOPPED ``the player name search...?\n");
            lun.scan_result = 0;
            usrptr->substt = (int)lun.amount;
            memsave();
            outprf(usrnum);
            btuinj(usrnum, 0xf0);
            return 1;
        }
        c = getyesno();
        if (c != 'Y') {
            if (c != 'N') {
#ifdef GCWINNT
                lun.scan_pos = lun.scan_pos - player_size;
#else
                lun.scan_pos -= player_size;
#endif
                if (lun.scan_pos < 0L) lun.scan_pos = 0L;
                memsave();
            }
            usrptr->substt = 0x1a;
            btuinj(usrnum, 0xf0);
            return 1;
        }
        lun.scan_result = 1;
        memsave();
        usrptr->substt = (int)lun.amount;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x32) {
        unsigned char c;
        if (margc == 0) {
            strcpy(text1, prompt(0x32));
            printcolor(text1);
            outprf(usrnum);
            return 1;
        }
        c = getyesno();
        if (c != 'Y' && c != 'N') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if (c == 'N') {
            prfmsg(12);
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        sprintf(text1, "`#Socrates pays you %s Crazy Bucks for the %s!\n", l2as(lun.amount), lun.search);
        lun.gold += lun.amount;
        lun.amount = 0L;
        lun.weapon = 0;
        printcolor(text1);
        memsave();
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x33) {
        unsigned char c;
        if (margc == 0) {
            strcpy(text1, prompt(0x33));
            printcolor(text1);
            outprf(usrnum);
            return 1;
        }
        c = getyesno();
        if (c != 'Y' && c != 'N') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if (c == 'N') {
            prfmsg(13);
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        sprintf(text1, "`#Napoleon pays you %s Crazy Bucks for the %s!\n", l2as(lun.amount), lun.search);
        lun.gold += lun.amount;
        lun.amount = 0L;
        lun.armor = 0;
        printcolor(text1);
        memsave();
        goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
    }
    if (usrptr->substt == 0x34) {
        unsigned char c;
        c = getyesno();
        if (c != 'Y' && c != 'N') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if (c == 'N') {
            prfmsg(0x1a);
            lun.room = 3;
            memsave();
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        lun.gold -= oth.guard_pay << 3;
        oth.guard_pay = 0L;
        memsave();
        savegame(1);
        usrptr->substt = 20;
        lun.room = 13;
        memsave();
        displayroom(lun.room);
        outprf(usrnum);
        memsave();
        return 1;
    }
    if (usrptr->substt == 0x35) {
        memload();
        clrmlt();
        printcolor("`3`h\033[A                                                                \n\033[A");
        if (margc == 1 && sameas(margv[0], "Q")) {
            usrptr->substt = lun.return_step;
            prf("\n");
            pressenter();
            outprf(usrnum);
            return 1;
        }
        outprf(usrnum);
        lun.counter = 0L;
        memsave();
        usrptr->substt = 0x18;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x36) {
        memload();
        clrmlt();
        printcolor("`3`h\033[A                                                                \n\033[A");
        if (margc == 1 && sameas(margv[0], "Q")) {
            oth.weapon = (int)lun.amount;
            oth.armor = lun.held_armor;
            oth.level = lun.held_level;
            oth.hits = lun.held_hits;
            strcpy(oth.name, lun.search);
            memsave();
            usrptr->substt = lun.return_step;
            prf("\n");
            pressenter();
            outprf(usrnum);
            return 1;
        }
        outprf(usrnum);
        lun.counter = 0L;
        memsave();
        usrptr->substt = 0x1a;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x51) {
        text_before();
        return 1;
    }
    if (usrptr->substt == 0x43) {
        memload();
        clrmlt();
        printcolor("`3`h\033[A                                                                         \n\033[A");
        outprf(usrnum);
        memsave();
        usrptr->substt = 0x1b;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x44) {
        memload();
        clrmlt();
        printcolor("`3`h\033[A                                                                         \n\033[A");
        memsave();
        if (margc == 1 && sameas(margv[0], "Q")) {
            printcolor("\n`9Script Halted: `#Please press <enter> to continue: ");
            usrptr->substt = lun.igm_return_step;
            lun.room = lun.saved_room;
            memsave();
            saveonlinestat(1);
            strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
            saveonlinestat(4);
            outprf(usrnum);
            clrmlt();
            btuinj(usrnum, 0xf0);
            return 1;
        }
        outprf(usrnum);
        usrptr->substt = 0x1b;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x41) {
        memload();
        clrmlt();
        printcolor("`3`h\033[A                                                                \n\033[A");
        outprf(usrnum);
        lun.counter = 0L;
        memsave();
        usrptr->substt = 0x19;
        btuinj(usrnum, 0xf0);
        return 1;
    }
    if (usrptr->substt == 0x37) {
        unsigned char c;
        c = getyesno();
        if (c != 'Y' && c != 'N') {
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        if (c == 'N') {
            printcolor("`@Bhwak Bwhak Bwhak!!! `!CHICKEN!!!!\n");
            goto special_reset; /* (sic) BCC shares this prompt/return tail; inlining changes emitted branches. */
        }
        lun.patient_fights--;
        lun.room = 14;
        usrptr->substt = 20;
        memsave();
        displayroom(lun.room);
        outprf(usrnum);
        return 1;
    }
    if (usrptr->substt == 0x45) return 0;
    if (usrptr->substt == 0x3a) {
#ifdef GCWINNT
        prfmsg(0x2e, version, 0x25, 0x25);
#else
        prfmsg(0x2e, game_version, 0x25, 0x25);
#endif
        outprf(usrnum);
        usrptr->substt = 0x3b;
        return 1;
    }
    if (usrptr->substt == 0x3b) {
        exitgame();
        return 0;
    }
    if (usrptr->substt == 0x4e) return 0;
    if (usrptr->substt == 0x3c) {
        unsigned char c;
        memload();
        c = getyesno();
        if (c != 'Y') {
            printcolor("\n`!Fine! `3the nurse yells. `!Cheapskate! keep your silly name!\n\n");
            usrptr->substt = 20;
            showmainprompt();
            return 1;
        }
        if (lun.gold < lun.counter) {
            printcolor("\n`!'You drooling, bumbling idiot!' `3says the nurse. `!'you don't even have\n");
            printcolor("enough Crazy Bucks to pay me! Get lost!\n\n");
            usrptr->substt = 20;
            showmainprompt();
            return 1;
        }
        printcolor("\n`@The nurse readies a note pad to make note of your new name.\n");
        printcolor("`#What name do you wish to use now? `$: ");
        setinputlen(20);
        usrptr->substt = 0x3d;
        outprf(usrnum);
        return 1;
    }
    if (usrptr->substt == 0x3d) {
        char new_name[21] = " ";
        char unused_buf[512];
        char raw_name[21] = " ";
#ifdef GCWINNT
        i = 0;
#endif
        setcolor(3, 0);
        unused_buf[0] = 0; /* (sic) Dead store preserves the original stack/code layout. */
        memload();
        rstrin();
        strncpy(raw_name, input, 20);
        strcpy(new_name, fixlen(raw_name));
        i = validatename(new_name);
        if (i == 1) printcolor("`!No... your name cannot contain any spaces!!!\n");
        if (i == 2) printcolor("`!No... your name must be at least 2 letters long!\n");
        if (i != 0) {
            printcolor("`2The nurse shrugs and recommends you keep your current name.\n");
            setinputlen(128);
            usrptr->substt = 20;
            showmainprompt();
            return 1;
        }
        strncpy(lun.entry, new_name, 20);
        if (strchr(lun.entry, '%') != 0) {
            strcpy(raw_name, replace(lun.entry, '%', '^'));
            strcpy(lun.entry, raw_name);
        }
        memsave();
        usrptr->substt = 0x3e;
        lun.counter = 0x3dL;
        memsave();
        loadplayer(lun.entry, 5);
        return 1;
    }
    if (usrptr->substt == 0x3e) {
        unsigned char c;
        memload();
        c = getyesno();
        if (c != 'Y') {
            printcolor("`!Fine! Keep your silly name then! See if I care!!!\n");
#ifdef GCWINNT
            usrptr->substt = 20;
            setinputlen(128);
            showmainprompt();
            return 1;
#endif
        } else {
            strcpy(lun.name, lun.entry);
            saveonlinestat(3);
            printcolor("`3The nurse has changed your name on the patient rosters.\n");
            lun.gold -= lun.counter;
            if (lun.gold < 0L) lun.gold = 0L;
            memsave();
            savegame(0);
        }
        usrptr->substt = 20;
        setinputlen(128);
        showmainprompt();
        return 1;
    }
    if (usrptr->substt == 0x53) {
        long val;
        if (margc == 0) {
            printcolor("`6You must type a value to transfer, or `20 `6to abort!\n");
            printcolor(prompt(0x53));
            outprf(usrnum);
            memsave();
            return 1;
        }
        if (sameas(margv[0], "0") || sameas(margv[0], "X")) {
            strcpy(text1, colorcode(lun.guard_name, 0));
            prfmsg(0x53, text1, text1);
            prf("\n");
            pressenter();
            lun.room = 1;
            outprf(usrnum);
            usrptr->substt = 0x15;
            memsave();
            return 1;
        }
            val = atol(margv[0]);
            if (val < 1L || val > lun.amount) {
                printcolor("`2You tell ");
                printcolor(lun.guard_name);
                printcolor("`2 to wait a second while you READ THE PROMPT again.\n");
                printcolor(prompt(0x53));
                outprf(usrnum);
                memsave();
                return 1;
            }
            if (val > lun.gold) {
                printcolor("`2You don't have enough `$Crazy Bucks `2on hand to transfer that much.\n");
                printcolor("`2You are only carrying `0");
                printcolor(l2as(lun.gold));
                printcolor("`2 Crazy Bucks at the moment. Try again.\n");
                printcolor(prompt(0x53));
                outprf(usrnum);
                memsave();
                return 1;
            }
                lun.counter = val;
                memsave();
                printcolor(prompt(0x54));
                outprf(usrnum);
                usrptr->substt = 0x54;
                return 1;


    }
    if (usrptr->substt == 0x46) {
        long val;
        if (margc == 0) {
            printcolor("`6You must type a value to borrow, or `20 `6to exit!\n");
            printcolor(prompt(0x46));
            outprf(usrnum);
            memsave();
            return 1;
        }
        if (sameas(margv[0], "0") || sameas(margv[0], "X")) {
            prfmsg(0x3b);
            prf("\n");
            pressenter();
            lun.room = 4;
            outprf(usrnum);
            usrptr->substt = 0x15;
            memsave();
            return 1;
        }
            val = atol(margv[0]);
            if (val < 1L || val > lun.amount) {
                printcolor("`9Ghengis Khan growls at you... reminding you to PAY ATTENTION!\n");
                printcolor(prompt(0x46));
                outprf(usrnum);
                memsave();
                return 1;
            }
            lun.counter = (long)(val * 1.5);
            lun.amount = val;
            memsave();
            prfmsg(0x3c);
            printcolor(prompt(0x47));
            outprf(usrnum);
            usrptr->substt = 0x47;
            return 1;

    }
    if (usrptr->substt == 0x54) {
        unsigned char c;
        memload();
        if (margc == 0) {
            printcolor(prompt(0x54));
            outprf(usrnum);
            return 1;
        }
        c = getyesno();
        if (c != 'Y') {
            strcpy(text1, colorcode(lun.guard_name, 0));
            prfmsg(0x53, text1, text1);
            usrptr->substt = 0x15;
            setinputlen(128);
            prf("\n");
            pressenter();
            outprf(usrnum);
            return 1;
        }
            user_online = instat(oth.userid, lunatix_state);
            if (user_online != 0) {
                sprintf(text1, "\n`3%s`h`( `9is currently `3awake`9. Sorry, wait until later.\n\n", oth.name);
                printcolor(text1);
                usrptr->substt = 0x15;
                setinputlen(128);
                pressenter();
                outprf(usrnum);
                return 1;
            }

        lun.gold -= lun.counter;
        oth.gold += lun.counter;
        if (oth.gold >= 500000000L) oth.gold = 500000000L;
        sprintf(text1, "`6``>>`^`` %s`(`h `!transferred `$%s `!Crazy Bucks to you.", lun.name, l2as(lun.counter));
        writemail(lun.id, oth.id, text1, 4);
        writemail(lun.id, oth.id, "   `3You are now holding the extra money in your hand!", 4);
        writemail(lun.id, oth.id, "  ", 4);
        strcpy(text1, colorcode(lun.guard_name, 0));
        strcpy(text2, l2as(lun.counter));
        strcpy(text3, colorcode(oth.name, 0));
        prfmsg(0x54, text1, text2, text3);
        removestat(0x16);
        prf("\n");
        lun.room = 1;
        pressenter();
        memsave();
        savegame(0);
        savegame(1);
        outprf(usrnum);
        setinputlen(128);
        usrptr->substt = 0x15;
        return 1;
    }
    if (usrptr->substt == 0x47) {
        unsigned char c;
        memload();
        if (margc == 0) {
            printcolor(prompt(0x47));
            outprf(usrnum);
            return 1;
        }
        c = getyesno();
        if (c != 'Y') {
            printcolor("`!Not trying to pressure you... `3Ghengis snickers.\n");
            usrptr->substt = 0x15;
            setinputlen(128);
            prf("\n");
            pressenter();
            outprf(usrnum);
            return 1;
        }
        if (registered > 0 && strlen(reg_sysop) > 4 && strlen(reg_bbs) > 4) {
            lun.loan = lun.counter;
            lun.stats[14] = '3';
            lun.gold += lun.amount;
            strcpy(text1, l2as(lun.amount));
            strcpy(text2, l2as(lun.counter));
            prfmsg(0x3d, text1, text2);
            prf("\n");
            lun.room = 4;
            pressenter();
            memsave();
            savegame(0);
            outprf(usrnum);
            setinputlen(128);
            usrptr->substt = 0x15;
            return 1;
        }
        printcolor("\n`%STOP THE PRESSES!!!!\n\n");
#ifdef GCWINNT
        sprintf(text1, "`2This copy of Lunatix %s is currently an `4Unregistered`2 Demo.\n", version);
#else
        sprintf(text1, "`2This copy of Lunatix %s is currently an `4Unregistered`2 Demo.\n", game_version);
#endif
        printcolor(text1);
        printcolor("\n`6Ghengis Khan merely laughs at you and stuffs his money back into his pocket.");
        printcolor("\n`6You can't take out a loan in the `4DEMO `6version of Lunatix. Sorry.\n\n\n");
        pressenter();
        outprf(usrnum);
        setinputlen(128);
        usrptr->substt = 0x15;
        return 1;
    }
    if (usrptr->substt == 0x4d) {
        unsigned char c;
        memload();
        if (margc == 0) {
            printcolor(prompt(0x4d));
            outprf(usrnum);
            return 1;
        }
        c = getyesno();
        if (c != 'Y') {
            printcolor("`!Nice decision... why take the easy way out???\n");
            printcolor("`3Stick it out like everybody else and have FUN!\n\n");
            showmainprompt();
            usrptr->substt = 20;
            return 1;
        }
        lun.idle_days = 0xfc;
        lun.hits = 0;
        fseek(today_file, 0L, 2);
        strcpy(text2, lun.name);
        fprintf(today_file, "`0!!!`2!! `2%s`h`7`( was found `^DEAD `7today. Dr. Hammer stated there\n", text2);
        fprintf(today_file, "`7will be `^NO `7funeral to mourn one less `^Lunatic`7. Such is life. And Death.\n");
        fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
        memsave();
        savegame(0);
        prfmsg(0x4a);
        prf("\n");
        pressenter();
        outprf(usrnum);
        usrptr->substt = 0x3b;
        return 1;
    }
    if (usrptr->substt == 0x48) {
        if (margc == 0) {
            printcolor("\n`@Current change operation ABORTED.... \n\n");
            pressenter();
            outprf(usrnum);
            usrptr->substt = 0x15;
            return 1;
        }
        changeplayer();
        return 1;
    }
    if (usrptr->substt == 0x49) {
        if (margc == 0) {
            printcolor("\n`@Current change operation ABORTED.... \n\n");
            pressenter();
            outprf(usrnum);
            usrptr->substt = 0x15;
            return 1;
        }
        changecnf();
        return 1;
    }
    return 1;
}

