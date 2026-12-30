#include "lunatix.h"

#ifdef GCWINNT
/* Show the patient's equipment, money and condition.
 * Original address: 0x0040F350.
 */
#else
/* Show the patient's equipment, money and condition.
 * Original address: 0003:0000.
 */
#endif
void viewstats(void)
{
 char weapon[32];
 char armor[32];
 char level_text[14],gold_text[14],bank_text[14],hits_text[14],max_hits_text[14],exp_text[14],shadow_fights_text[14],patient_fights_text[14];
 char location[26];
 char name[1048];
 char other[1048];
 char weapon_desc[80],armor_desc[80],free_life_text[80],advantage_text[80];
 strcpy(weapon,getwepname(lun.weapon));
 strcpy(armor,getdefname(lun.armor));
 strcpy(weapon_desc,getwepuse(lun.weapon));
 strcpy(armor_desc,getdefuse(lun.armor));
 strcpy(level_text,l2as((long)lun.level));
 strcpy(gold_text,l2as(lun.gold));
 strcpy(bank_text,l2as(lun.bank));
 strcpy(hits_text,l2as((long)lun.hits));
 strcpy(max_hits_text,l2as((long)getmaxhits(lun.level)));
 strcpy(exp_text,l2as(lun.exp));
 strcpy(shadow_fights_text,l2as((long)lun.shadow_fights));
 strcpy(patient_fights_text,l2as((long)lun.patient_fights));
 strcpy(location,getclassname(lun.illness));
 strcpy(name,colorcode(lun.name,0));
 strcpy(other,colorcode(lun.guard_name,0));
 strcpy(free_life_text,"Nothing");
 strcpy(advantage_text,"Nothing");
 if(lun.guard_pay==0)strcpy(other,"Don't have one!");
 if(hasstat(10))strcpy(free_life_text,"You have a FREE LIFE to use!");
 if(hasstat(4))strcpy(advantage_text,"You have an UNFAIR ADVANTAGE to use!");
 prfmsg(28,name,level_text,gold_text,bank_text,hits_text,max_hits_text,exp_text,shadow_fights_text,patient_fights_text,other,location,weapon,weapon_desc,armor,armor_desc,free_life_text,advantage_text);
 pressenter();
 outprf(usrnum);
}

#ifdef GCWINNT
/* Show the patient editor's current page.
 * Original address: 0x0040F615.
 */
#else
/* Show the patient editor's current page.
 * Original address: 0003:031C.
 */
#endif
void viewedit(void)
{
 char weapon_text[6],armor_text[6],level_text[3],shadow_fights_text[3],patient_fights_text[2],idle_days_text[6],illness_text[6];
 unsigned char loan_days,igm_trips_used;
 char name_text[100],gold_text[12],bank_text[12],hits_text[12],exp_text[12],kills_text[12],guard_name_text[60],guard_pay_text[12],notches_text[12];
 char can_escape[16],can_act_crazy[16],has_advantage[16],can_flirt_nurse[16],can_prank[16],can_use_map[16],has_free_life[16],can_make_potion[16];
 char loan_text[12],hammer_wins_text[12],escapes_text[12];
 char can_post_note[16],can_transfer[16];
 strcpy(name_text,colorcode(oth.name,0));
 strcpy(gold_text,l2as(oth.gold));
 strcpy(bank_text,l2as(oth.bank));
 strcpy(weapon_text,l2as((long)oth.weapon));
 strcpy(armor_text,l2as((long)oth.armor));
 strcpy(hits_text,l2as((long)oth.hits));
 strcpy(exp_text,l2as(oth.exp));
 strcpy(level_text,l2as((long)oth.level));
 strcpy(shadow_fights_text,l2as((long)oth.shadow_fights));
 strcpy(patient_fights_text,l2as((long)oth.patient_fights));
 strcpy(kills_text,l2as((long)oth.kills));
 strcpy(guard_name_text,colorcode(oth.guard_name,0));
 strcpy(guard_pay_text,l2as(oth.guard_pay));
 strcpy(idle_days_text,l2as((long)oth.idle_days));
 strcpy(notches_text,l2as((long)oth.notches));
 strcpy(illness_text,"ERROR");
 if(oth.illness==1) strcpy(illness_text,"Hom M");
 if(oth.illness==2) strcpy(illness_text,"Man D");
 if(oth.illness==3) strcpy(illness_text,"Par S");
 strcpy(can_escape,colorcode("`4NO",0));
 strcpy(can_act_crazy,can_escape);strcpy(has_advantage,can_escape);strcpy(can_flirt_nurse,can_escape);strcpy(can_prank,can_escape);
 strcpy(can_use_map,can_escape);strcpy(has_free_life,can_escape);strcpy(can_make_potion,can_escape);strcpy(can_post_note,can_escape);strcpy(can_transfer,can_escape);
 if(oth.stats[1]=='*') strcpy(can_escape,"YES");
 if(oth.stats[3]=='*') strcpy(can_act_crazy,"YES");
 if(oth.stats[4]=='*') strcpy(has_advantage,"YES");
 if(oth.stats[5]=='*') strcpy(can_flirt_nurse,"YES");
 if(oth.stats[6]=='*') strcpy(can_prank,"YES");
 if(oth.stats[8]=='*') strcpy(can_use_map,"YES");
 if(oth.stats[10]=='*') strcpy(has_free_life,"YES");
 if(oth.stats[11]=='*') strcpy(can_make_potion,"YES");
 if(oth.stats[16]=='*') strcpy(can_post_note,"YES");
 if(oth.stats[22]=='*') strcpy(can_transfer,"YES");
 loan_days=oth.stats[14];
 if(loan_days<'0') loan_days='0';
 if(loan_days>'3') loan_days='3';
 igm_trips_used=oth.stats[15];
 if(igm_trips_used<'0') igm_trips_used='0';
 if(igm_trips_used>'5') igm_trips_used='5';
 strcpy(loan_text,l2as(oth.loan));
 strcpy(hammer_wins_text,l2as((long)oth.hammer_wins));
 strcpy(escapes_text,l2as((long)oth.escapes));
 setmbk(main_msgs);
 prfmsg(66,oth.userid,oth.name,oth.room_shape,oth.room_color,oth.ceiling_thing,oth.room_adjective,oth.pictured_person,
  gold_text,bank_text,oth.sex,oth.flags,weapon_text,armor_text,hits_text,exp_text,level_text,shadow_fights_text,patient_fights_text,kills_text,guard_name_text,guard_pay_text,idle_days_text,notches_text,illness_text,
  can_escape,can_act_crazy,has_advantage,can_flirt_nurse,can_prank,can_use_map,has_free_life,can_make_potion,loan_days,igm_trips_used,loan_text,hammer_wins_text,escapes_text,can_post_note,can_transfer);
 rstmbk();
}

#ifdef GCWINNT
/* Translate the game's backtick colors for the terminal.
 * Original address: 0x0040FBB9.
 */
#else
/* Translate the game's backtick colors for the terminal.
 * Original address: 0003:0979.
 */
#endif
char * colorcode(char *text,int allow_same)
{
 unsigned char ch[2];
 int changed=0,blink_on=0,fg=0,bg=0,blink=0;
 int rnd;
 ch[1]=0;
 color_buf[0]=0;
 while(*text) {
  ch[0]=*text;
  if(ch[0]!=color_key && ch[0]!='`') {
   strcat(color_buf,(char *)ch);
  } else {
   text++;
   switch((unsigned char)*text) {
    case '}': if(bg==0 && !allow_same) break; strcat(color_buf,makecolor(0,bg,blink)); fg=0; break;
    case '1': if(bg==1 && !allow_same) break; strcat(color_buf,makecolor(1,bg,blink)); fg=1; break;
    case '2': if(bg==2 && !allow_same) break; strcat(color_buf,makecolor(2,bg,blink)); fg=2; break;
    case '3': if(bg==3 && !allow_same) break; strcat(color_buf,makecolor(3,bg,blink)); fg=3; break;
    case '4': if(bg==4 && !allow_same) break; strcat(color_buf,makecolor(4,bg,blink)); fg=4; break;
    case '5': if(bg==5 && !allow_same) break; strcat(color_buf,makecolor(5,bg,blink)); fg=5; break;
    case '6': if(bg==6 && !allow_same) break; strcat(color_buf,makecolor(6,bg,blink)); fg=6; break;
    case '7': if(bg==7 && !allow_same) break; strcat(color_buf,makecolor(7,bg,blink)); fg=7; break;
    case '8': strcat(color_buf,makecolor(8,bg,blink)); fg=8; break;
    case '9': strcat(color_buf,makecolor(9,bg,blink)); fg=9; break;
    case '0': strcat(color_buf,makecolor(10,bg,blink)); fg=10; break;
    case '!': strcat(color_buf,makecolor(11,bg,blink)); fg=11; break;
    case '@': strcat(color_buf,makecolor(12,bg,blink)); fg=12; break;
    case '#': strcat(color_buf,makecolor(13,bg,blink)); fg=13; break;
    case '$': strcat(color_buf,makecolor(14,bg,blink)); fg=14; break;
    case '%': case '^': strcat(color_buf,makecolor(15,bg,blink)); fg=15; break;
    case '&': rnd=getrandom(1,15); strcat(color_buf,makecolor(rnd,bg,blink)); fg=rnd; break;
    case '\0': text--; break;
    case '(': strcat(color_buf,"\033[0m"); strcat(color_buf,makecolor(fg,bg,0)); blink=0; break;
    case '`':
     if(!blink_on) { strcat(color_buf,"\033[5m"); blink=5; }
     if(blink_on) { strcat(color_buf,"\033[0m"); strcat(color_buf,makecolor(fg,bg,0)); blink=0; }
     blink_on=!blink_on;
     changed=1;
     break;
    case 'a': case 'A': if(fg==1 && !allow_same) break; strcat(color_buf,makecolor(fg,1,blink)); changed=1; bg=1; break;
    case 'b': case 'B': if(fg==2 && !allow_same) break; strcat(color_buf,makecolor(fg,2,blink)); changed=1; bg=2; break;
    case 'c': case 'C': if(fg==3 && !allow_same) break; strcat(color_buf,makecolor(fg,3,blink)); changed=1; bg=3; break;
    case 'd': case 'D': if(fg==4 && !allow_same) break; strcat(color_buf,makecolor(fg,4,blink)); changed=1; bg=4; break;
    case 'e': case 'E': if(fg==5 && !allow_same) break; strcat(color_buf,makecolor(fg,5,blink)); changed=1; bg=5; break;
    case 'f': case 'F': if(fg==6 && !allow_same) break; strcat(color_buf,makecolor(fg,6,blink)); changed=1; bg=6; break;
    case 'g': case 'G': if(fg==7 && !allow_same) break; strcat(color_buf,makecolor(fg,7,blink)); changed=1; bg=7; break;
#ifdef GCWINNT
    case 'h': case 'H': if(fg==0 && !allow_same) break; strcat(color_buf,makecolor(fg,0,blink)); changed=1; bg=0; break;
#else
    case 'h': case 'H': if(fg!=0 || allow_same) { strcat(color_buf,makecolor(fg,0,blink)); changed=1; bg=0; } break;
#endif
    case 'i': case 'I': rnd=getrandom(0,7); strcat(color_buf,makecolor(fg,rnd,blink)); changed=1; bg=rnd; break;
   }
   if((unsigned char)*text==color_key && color_key!='`') {
    if(!blink_on) { strcat(color_buf,"\033[5m"); blink=5; }
    if(blink_on) { strcat(color_buf,"\033[0m"); strcat(color_buf,makecolor(fg,bg,0)); blink=0; }
    blink_on=!blink_on;
    changed=1;
   }
  }
  text++;
 }
 if(changed) strcat(color_buf,makecolor(3,0,0));
 return color_buf;
}

#ifdef GCWINNT
/* Work out the gold award for this opponent.
 * Original address: 0x004103F0.
 */
#else
/* Work out the gold award for this opponent.
 * Original address: 0003:12B8.
 */
#endif
long goldfromeach(int n)
{
    long result = 0;
    if (n == 1) result = 18L;
    if (n == 2) result = 120L;
    if (n == 3) result = 450L;
    if (n == 4) result = 975L;
    if (n == 5) result = 2100L;
    if (n == 6) result = 6100L;
    if (n == 7) result = 12100L;
    if (n == 8) result = 25100L;
    if (n == 9) result = 75100L;
    if (n == 10) result = 210000L;
    if (n == 11) result = 410000L;
    if (n == 12) result = 610000L;
    return result;
}

#ifdef GCWINNT
/* Work out the experience award for this level.
 * Original address: 0x00410474.
 */
#else
/* Work out the experience award for this level.
 * Original address: 0003:1389.
 */
#endif
long expfromeach(int level)
{
    long value = 0L;
    if (level == 1) value = 10L;
    if (level == 2) value = 75L;
    if (level == 3) value = 200L;
    if (level == 4) value = 425L;
    if (level == 5) value = 1000L;
    if (level == 6) value = 3500L;
    if (level == 7) value = 6200L;
    if (level == 8) value = 11500L;
    if (level == 9) value = 20000L;
    if (level == 10) value = 43000L;
    if (level == 11) value = 85000L;
    if (level == 12) value = 120000L;
    return value;
}

#ifdef GCWINNT
/* Find the minimum hit points for this monster level.
 * Original address: 0x004104F8.
 */
#else
/* Find the minimum hit points for this monster level.
 * Original address: 0003:145A.
 */
#endif
int monminhp(int n)
{
    int result = 0;
    if (n == 1) result = 9;
    if (n == 2) result = 15;
    if (n == 3) result = 50;
    if (n == 4) result = 150;
    if (n == 5) result = 260;
    if (n == 6) result = 400;
    if (n == 7) result = 600;
    if (n == 8) result = 850;
    if (n == 9) result = 1050;
    if (n == 10) result = 2000;
    if (n == 11) result = 3000;
    if (n == 12) result = 4500;
    return result;
}

#ifdef GCWINNT
/* Print the choices available in this room.
 * Original address: 0x0041057C.
 */
#else
/* Print the choices available in this room.
 * Original address: 0003:14C8.
 */
#endif
void showroomprompt(short mode)
{
    memload();
    setcolor(11, 0);
    if (hasstat(12)) printcolor("`%[`7[`8[`4 GHOST MODE `8]`7]`%]\n");
    if (mode == 6) {
        sprintf(text1, "`6Crazy Bucks on hand: `$%s`6 - Crazy Bucks stashed: `$%s\n",
            l2as(lun.gold),
            l2as(lun.bank));
        printcolor(text1);
    }
    if (mode == 2) {
        sprintf(text1, "`6You are strong enough to battle `$%s`6 more shadows today.\n",
            l2as(lun.shadow_fights));
        printcolor(text1);
    }
    if (mode == 7 || mode == 8) {
        sprintf(text1, "`6You have `$%s`6 Crazy Bucks to spend!\n",
            l2as(lun.gold));
        printcolor(text1);
    }
    if (mode == 10 || mode == 14) {
        sprintf(text1, "`7   %s `2has`7 %s `2Hit Points at level`7 %s.\n",
            oth.name,
            l2as(oth.hits),
            l2as(oth.level));
        printcolor(text1);
    }
    if (mode != 23) {
        unsigned char ch;
        ch = '#';
        if (hasstat(20)) printcolor("`7[`4BUSY`7] ");
        printcolor(lun.name);
        printcolor("`h`(");
        if (lun.hits <= getmaxhits(lun.level) * 0.25f)
            ch = '4';
        sprintf(text1, " `8- `5Hits: `%c%s `5of `#%s - ", ch,
            l2as(lun.hits),
            l2as(getmaxhits(lun.level)));
        printcolor(text1);
    }
    if (mode == 0) printcolor("`9(BXDYSVL?): `!");
    if (mode == 1) printcolor("`7(`@SLEDYWGCKHMTX?`7)`9: ");
    if (mode == 2) printcolor("`7(`0LMRV?`7)`9: ");
    if (mode == 3) printcolor("`7(`$RLBGESYAHP?`7)`9: ");
    if (mode == 4) printcolor("`7(`3ATGRSN?`7)`9: ");
    if (mode == 6) printcolor("`7(`#WDR?`7)`9: ");
    if (mode == 5 || mode == 9) printcolor("`7(`#BSR?`7)`9: ");
    if (mode == 7 || mode == 8) printcolor("`7(`0ABCDEFGHIJKLQ`7)`9: ");
    if (mode == 15 || mode == 19) printcolor("`7(`#CDBART?`7)`5: ");
    if (mode == 16 || mode == 20) printcolor("`7(`#SWKGTIQ`7)`5: ");
    if (mode == 10 || mode == 14) printcolor("`7(`!ADR`7)`9: ");
    if (mode == 12) printcolor("`7(`6123456Q`7)`2: ");
    if (mode == 13) printcolor("`7(`9APGRE?`7)`!: ");
    if (mode == 14) printcolor("`7(`#ADR`7)`5: ");
    if (mode == 17) printcolor("`7(`@123456789Q`7)`$: ");
    if (mode == 21) printcolor("`7(`@CX`7)`$: ");
    if (mode == 22) printcolor("`7(`!Binary #### or `%Q `!to Quit`7)`9: ");
    if (mode == 23) {
        setinputlen(76);
        printcolor("`$\376 `2");
    }
    if (mode >= 24 && mode <= 27) printcolor("`7(`9DO`7)`$: ");
    if (mode == 28) {
        if (!sameas(lun.entry, "CWD5IGMS.TXT")) {
            int n;
            char buf[256];
            strcpy(buf, "");
            for (n = 1; n <= igm.choices; n++) {
                sprintf(text1, "%d", n);
                strcat(buf, text1);
            }
            if (igm.choices == 0L) strcat(buf, igm.str[7]);
            sprintf(text1, "`7(`&%s`7)`&: ", buf);
            printcolor(text1);
        } else {
            if (elevator_igms == 0) printcolor("`7(`2R?`7)`$: ");
            if (elevator_igms != 0) {
                sprintf(text1, "`7(`01 `2to `0%d `2or `0R `2to quit`7)`3: ", elevator_igms);
                printcolor(text1);
            }
        }
    }
    if (mode == 29) printcolor("`7(`9TPR?`7)`7: ");
    if (mode == 30) printcolor("`7(`$#`6,`$SAVE`6,`$X`6,`$?`7)`9: ");
    if (mode == 31) printcolor("`7(`$#`6,`$SAVE`6,`$X`6,`$?`7)`9: ");
    if (mode == 32) printcolor("`7(`#SIQ?`7)`$: ");
}

#ifdef GCWINNT
/* Look up an inventory item's name.
 * Original address: 0x00410A58.
 */
#else
/* Look up an inventory item's name.
 * Original address: 0003:19E8.
 */
#endif
char * itemname(int item)
{
 char *name="                                                     ";
 strcpy(name,"Mysterious Void");
 if(item==0) strcpy(name,"Killer Sphere");
 if(item==1) strcpy(name,"CodeBreaker");
 if(item==2) strcpy(name,"Valentine");
 if(item==3) strcpy(name,"Crazy Statue");
 if(item==4) strcpy(name,"Red Herring");
 if(item==5) strcpy(name,"Cigarettes");
 if(item==6) strcpy(name,"Computer Disk");
 if(item==7) strcpy(name,"Inflatable Doll");
 if(item==8) strcpy(name,"Flashlight");
 if(item==9) strcpy(name,"Twizzlers");
 if(item==10) strcpy(name,"Elevator Pass");
 if(item==11) strcpy(name,"Underwear");
 if(item==12) strcpy(name,"Antimatter");
 if(item==13) strcpy(name,"Poison");
 if(item==14) strcpy(name,"Postage Stamp");
 if(item==15) strcpy(name,"Milk");
 if(item==16) strcpy(name,"Candy Bar");
 if(item==17) strcpy(name,"A Rope");
 if(item==18) strcpy(name,"Time Bomb");
 return name;
}

#ifdef GCWINNT
/* Handle the patient's mail choices.
 * Original address: 0x00410C11.
 */
#else
/* Handle the patient's mail choices.
 * Original address: 0003:1BE1.
 */
#endif
int processmail(void)
{
 int changed=0;
 long amount;
 if(!sameas(mail.second,lun.id)) lun.amount++;
 else {
  if(lun.amount>0L) {prf("\r");lun.amount=0L;}
  mail.is_read=1;
  lun.scan_start=0;
  lun.counter++;
  if(mail.value==1) {
   printcolor(mail.text); prf("\n"); changed=1;
  } else if(mail.value==2) {
   printcolor(mail.text); prf("\n"); changed=1;
  } else if(mail.value==3) {
   sprintf(text1,"`2......`0..... Signed: `$%s\n\n",mail.text);
   printcolor(text1);
   changed=1;
  } else if(mail.value==4) {
   printcolor(mail.text);
   prf("\n");
   changed=1;
  } else if(mail.value==5 || mail.value==6) {
   strncpy(text1,mail.text,78);
   strcpy(lun.search,absolute(text1));
   strcpy(lun.entry,mail.first);
   memsave();
   strcpy(text1,prompt(76));
   printcolor(text1);
   lun.scan_result=mail.value-4;
   changed=1;
  } else if(mail.value==7 || mail.value==8 || mail.value==9 || mail.value==10) {
   amount=0L;
   if(mail.value==7 || mail.value==8) amount=expfromeach(lun.level)/2L;
   if(mail.value==9 || mail.value==10) amount=expfromeach(lun.level)*2L;
   strcpy(text1,mail.text);
   strcpy(text3,setstring(text1,l2as(amount)," "));
   printcolor(text3);
   if(mail.value==7 || mail.value==9) lun.exp+=amount;
   if(mail.value==8 || mail.value==10) lun.exp-=amount;
   if(lun.exp<0L) lun.exp=0L;
   if(mail.value==9) lun.notches++;
   prf("\n"); changed=1;
#ifdef GCWINNT
  } else {
   if(mail.value==11) {strcpy(oth.search,mail.text);changed=1;}
   else if(mail.value==12) {strcpy(oth.entry,mail.text);changed=1;}
  }
#else
  } else if(mail.value==11) {
   strcpy(oth.search,mail.text);
   changed=1;
  } else if(mail.value==12) {
   strcpy(oth.entry,mail.text);
   changed=1;
  } else ;                 /* the empty else decides which copy of the shared tails BCC keeps */
#endif
 }
 memsave();
 if(changed) {
  fseek(mail_file,lun.scan_pos,0);
  fwrite(mail.first,118,1,mail_file);
 }
 return changed;
}

#ifdef GCWINNT
/* Look up the price of a weapon.
 * Original address: 0x00410F0C.
 */
#else
/* Look up the price of a weapon.
 * Original address: 0003:1FE2.
 */
#endif
long weaponcost(short n)
{
 long result = 0;
 if (n == 1) result = 50L;
 if (n == 2) result = 500L;
 if (n == 3) result = 4000L;
 if (n == 4) result = 11000L;
 if (n == 5) result = 30000L;
 if (n == 6) result = 100000L;
 if (n == 7) result = 200000L;
 if (n == 8) result = 400000L;
 if (n == 9) result = 800000L;
 if (n == 10) result = 3600000L;
 if (n == 11) result = 8000000L;
 if (n == 12) result = 20000000L;
 return result;
}

#ifdef GCWINNT
/* Pad the text to the requested display width.
 * Original address: 0x00410F9C.
 */
#else
/* Pad the text to the requested display width.
 * Original address: 0003:20B3.
 */
#endif
char * pad(char *text, short width)
{
    strncpy(line_buf, text, width);
    while (strlen(line_buf) < width)
        strcat(line_buf, " ");
    return line_buf;
}

#ifdef GCWINNT
/* Add leading spaces to reach the requested width.
 * Original address: 0x00410FE0.
 */
#else
/* Add leading spaces to reach the requested width.
 * Original address: 0003:212A.
 */
#endif
char * prefix(char *text, short width)
{
    strncpy(line_buf, text, width);
    while (strlen(line_buf) < width) {
        strcpy(color_buf, " ");
        strcat(color_buf, line_buf);
        strcpy(line_buf, color_buf);
    }
    strcat(line_buf, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    return line_buf;
}

#ifdef GCWINNT
/* Remove incomplete color codes from the end of text.
 * Original address: 0x00411052.
 */
#else
/* Remove incomplete color codes from the end of text.
 * Original address: 0003:220B.
 */
#endif
char * fixlen(char *text)
{
    char copy[256];
    int length;
    strcpy(copy, text);
#ifdef GCWINNT
    do {
#else
    for (;;) {
#endif
        length = strlen(copy);
#ifdef GCWINNT
        if (length && (copy[length - 1] == '`' || copy[length - 1] == color_key)) {
            copy[length - 1] = 0;
        } else break;
    } while (1);
#else
        if (!(length && (copy[length - 1] == '`' || copy[length - 1] == color_key))) break;
        copy[length - 1] = 0;
    }
#endif
    strcpy(line_buf, copy);
    return line_buf;
}

#ifdef GCWINNT
/* Record the escape and show the appropriate news.
 * Original address: 0x004110BF.
 */
#else
/* Record the escape and show the appropriate news.
 * Original address: 0003:229C.
 */
#endif
void escaped(int mode)
{
    fseek(today_file, 0L, 2);
    if (mode == 1) {
        strcpy(text3, setstring("`8            -----`7-----`%----- NEWS FLASH -----`7-----`8-----", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ After many weeks of trying, `!*1 `@escaped `@today!", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ Authorities state that *1 `@escaped by determining the pass", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ code to the back door.  Luckily, as a `%first`@ offense, *1", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ is being placed `@ into shock therapy for a few hours.  This problem", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ should be resolved very soon, since after shock therapy, it will be as", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ if *1 `@is starting all over again.  If escapes persist, *2", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ might be closed down.", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
    }
    if (mode == 2) {
        strcpy(text3, setstring("`8            -----`7-----`%----- NEWS FLASH -----`7-----`8-----", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ Authorities had hoped that shock therapy would curb *1's", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ desire to escape, but unfortunately, `!*1`@ managed a `%second", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ escape today.  Very discouraged about *1's `@lack of progress,", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ Dr. Hammer personally witnessed *1's `@second treatment of shock", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ therapy. After several hours, *1 `@was released... once again,", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ to start over so authorities can determine if any progress was made.", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ *1 `@will need to be on great behavior this time.", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
    }
    if (mode >= 3 && allow_winner != 0) {
        strcpy(text3, setstring("`8            -----`7-----`%----- NEWS FLASH -----`7-----`8-----", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ Today is a sad day indeed.  For the `%third`@ time, `!*1", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ has managed to escape from *2.  Federal authorities executed", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ a quick investigation today, and determined that Dr. Hammer has been", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ rather lax in his supervision of the affairs of *2.  In fact,", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ the facility has been out of control for some time now, and as a result,", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@ it is being closed down! *1 `@is to blame!", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`$ In other words, `%Game Over, `$Start Over!", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
    }
    if (mode >= 3 && allow_winner == 0) {
        strcpy(text3, setstring("`8            -----`7-----`%----- NEWS FLASH -----`7-----`8-----", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
        strcpy(text3, setstring("`@*1 `2Managed yet `#ANOTHER `@escape today!", lun.name, hospital_name));
        fprintf(today_file, "%s\n", text3);
    }
    fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
}

#ifdef GCWINNT
/* Show what the patient is carrying.
 * Original address: 0x0041169D.
 */
#else
/* Show what the patient is carrying.
 * Original address: 0003:2A96.
 */
#endif
void listitems(void)
{
 int found=0;
 int i;
 char separator[4];
 printcolor("\n`@Items in your inventory:");
 strcpy(separator," ");
 for(i=0;i<=18;i++) {
  if(hasitem(i)) {
   strcpy(text2,itemname(i));
   sprintf(text1,"`4%s`#%s",separator,text2);
   printcolor(text1);
   strcpy(separator,", ");
   found=1;
  }
 }
 if(hasstat(4)) {
  sprintf(text1,"`4%s`#Unfair Advantage",separator);
  printcolor(text1);
  strcpy(separator,", ");
  found=1;
 }
 if(hasstat(10)) {
  sprintf(text1,"`4%s`#Free Life",separator);
  printcolor(text1);
  strcpy(separator,", ");
  found=1;
 }
 if(lun.weapon>0) {
  strcpy(text2,getwepname(lun.weapon));
  sprintf(text1,"`4%s`#%s",separator,text2);
  printcolor(text1);
  strcpy(separator,", ");
  found=1;
 }
 if(lun.armor>0) {
  strcpy(text2,getdefname(lun.armor));
  sprintf(text1,"`4%s`#%s",separator,text2);
  printcolor(text1);
  strcpy(separator,", ");
  found=1;
 }
 if(found==0)printcolor("`5 Nothing`4.\r\r");
 if(found!=0)printcolor("`4.\r\r");
}

#ifdef GCWINNT
/* Turn the loan day digit into a readable due date.
 * Original address: 0x004118B3.
 */
#else
/* Turn the loan day digit into a readable due date.
 * Original address: 0003:2CCD.
 */
#endif
char * loanpaytext(unsigned char digit)
{
    int n = digit - 48;
    if (n < 0) n = 0;
    if (n > 3) n = 3;
    if (n == 1) return "TODAY";
    if (n == 2) return "Tomorrow";
    if (n == 3) return "day after tomorrow";
    return "";
}

#ifdef GCWINNT
/* Load the lines used for the hospital wall.
 * Original address: 0x004118F9.
 */
#else
/* Load the lines used for the hospital wall.
 * Original address: 0003:2D1E.
 */
#endif
void initwall(void)
{
 if((work_file=fopen("cwdlwall.dat","rt"))==0) {
 if((work_file=fopen("cwdlwall.dat","wt"))==0)catastro("The \"CWDLWALL.DAT\" player save file could not initialize!");
 fprintf(work_file,"`%...`#D`5octor `#H`5ammer `6says:\n");fprintf(work_file,"`3You have all made `!amazing `3progress these last few months.\n");fprintf(work_file,"`%...`@Socrates `6asks:\n");
 fprintf(work_file,"`3Will we be getting out of here any time soon, Sir?\n");fprintf(work_file,"`%...`#D`5octor `#H`5ammer `6replies:\n");fprintf(work_file,"`3Do you still feel like the historical philosopher?\n");
 fprintf(work_file,"`%...`2Napoleon `6screams:\n");fprintf(work_file,"`!OF COURZE HE DOEZ!! ARE YOU CRAZEEE? HE'S WEARING A SHEET, MAN!\n");fprintf(work_file,"`%...`#D`5octor `#H`5ammer `6asks:\n");
 fprintf(work_file,"`3Does it upset you that he wears a sheet and a crown of lettuce leaves?\n");fprintf(work_file,"`%...`2Napoleon `6replies:\n");fprintf(work_file,"`3You are all crazee! Am I zee only zane one? Let me out!\n");
 fprintf(work_file,"`%...`2Napoleon `6adds:\n");fprintf(work_file,"`3Zee French army vill hear of zees outrage! Am I a common preezoner?\n");fprintf(work_file,"`%...`#D`5octor `#H`5ammer `6snickers:\n");
 fprintf(work_file,"`3Believe me... `!NOBODY `3will `!EVER `3leave this place. Mmwhha ha ha!!\n");
 }
 fclose(work_file); work_file=0;
}

#ifdef GCWINNT
/* Expand the game's message substitutions.
 * Original address: 0x00411A6D.
 */
#else
/* Expand the game's message substitutions.
 * Original address: 0003:2F57.
 */
#endif
char * mcicode(char *text)
{
    char pair[2], trips_digit[2];
    pair[1] = 0;
    igm_text[0] = 0;
    while (*text) {
        pair[0] = *text;
        if (strlen(igm_text) > 250) {
            strcpy(color_buf, igm_text);
            return color_buf;
        }
        if (pair[0] == '|') {
            text++;
            if (*text == 'A' || *text == 'a') strcat(igm_text, lun.name);
            if (*text == 'B' || *text == 'b') strcat(igm_text, hospital_name);
            if (*text == 'C' || *text == 'c') strcat(igm_text, l2as(igm.fight_limit));
            if (*text == 'D' || *text == 'd') strcat(igm_text, lun.guard_name);
            if (*text == 'E' || *text == 'e') strcat(igm_text, l2as(lun.exp));
            if (*text == 'F' || *text == 'f') strcat(igm_text, l2as(lun.gold));
            if (*text == 'G' || *text == 'g') strcat(igm_text, l2as(lun.bank));
            if (*text == 'H' || *text == 'h') strcat(igm_text, l2as(lun.level));
            if (*text == 'I' || *text == 'i') strcat(igm_text, getwepname(lun.weapon));
            if (*text == 'J' || *text == 'j') strcat(igm_text, getdefname(lun.armor));
            if (*text == 'K' || *text == 'k') strcat(igm_text, l2as(lun.shadow_fights));
            if (*text == 'L' || *text == 'l') {
                trips_digit[1] = 0;
                trips_digit[0] = lun.stats[15];
                strcat(igm_text, trips_digit);
            }
#ifdef GCWINNT
            if (*text == 'M' || *text == 'm') strcat(igm_text, version);
#else
            if (*text == 'M' || *text == 'm') strcat(igm_text, game_version);
#endif
            if (*text == 'N' || *text == 'n') strcat(igm_text, igm.str[1]);
            if (*text == 'O' || *text == 'o') strcat(igm_text, igm.str[2]);
            if (*text == 'P' || *text == 'p') strcat(igm_text, igm.str[3]);
            if (*text == 'Q' || *text == 'q') {
#ifdef GCWINNT
                sprintf(text1, "%d", ((unsigned char *)usaptr)[0xd4]);
#else
                sprintf(text1, "%d", (unsigned char)usaptr->age);
#endif
                strcat(igm_text, text1);
            }
            if (*text == 'R' || *text == 'r') strcat(igm_text, l2as(bonus_trips));
            if (*text == 'S' || *text == 's') strcat(igm_text, l2as(lun.stats[19]));
            if (*text == 'T' || *text == 't') strcat(igm_text, igm.str[4]);
            if (*text == 'U' || *text == 'u') strcat(igm_text, igm.str[5]);
            if (*text == 'V' || *text == 'v') strcat(igm_text, igm.str[6]);
            if (*text == '1') strcat(igm_text, lun.room_shape);
            if (*text == '2') strcat(igm_text, lun.room_color);
            if (*text == '3') strcat(igm_text, lun.ceiling_thing);
            if (*text == '4') strcat(igm_text, lun.pictured_person);
            if (*text == '5') strcat(igm_text, lun.room_adjective);
            if (*text == '!') strcat(igm_text, l2as(igm.val[1]));
            if (*text == '@') strcat(igm_text, l2as(igm.val[2]));
            if (*text == '#') strcat(igm_text, l2as(igm.val[3]));
            if (*text == '$') strcat(igm_text, l2as(igm.val[4]));
            if (*text == '%') strcat(igm_text, l2as(igm.val[5]));
            if (*text == '^') strcat(igm_text, l2as(igm.val[6]));
            if (*text == '&') strcat(igm_text, l2as(igm.val[7]));
            if (*text == '*') strcat(igm_text, l2as(igm.val[8]));
            if (*text == '(') strcat(igm_text, l2as(igm.val[9]));
            if (*text == 'Z' || *text == 'z') {
                strcpy(text2, make_time());
                strcat(igm_text, text2);
            }
            if (*text == 'Y' || *text == 'y') {
                strcpy(text2, make_date());
                strcat(igm_text, text2);
            }
        } else {
            strcat(igm_text, pair);
        }
        text++;
    }
    strcpy(color_buf, igm_text);
    return color_buf;
}

#ifdef GCWINNT
/* Load a patient record using the requested search mode.
 * Original address: 0x00411F25.
 */
#else
/* Load a patient record using the requested search mode.
 * Original address: 0003:36BC.
 */
#endif
void loadplayer(char *text,int mode)
{
 strcpy(lun.search,text);
 if(mode==5) strcpy(lun.search,removecolor(text));
 lun.scan_mode=mode;
 lun.scan_result=0;
 lun.scan_pos=0L;
 lun.scan_start=1;
 lun.return_step=usrptr->substt;
 if(mode==4) {
  lun.amount=oth.weapon;
  lun.held_armor=oth.armor;
  lun.held_level=oth.level;
  lun.held_hits=oth.hits;
  strcpy(lun.search,oth.name);
 }
 memsave();
 clrmlt();
 btuinj(usrnum,240);
 btuoes(usrnum,0);
 usrptr->substt=26;
}

#ifdef GCWINNT
/* Start a patient search by name.
 * Original address: 0x00412013.
 */
#else
/* Start a patient search by name.
 * Original address: 0003:37FE.
 */
#endif
void findplayer(char *p)
{
 memload();strcpy(lun.search,p);
 lun.scan_mode=3;lun.scan_result=0;lun.scan_pos=0;
 lun.return_step=49;lun.amount=usrptr->substt;
 memsave();btuinj(usrnum,240);usrptr->substt=26;
}

#ifdef GCWINNT
/* Set up a patient's saved record.
 * Original address: 0x00412089.
 */
#else
/* Set up a patient's saved record.
 * Original address: 0003:38A5.
 */
#endif
int PlayerInit(char *text)
{
 int i;
 char stamp[16];
 strcpy(lun.userid,text);
 strcpy(lun.name,"NEW!?!?!");
 lun.gold=200L;
 lun.bank=0L;
 lun.sex='M';
 strcpy(lun.flags,"0000");
 lun.weapon=0;
 lun.armor=0;
 lun.hits=20;
 lun.exp=0L;
 lun.level=1;
 lun.shadow_fights=closet_fights;
 lun.kills=0;
 lun.patient_fights=player_fights;
 lun.room=1;
 lun.mail_sent=0;
 lun.loan=0L;
 strcpy(lun.guard_name,"Mr. Nobody\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 lun.notches=0;
 lun.guard_pay=0L;
 givestat(1);givestat(2);givestat(3);removestat(4);
 givestat(5);givestat(6);givestat(7);givestat(8);givestat(16);
 lun.stats[17]='0';lun.stats[15]='0';lun.stats[19]=0;
 givestat(22);
 lun.nurse_step=1;lun.hammer_wins=0;lun.escapes=0;
 for(i=0;i<19;i++) removeitem(i);
 stzcpy(lun.flags,newcode(),5);
 lun.idle_days=0;
 givestat(11);givestat(18);removestat(10);removestat(20);removestat(21);
 do {
  strcpy(stamp,l2as((long)today()));
  strcat(stamp,l2as((long)now()));
  strcpy(lun.id,stamp);
 } while(sameas(lun.id,dashes));
 strcpy(dashes,lun.id);
 memsave();
 return 1;
}

#ifdef GCWINNT
/* Give the readable name of a room.
 * Original address: 0x004122C3.
 */
#else
/* Give the readable name of a room.
 * Original address: 0003:3B6A.
 */
#endif
char * whereat(int room)
{
    char *text = "                                                     ";
    strcpy(text, "Somewhere Interesting");
    if (room == 0) strcpy(text, "Edge of Insanity");
    if (room == 1) strcpy(text, "Patient's Own Room");
    if (room == 2) strcpy(text, "Inside the Closet");
    if (room == 3) strcpy(text, "Out in the Hallway");
    if (room == 4) strcpy(text, "In the Cafeteria");
    if (room == 5) strcpy(text, "Talking to Socrates");
    if (room == 6) strcpy(text, "Checking the Money Stash");
    if (room == 7) strcpy(text, "Socrate's Weapon Listing");
    if (room == 8) strcpy(text, "Napoleon's Defense List");
    if (room == 9) strcpy(text, "Talking to Napoleon");
    if (room == 10) strcpy(text, "Fighting Against a Shadow");
    if (room == 11) strcpy(text, "Making Shadow Puppets");
    if (room == 12) strcpy(text, "Cafeteria Chat Wall");
    if (room == 13) strcpy(text, "Another Patient's Room");
    if (room == 14) strcpy(text, "Attacking a Patient!");
    if (room == 15) strcpy(text, "Talking to Nurse Kandi");
    if (room == 16) strcpy(text, "Flirting with Nurse Kandi");
    if (room == 17) strcpy(text, "Playing a Practical Joke");
    if (room == 18) strcpy(text, "Inside the Elevator");
    if (room == 19) strcpy(text, "Talking to Nurse Todd");
    if (room == 20) strcpy(text, "Flirting with Nurse Todd");
    if (room == 21) strcpy(text, "In the Laboratory");
    if (room == 22) strcpy(text, "Attempting to Escape!");
    if (room == 23) strcpy(text, "Writing Player Mail");
    if (room == 24) strcpy(text, "Mixing a Life Potion");
    if (room == 25) strcpy(text, "Mixing a Money Potion");
    if (room == 26) strcpy(text, "Mixing a Love Potion");
    if (room == 27) strcpy(text, "Mixing an Experience Potion");
    if (room == 28) strcpy(text, "Inside the Elevator");
    if (room == 29) strcpy(text, "Talking to Ghengis Khan");
    if (room == 30) strcpy(text, "Somewhere REALLY cool!");
    if (room == 31) strcpy(text, "Wouldn't You Like To Know?");
    if (room == 32) strcpy(text, "Posting a Romantic Note");
    return text;
}

#ifdef GCWINNT
/* Build the list of installed IGM adventures.
 * Original address: 0x004125A2.
 */
#else
/* Build the list of installed IGM adventures.
 * Original address: 0003:3EB3.
 */
#endif
int buildigmlist(void)
{
 void *list;FILE *file;int column=0;int found_result;char line[256];struct ffblk found;
 if((work_file=fopen("Cwd5igms.txt","wt"))==0)catastro("the LUNATIX IGM TEXT file could not initialize!");
 if((list=fopen("Cwd5Elev.dat","wt"))==0)catastro("the LUNATIX IGM DATA file could not initialize!");
 found_result=fnd1st(&found,"lun5elev\\*.lun",0);
 if(found_result) {
 do {
 strcpy(text3,"\0");strcpy(line,"\0");strcpy(text1,found.ff_name); /* (sic) Explicit terminator preserves Borland string pooling. */
 sprintf(text2,"LUN5ELEV\\%s",text1);
 if((file=fopen(text2,"rt"))!=0) {
 if(!(feof(file))) {
 file_text=fgets(text1,250,file);strcpy(line_buf,text1);
 if(sameto("Lunatix IGM Script",line_buf)) {
 if(!(feof(file))) {file_text=fgets(text1,250,file);strcpy(text3,text1);}
 if(!(feof(file))) {file_text=fgets(text1,250,file);strcpy(line,absolute(text1));}
 }
 }
 if(strlen(text3) && strlen(line)) {
 fprintf(list,"%s\n",line);
 if(elevator_igms==0) {
 fprintf(work_file,"Lunatix IGM Script: `!In the Elevator\n");fprintf(work_file,"/LABEL\n");fprintf(work_file,"%c[2J`8=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n",27);
 fprintf(work_file,"`!  You step into the elevator and prepare to visit another floor of the\n");fprintf(work_file,"`!  institution. You see several buttons beside the door of the elevator.\n");fprintf(work_file,"`8=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
 if(registered>0 && strlen(reg_sysop)>4 && strlen(reg_bbs)>4)fprintf(work_file,"`7       Elevator Trips used: `$|L `7of `%5`7   BONUS Trips used: `$|S `7of `%|R`7.\n");else fprintf(work_file,"`7  Elevator Trips used: `$|L `7of `%3`7   BONUS Trips used: `4(Reg'd Only Feature)\n");
 fprintf(work_file,"`8=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");fprintf(work_file,"  \n");column=7;
 }
 elevator_igms++;sprintf(text2,"`^   (`7%d`8) `2%s",elevator_igms,text3);fprintf(work_file,"%s",text2);
 column++;if(column>22) {fprintf(work_file,"/ANYQUIT:`9Press `3<enter> `9for more options, `3<Q> `9to stop: \n");column=0;}
 }
 fclose(file);
 }
 found_result=fndnxt(&found);
 } while(found_result);
 if(elevator_igms) {
 fprintf(work_file,"  \n");fprintf(work_file,"/HALT\n");fclose(work_file);fclose(list);return elevator_igms;
 }
 }
 fprintf(work_file,"Lunatix IGM Script: `!In the Elevator\n");fprintf(work_file,"/LABEL\n");fprintf(work_file,"%c[2J`8=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n",27);
 fprintf(work_file,"`9  You step into the elevator to discover, much to your surprise, that it\n");fprintf(work_file,"`9  is completely out of order. `8(no IGM's are currently installed).\n");fprintf(work_file,"`8=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");fprintf(work_file,"  \n");
 fprintf(work_file,"     `6(`$R`6)`2eturn to the hallway    `6(`$?`6)`2Re-Show Elevator\n");fprintf(work_file,"  \n");fprintf(work_file,"/HALT\n");
 fclose(work_file);fclose(list);return 0;
}

#ifdef GCWINNT
/* Clear the patient record and set its starting values.
 * Original address: 0x00412A18.
 */
#else
/* Clear the patient record and set its starting values.
 * Original address: 0003:4478.
 */
#endif
void blankplayer(void)
{
 strcpy(lun.userid,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.name,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.id,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.room_shape,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.room_color,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.ceiling_thing,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.pictured_person,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 strcpy(lun.room_adjective,"\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
 lun.bank=0L;
 lun.sex='M';
 strcpy(lun.flags,"1111");
 lun.weapon=0;
 lun.armor=0;
 lun.hits=0;
 lun.exp=0L;
 lun.level=1;
 lun.shadow_fights=0;
 lun.patient_fights=0;
 lun.kills=0;
 strcpy(lun.guard_name,"Undefined");
 lun.guard_pay=0L;
 lun.idle_days=0;
 lun.notches=0;
 lun.file_pos=-100L;
 lun.illness=1;
 lun.room=0;
 lun.scan_pos=0L;
 lun.scan_start=0;
 lun.return_step=0;
 memmove(oth.userid,lun.userid,player_size);
}

#ifdef GCWINNT
/* Look up the attack bonus for a weapon.
 * Original address: 0x00412B9F.
 */
#else
/* Look up the attack bonus for a weapon.
 * Original address: 0003:465C.
 */
#endif
int weaponadd(int n)
{
    int result = 5;
    if (n == 1) result = 5;
    if (n == 2) result = 10;
    if (n == 3) result = 20;
    if (n == 4) result = 30;
    if (n == 5) result = 40;
    if (n == 6) result = 60;
    if (n == 7) result = 80;
    if (n == 8) result = 120;
    if (n == 9) result = 180;
    if (n == 10) result = 250;
    if (n == 11) result = 350;
    if (n == 12) result = 500;
    return result;
}

#ifdef GCWINNT
/* Look up the protection supplied by armor.
 * Original address: 0x00412C26.
 */
#else
/* Look up the protection supplied by armor.
 * Original address: 0003:46CB.
 */
#endif
int defenseadd(int n)
{
 int result = 0;
 if (n == 1) result = 1;
 if (n == 2) result = 3;
 if (n == 3) result = 9;
 if (n == 4) result = 15;
 if (n == 5) result = 25;
 if (n == 6) result = 35;
 if (n == 7) result = 50;
 if (n == 8) result = 75;
 if (n == 9) result = 100;
 if (n == 10) result = 150;
 if (n == 11) result = 225;
 if (n == 12) result = 300;
 return result;
}

#ifdef GCWINNT
/* Find the experience required for the next level.
 * Original address: 0x00412CAA.
 */
#else
/* Find the experience required for the next level.
 * Original address: 0003:4739.
 */
#endif
long uptonext(int level)
{
    long value = 999999999L;
    if (level == 1) value = 300L;
    if (level == 2) value = 3000L;
    if (level == 3) value = 10000L;
    if (level == 4) value = 25000L;
    if (level == 5) value = 60000L;
    if (level == 6) value = 180000L;
    if (level == 7) value = 400000L;
    if (level == 8) value = 1200000L;
    if (level == 9) value = 2000000L;
    if (level == 10) value = 5000000L;
    if (level == 11) value = 10000000L;
    return value;
}

#ifdef GCWINNT
/* Roll the strength of a combat hit.
 * Original address: 0x00412D27.
 */
#else
/* Roll the strength of a combat hit.
 * Original address: 0003:47FB.
 */
#endif
int gethitlev(int first, int second, float low, float high)
{
    float minimum;
    float maximum;
    float range;
    int result;
    int limit;
    int difference = first - second;
    if (difference <= 0) result = 0;
    else if (difference == 1) result = getrandom(0, 1);
    else {
        minimum = difference * low;
        maximum = difference * high;
        range = maximum - minimum;
        if (range < 0) range = -range;
        limit = (int)range;
        result = getrandom(0, limit - 1);
        result += (int)minimum;
    }
    return result;
}

#ifdef GCWINNT
/* Explain the selected patient editor field.
 * Original address: 0x00412DB3.
 */
#else
/* Explain the selected patient editor field.
 * Original address: 0003:48B0.
 */
#endif
void showedithelp(int n)
{
 if(n==1) {
 printcolor("\n`3Please enter the BBS name for the record. If you change this, it must\n");
 printcolor("`3be exactly as it would appear when a user is online. This is not the\n");
 printcolor("`3same as the Alias (game name) -- this is the user's online name!\n");
 igm.input_max=30L;
 }
 if(n==2) {
 printcolor("\n`3Please enter the GAME name for the record. This is the name as it will\n");
 printcolor("`3appear to other players in the game.\n");
 igm.input_max=20L;
 }
 if(n==3) {
 printcolor("\n`3Please enter the SHAPE of this player's room (10 characters max).\n");
 igm.input_max=10L;
 }
 if(n==4) {
 printcolor("\n`3Please enter the COLOR of this player's room (10 characters max).\n");
 igm.input_max=10L;
 }
 if(n==5) {
 printcolor("\n`3Please enter the THING this player has hanging from the ceiling.\n");
 igm.input_max=10L;
 }
 if(n==6) {
 printcolor("\n`3Please enter the ADJECTIVE to describe this player's room.\n");
 igm.input_max=10L;
 }
 if(n==7) {
 printcolor("\n`3Please enter the PERSON who's picture is above the bed in this room.\n");
 igm.input_max=20L;
 }
 if(n==8) {
 printcolor("\n`3Please enter the amount of MONEY this player has onhand. Valid ranges\n");
 printcolor("`3are from `!0 `3to `!500000000. `3Do not enter any commas, please.\n");
 igm.input_max=9L;
 }
 if(n==9) {
 printcolor("\n`3Please enter the amount of STASH money this player has. valid ranges\n");
 printcolor("`3are from `!0 `3to `!500000000. `3Do not enter any commas, please.\n");
 igm.input_max=9L;
 }
 if(n==10) {
 printcolor("\n`3Please enter this player's sex. Enter either `%M `3or `%F `3please.\n");
 igm.input_max=1L;
 }
 if(n==11) {
 printcolor("\n`3Please enter this user's escape code as a four-digit binary number using\n");
 printcolor("`3just 0's and 1's. The 16 possible codes a player may have are:\n");
 printcolor("`60000, 1000, 0100, 0010, 0001, 1100, 0110, 0011\n");
 printcolor("`61110, 0111, 1011, 1101, 1001, 1010, 0101, 1111\n");
 printcolor("`3Use one of these 16 4-digit values as the new code.\n");
 igm.input_max=4L;
 }
 if(n==12) {
 printcolor("\n`3Please enter a NUMBER representing the weapon value for this player.\n");
 printcolor("`3Examples, `%0 `3would be nothing (fists), `%1 `3would be a toothpick,\n");
 printcolor("`3`%12 `3Would be hairspray & lighter. Valid numbers are 0 through 12.\n");
 igm.input_max=2L;
 }
 if(n==13) {
 printcolor("\n`3Please enter a NUMBER representing the defense value for this player.\n");
 printcolor("`3Examples, `%0 `3would be nothing, `%1 `3would be fuzzy bunny slippers,\n");
 printcolor("`3`%12 `3Would be clear fingernail polish. Valid numbers are 0 through 12.\n");
 igm.input_max=2L;
 }
 if(n==14) {
 printcolor("\n`3Please enter the amount of HIT POINTS this player currently has.\n");
 sprintf(text1,"`3Valid ranges are `$0 `3to `$%s`3.\n",l2as((long)getmaxhits(oth.level)));printcolor(text1);
 igm.input_max=3L;
 }
 if(n==15) {
 printcolor("\n`3Please enter the amount of EXPERIENCE this player has. valid ranges\n");
 printcolor("`3are from `!0 `3to `!100000000. `3Do not enter any commas, please.\n");
 igm.input_max=9L;
 }
 if(n==16) {
 printcolor("\n`3Please enter this player's skill LEVEL (`%1 `3to `%12`3).\n");
 igm.input_max=2L;
 }
 if(n==17) {
 printcolor("\n`3Please enter Closet Fights Remaining for this player (`%0 `3to `%30`3).\n");
 igm.input_max=2L;
 }
 if(n==18) {
 printcolor("\n`3Please enter Player Fights Remaining for this player (`%0 `3to `%3`3).\n");
 igm.input_max=1L;
 }
 if(n==19) {
 printcolor("\n`3Please enter the amount of player kills this player has. This is a count\n");
 printcolor("\n`3of the amount of times THIS player has beaten another player. Valid\n");
 printcolor("\n`3ranges are from `%0 `3to `%32000`3.\n");
 igm.input_max=5L;
 }
 if(n==20) {
 printcolor("\n`3Please enter the name of this player's door guard.\n");
 igm.input_max=15L;
 }
 if(n==21) {
 printcolor("\n`3Please enter the amount of money this player has used to BRIBE a door\n");
 printcolor("`3guard. `%0`6=`3No bribe in effect, `%100000000`6=`3Maximum Bribe.\n");
 igm.input_max=9L;
 }
 if(n==22) {
 printcolor("\n`3Please enter the amount of days since this player last played.\n");
 printcolor("`%0 `3means the player played today, `%1 `3would be a day ago, and so on.\n");
 printcolor("`3 Enter a number in the range of `$0 `3to `$60`3.\n");
 igm.input_max=2L;
 }
 if(n==23) {
 printcolor("\n`3Please enter the amount of Bedpost Notches this player has. `%0 `3to `%250`3.\n");
 igm.input_max=3L;
 }
 if(n==24) {
 printcolor("\n`3Please enter a number representing this player's CLASS from 1 to 3 where\n");
 printcolor("`%1`6=`3Homicidal Maniac, `%2`6=`3Manic Depressive, `%3`6=`3Paranoid Schizophrenic.\n");
 igm.input_max=1L;
 }
 if(n==25) {
 printcolor("\n`3Can this player attempt to escape again today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==26) {
 printcolor("\n`3Can this player Do Something Crazy (with nurse) again today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==27) {
 printcolor("\n`3Does this player have an Unfair Advantage? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==28) {
 printcolor("\n`3Can this player flirt with the nurse again today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==29) {
 printcolor("\n`3Can this player Play a Prank again today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==30) {
 printcolor("\n`3Can this player get free `!map`3 fights again today? `$Y `3or `$N`3.\n");
 printcolor("`4(Note: This is a hidden feature and is register-only. If you look at the MAP\n");
 printcolor("`4you get 4 extra closet fights... shhhh.....\n");
 igm.input_max=1L;
 }
 if(n==31) {
 printcolor("\n`3Does this player have a free life to use? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==32) {
 printcolor("\n`3Can this player create a potion again today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==33) {
 printcolor("\n`3Loan days remaining, this is applicable ONLY if a player `!has `3a loan.\n");
 printcolor("`3Valid values are `%3 `3for being due day after tomorrow, `%2 `3for being\n");
 printcolor("`3due tomorrow, `%1 `3if it's due today, and `%0 `3(usually if no loan).\n");
 igm.input_max=1L;
 }
 if(n==34) {
 printcolor("\n`3Enter the number of IGM trips remaining for this player today. Valid\n");
 printcolor("`3ranges are from `%0 `3(all 5 trips can be used) up to `%5 `3(all 5 trips\n");
 printcolor("`3have already been used today).\n");
 igm.input_max=1L;
 }
 if(n==35) {
 printcolor("\n`3Enter the amount of loan that this player is due to repay. Valid ranges\n");
 printcolor("\n`3can be from `%0 `3(no loan is due) up to `%500000000 `3maximum.\n");
 igm.input_max=9L;
 }
 if(n==36) {
 printcolor("\n`3Enter the number of escapes codes this player has guesses correctly.\n");
 printcolor("`3Valid values are from `%0 `3to `%32000`3.\n");
 igm.input_max=5L;
 }
 if(n==37) {
 printcolor("\n`3Enter the number of times this user has ESCAPED from the institution.\n");
 printcolor("`3This means escaping at level 12. If your game is set up to reset after\n");
 printcolor("`3the player has escaped for the 3rd time, this number will be either\n");
 printcolor("`30, 1, or 2. If you have specifed not to have the game reset, this number\n");
 printcolor("`3could be as much as 250. Be careful here!\n");
 igm.input_max=3L;
 }
 if(n==38) {
 printcolor("\n`3Can this player post a romantic note today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 if(n==39) {
 printcolor("\n`3Can this player transfer money today? `$Y `3or `$N`3.\n");
 igm.input_max=1L;
 }
 printcolor("\n`0Enter new value, or `#<ENTER> `0alone to abort.\n");printcolor("`8---`7---`%---`0> `2");memsave();
}

#ifdef GCWINNT
/* Apply an answer in the patient editor.
 * Original address: 0x00413390.
 */
#else
/* Apply an answer in the patient editor.
 * Original address: 0003:503D.
 */
#endif
void changeplayer(void)
{
    long lv;
    int iv, bad;
    char ch;
    rstrin();
    strncpy(text1, input, igm.input_max);
    text1[igm.input_max] = 0;
    if (igm.mode == 1) strcpy(oth.userid, text1);
    if (igm.mode == 2) strcpy(oth.name, text1);
    if (igm.mode == 3) strcpy(oth.room_shape, text1);
    if (igm.mode == 4) strcpy(oth.room_color, text1);
    if (igm.mode == 5) strcpy(oth.ceiling_thing, text1);
    if (igm.mode == 6) strcpy(oth.room_adjective, text1);
    if (igm.mode == 7) strcpy(oth.pictured_person, text1);
    if (igm.mode == 8) {
        lv = atol(text1);
        if (lv < 0L) lv = 0L;
        if (lv > 500000000L) lv = 500000000L;
        oth.gold = lv;
    }
    if (igm.mode == 9) {
        lv = atol(text1);
        if (lv < 0L) lv = 0L;
        if (lv > 500000000L) lv = 500000000L;
        oth.bank = lv;
    }
    if (igm.mode == 10) {
        ch = text1[0];
        if (ch == 'f') ch = 'F';
        if (ch == 'm') ch = 'M';
        if (ch == 'M' || ch == 'F') oth.sex = ch;
    }
    if (igm.mode == 11) {
        bad = 0;
        if (strlen(text1) == 4) {
            if (text1[0] != '0' && text1[0] != '1') bad = 1;
            if (text1[1] != '0' && text1[1] != '1') bad = 1;
            if (text1[2] != '0' && text1[2] != '1') bad = 1;
            if (text1[3] != '0' && text1[3] != '1') bad = 1;
            if (bad == 0) strcpy(oth.flags, text1);
        }
    }
    if (igm.mode == 12) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 12) iv = 12;
        oth.weapon = iv;
    }
    if (igm.mode == 13) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 12) iv = 12;
        oth.armor = iv;
    }
    if (igm.mode == 14) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > getmaxhits(oth.level))
            iv = getmaxhits(oth.level);
        oth.hits = iv;
    }
    if (igm.mode == 15) {
        lv = atol(text1);
        if (lv < 0L) lv = 0L;
        if (lv > 100000000L) lv = 100000000L;
        oth.exp = lv;
    }
    if (igm.mode == 16) {
        iv = atol(text1);
        if (iv < 1) iv = 1;
        if (iv > 12) iv = 12;
        oth.level = iv;
        if (oth.hits > getmaxhits(iv))
            oth.hits = getmaxhits(iv);
    }
    if (igm.mode == 17) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 30) iv = 30;
        oth.shadow_fights = iv;
    }
    if (igm.mode == 18) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 3) iv = 3;
        oth.patient_fights = iv;
    }
    if (igm.mode == 19) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 32000) iv = 32000;
        oth.kills = iv;
    }
    if (igm.mode == 20) strcpy(oth.guard_name, text1);
    if (igm.mode == 21) {
        lv = atol(text1);
        if (lv < 0L) lv = 0L;
        if (lv > 100000000L) lv = 100000000L;
        oth.guard_pay = lv;
    }
    if (igm.mode == 22) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 60) iv = 60;
        oth.idle_days = iv;
    }
    if (igm.mode == 23) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 250) iv = 250;
        oth.notches = iv;
    }
    if (igm.mode == 24) {
        ch = text1[0];
        if (ch == '1') oth.illness = 1;
        if (ch == '2') oth.illness = 2;
        if (ch == '3') oth.illness = 3;
    }
    if (igm.mode == 25) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[1] = '*';
        if (ch == 'N') oth.stats[1] = ' ';
    }
    if (igm.mode == 26) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[3] = '*';
        if (ch == 'N') oth.stats[3] = ' ';
    }
    if (igm.mode == 27) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[4] = '*';
        if (ch == 'N') oth.stats[4] = ' ';
    }
    if (igm.mode == 28) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[5] = '*';
        if (ch == 'N') oth.stats[5] = ' ';
    }
    if (igm.mode == 29) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[6] = '*';
        if (ch == 'N') oth.stats[6] = ' ';
    }
    if (igm.mode == 30) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[8] = '*';
        if (ch == 'N') oth.stats[8] = ' ';
    }
    if (igm.mode == 31) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[10] = '*';
        if (ch == 'N') oth.stats[10] = ' ';
    }
    if (igm.mode == 32) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[11] = '*';
        if (ch == 'N') oth.stats[11] = ' ';
    }
    if (igm.mode == 33) {
        ch = text1[0];
        if (ch == '0' || ch == '1' || ch == '2' || ch == '3') oth.stats[14] = ch;
    }
    if (igm.mode == 34) {
        ch = text1[0];
        if (ch == '0' || ch == '1' || ch == '2' || ch == '3' || ch == '4' || ch == '5') oth.stats[15] = ch;
    }
    if (igm.mode == 35) {
        lv = atol(text1);
        if (lv < 0L) lv = 0L;
        if (lv > 500000000L) lv = 500000000L;
        oth.loan = lv;
    }
    if (igm.mode == 36) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 32000) iv = 32000;
        oth.hammer_wins = iv;
    }
    if (igm.mode == 37) {
        iv = atol(text1);
        if (iv < 0) iv = 0;
        if (iv > 250) iv = 250;
        if (iv > 2 && allow_winner) iv = 2;
        oth.escapes = iv;
    }
    if (igm.mode == 38) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[16] = '*';
        if (ch == 'N') oth.stats[16] = ' ';
    }
    if (igm.mode == 39) {
        ch = getyesno();
        if (ch == 'Y') oth.stats[22] = '*';
        if (ch == 'N') oth.stats[22] = ' ';
    }
    memsave();
    usrptr->substt = 20;
    displayroom(lun.room);
    outprf(usrnum);
}

#ifdef GCWINNT
/* Copy the requested part of a string.
 * Original address: 0x00413985.
 */
#else
/* Copy the requested part of a string.
 * Original address: 0003:5AB6.
 */
#endif
char * midstring(char *text,int first,int last)
{
 char ch[2];
 int i;
 i=0;
 ch[1]=0;
 color_buf[0]=0;
 while(*text) {
  if(i>=first && i<=last) {
   ch[0]=*text;
   strcat(color_buf,ch);
  }
  text++;
  i++;
 }
 return color_buf;
}

#ifdef GCWINNT
/* Show the hospital map.
 * Original address: 0x004139D4.
 */
#else
/* Show the hospital map.
 * Original address: 0003:5B32.
 */
#endif
void viewmap(void)
{
    int x = 1, y = 1, room;
    room = lun.room;
    prfmsg(3);
    if (room == 1) { x = 32; y = 16; }
    if (room == 2) { x = 41; y = 15; }
    if (room == 3) { x = 24; y = 9; }
    if (room == 4) { x = 40; y = 5; }
    if (room == 5) { x = 48; y = 7; }
    if (room == 6) { x = 15; y = 15; }
    if (room == 7) { x = 48; y = 7; }
    if (room == 8) { x = 65; y = 7; }
    if (room == 9) { x = 65; y = 7; }
    if (room == 10) { x = 41; y = 15; }
    if (room == 11) { x = 41; y = 15; }
    if (room == 12) { x = 40; y = 5; }
    if (room == 13) { x = 15; y = 15; }
    if (room == 14) { x = 15; y = 15; }
    if (room == 15) { x = 24; y = 9; }
    if (room == 16) { x = 24; y = 9; }
    if (room == 17) { x = 16; y = 16; }
    if (room == 18) { x = 35; y = 5; }
    if (room == 19) { x = 24; y = 9; }
    if (room == 20) { x = 24; y = 9; }
    if (room == 21) { x = 16; y = 9; }
    if (room == 22) { x = 24; y = 9; }
    if (room == 23) { x = 32; y = 16; }
    if (room >= 24 && room <= 27) { x = 16; y = 9; }
    if (room == 28) { x = 24; y = 4; }
    if (room == 29) { x = 40; y = 5; }
    if (room == 30) { x = 32; y = 16; }
    if (room == 31) { x = 32; y = 16; }
    if (room == 32) { x = 24; y = 9; }
    position(x, y);
    printcolor("`%HERE");
    position(1, 22);
    printcolor("`@Press <enter> to continue....");
    if (registered > 0 && strlen(reg_sysop) > 4 &&
        strlen(reg_bbs) > 4 && hasstat(8)) {
        removestat(8);
        lun.shadow_fights += 4;
        memsave();
    }
    outprf(usrnum);
}

#ifdef GCWINNT
/* Check the patient's inventory for an item.
 * Original address: 0x00413C2F.
 */
#else
/* Check the patient's inventory for an item.
 * Original address: 0003:5DD0.
 */
#endif
int hasitem(int n) { int found=0; if(n>=0 && n<=18 && lun.items[n]=='*') found=1; return found; }

#ifdef GCWINNT
/* Add an item to the patient's inventory.
 * Original address: 0x00413C52.
 */
#else
/* Add an item to the patient's inventory.
 * Original address: 0003:5DFB.
 */
#endif
void giveitem(int n) { if(n>=0 && n<=18) lun.items[n]='*'; }

#ifdef GCWINNT
/* Take an item from the patient's inventory.
 * Original address: 0x00413C6A.
 */
#else
/* Take an item from the patient's inventory.
 * Original address: 0003:5E1D.
 */
#endif
void removeitem(int n) { if(n>=0 && n<=18) lun.items[n]=' '; }

#ifdef GCWINNT
/* Check a patient condition flag.
 * Original address: 0x00413C82.
 */
#else
/* Check a patient condition flag.
 * Original address: 0003:5E3F.
 */
#endif
int hasstat(short n) { int found=0; if(n>=0 && n<25 && lun.stats[n]=='*') found=1; return found; }

#ifdef GCWINNT
/* Set a patient condition flag.
 * Original address: 0x00413CAA.
 */
#else
/* Set a patient condition flag.
 * Original address: 0003:5E6A.
 */
#endif
void givestat(short n) { if(n>=0 && n<25) lun.stats[n]='*'; }

#ifdef GCWINNT
/* Clear a patient condition flag.
 * Original address: 0x00413CC7.
 */
#else
/* Clear a patient condition flag.
 * Original address: 0003:5E8C.
 */
#endif
void removestat(short n) { if(n>=0 && n<25) lun.stats[n]=' '; }

#ifdef GCWINNT
/* Pick a random line from a text file.
 * Original address: 0x00413CE4.
 */
#else
/* Pick a random line from a text file.
 * Original address: 0003:5EAE.
 */
#endif
char * randomline(char *name)
{
 FILE *f; char line[256]; short n;
 strcpy(line_buf,"  "); if((f=fopen(name,"rt"))==0) { sprintf(line,"The file: %s could not be opened in RandomLine!",name); catastro(line); }
 file_text=fgets(line,250,f); strcpy(line_buf,line); fclose(f);
 n=atol(line_buf); if(n<1)n=1; if(n>255)n=255;
 n++; n=getrandom(2,n); strcpy(line,readline(n,name));
 strcpy(line_buf,line); return line_buf;
}

#ifdef GCWINNT
/* Read a numbered line from a text file.
 * Original address: 0x00413DDF.
 */
#else
/* Read a numbered line from a text file.
 * Original address: 0003:5FEE.
 */
#endif
char * readline(short n,char *name)
{
 void *f; int i; char line[256];
 strcpy(line_buf,"  "); if((f=fopen(name,"rt"))==0) { sprintf(line,"The file: %s could not be opened!",name); catastro(line); }
 for(i=1;i<=n;i++) file_text=fgets(line,250,f);
 strcpy(line_buf,line); fclose(f); return line_buf;
}

#ifdef GCWINNT
/* Check whether patients can meet in this room.
 * Original address: 0x00413E8B.
 */
#else
/* Check whether patients can meet in this room.
 * Original address: 0003:60CC.
 */
#endif
int issharedroom(int n) { if(n==3 || n==4 || n==21) return 1; return 0; }

#ifdef GCWINNT
/* Exchange two entries in the score sort.
 * Original address: 0x00413EAB.
 */
#else
/* Exchange two entries in the score sort.
 * Original address: 0003:60EE.
 */
#endif
void qswitch(int first, int second)
{
    if (sorts[first].exp == sorts[second].exp) return;
    won_gold = sorts[first].exp;
    stolen_exp = sorts[first].pos;
    sorts[first].exp = sorts[second].exp;
    sorts[first].pos = sorts[second].pos;
    sorts[second].exp = won_gold;
    sorts[second].pos = stolen_exp;
}

#ifdef GCWINNT
/* Sort the score entries by experience.
 * Original address: 0x00413EF9.
 */
#else
/* Sort the score entries by experience.
 * Original address: 0003:620A.
 */
#endif
void qshell(int count)
{
    int gap, i, j, k;
    for (gap = count / 2; gap > 0; gap = gap / 2) {
        for (i = gap + 1; i <= count; i++) {
            j = i - gap;
            while (j > 0) {
                k = j + gap;
                if (sorts[j].exp >= sorts[k].exp)
                    j = 0;
                else {
                    qswitch(j, k);
                    j = j - gap;
                }
            }
        }
    }
}

#ifdef GCWINNT
/* Interpret an IGM value or command.
 * Original address: 0x00413F67.
 */
#else
/* Interpret an IGM value or command.
 * Original address: 0003:62AD.
 */
#endif
int getigmval(char *text)
{
    igm_command = skpwht(text);
    if (strchr(igm_command, '|') != 0) {
        strcpy(spare_buf, mcicode(igm_command));
        igm_command = spare_buf;
    }
    if (igm.mode == 1) {
        if (sameto(igm.label, igm_command)) {
            igm.mode = 0;
            return 0;
        }
        return 0;
    }
    if (*igm_command == '/') {
        int val;
        if (sameto("/CLEAR", igm_command) == 1) {
            btuclo(usrnum);
            prf("\033[2J");
            return 0;
        }
        if (sameto("/RETURN", igm_command)) {
            igm.file_pos = igm.input_max;
            return 2;
        }
        if (sameto("/LOOP", igm_command)) {
            igm.file_pos = igm.loop_pos;
            return 2;
        }
        if (sameto("/LOAD:", igm_command)) {
            strcpy(igm.str[8], lun.entry);
            igm.saved_pos = igm.file_pos;
            igm.saved_input_max = igm.input_max;
            igm.saved_loop_pos = igm.loop_pos;
            igm.saved_file_end = igm.file_end;
            strcpy(text2, midstring(igm_command, 6, 17));
            strcpy(text1, absolute(text2));
            sprintf(lun.entry, "LUN5ELEV\\%s", text1);
            return 6;
        }
        if (sameto("/UNLOAD", igm_command)) {
            if (igm.saved_pos > 0L) return 7;
            return 0;
        }
        if (sameto("/GOSUB:", igm_command)) {
            strcpy(text1, midstring(igm_command, 7, 18));
            strncpy(igm.label, absolute(text1), 12);
            igm.mode = 1;
            igm.input_max = igm.file_pos;
            return 2;
        }
        if (sameto("/WAIT:", igm_command)) {
            strcpy(text1, midstring(igm_command, 6, 7));
            igm.resume_time = time(clock_ptr) + atol(text1);
            return 0;
        }
        if (sameto("/LABEL", igm_command)) {
            igm.loop_pos = igm.file_pos;
            return 0;
        }
        if (sameto("/GOTO:", igm_command)) {
            strcpy(text1, midstring(igm_command, 6, 17));
            strncpy(igm.label, absolute(text1), 12);
            igm.mode = 1;
            return 2;
        }
        if (sameto("/RAND", igm_command)) {
            return igmrand(igm_command);
        }
        if (sameto("/REGISTERED", igm_command)) {
            if (registered != 0 && strlen(reg_sysop) >= 5 && strlen(reg_bbs) >= 5) return 0;
            strcpy(igm.label, "/ENDREGIS");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/NEEDS:", igm_command)) {
            strcpy(text1, midstring(igm_command, 7, 9));
#ifdef GCWINNT
            if (atol(text1) > max_igm_level) return 0;
#else
            val = atol(text1);
            if (max_igm_level < val) return 0;
#endif
            strcpy(igm.label, "/ENDNEED");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/HASITEM:", igm_command)) {
            int item;
            strcpy(text1, midstring(igm_command, 9, 10));
            item = atol(text1);
            if (item >= 0 && item <= 18 && hasitem(item)) return 0;
            strcpy(igm.label, "/ENDITEM");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/REMOVEITEM:", igm_command)) {
            int item;
            strcpy(text1, midstring(igm_command, 12, 13));
            item = atol(text1);
            if (item >= 0 && item <= 18) {
                removeitem(item);
                return 0;
            }
        }
        if (sameto("/GIVEITEM:", igm_command)) {
            int item;
            if (hasstat(13)) return 4;
            strcpy(text1, midstring(igm_command, 10, 11));
            item = atol(text1);
            if (item >= 0 && item <= 18) {
                giveitem(item);
                givestat(13);
                return 0;
            }
        }
        if (sameto("/MONEY:", igm_command)) {
            long amt, rem;
            amt = 0L;
            if (hasstat(13)) return 4;
            strcpy(text1, midstring(igm_command, 7, 8));
            val = atol(text1);
            if (val == 1 || val == -1) amt = getlongvalue(goldfromeach(lun.level), 0.25f, 1.0f);
            if (val == 2 || val == -2) amt = getlongvalue(goldfromeach(lun.level) * 2, 0.5f, 1.0f);
            if (val == 3 || val == -3) amt = getlongvalue(goldfromeach(lun.level) * 3, 0.75f, 1.0f);
            if (val < 0) amt = amt / 2;
            if (val > 0) lun.gold += amt;
            if (val < 0) {
                rem = amt;
#ifdef GCWINNT
                if (rem > lun.gold) {
                    rem -= lun.gold;
                    lun.gold = 0L;
                    lun.bank -= rem;
                } else lun.gold -= amt;
#else
                do {                /* needed: BCC then keeps lun.gold in a temporary, as the original does */
                    if (lun.gold < rem) {
                        rem -= lun.gold;
                        lun.gold = 0L;
                        lun.bank -= rem;
                        break;
                    }
                    lun.gold -= amt;
                } while (0);
#endif
            }
            if (lun.gold < 0L) lun.gold = 0L;
            if (lun.bank < 0L) lun.bank = 0L;
            igm.fight_limit = amt;
            givestat(13);
            memsave();
            return 0;
        }
        if (sameto("/EXPER:", igm_command)) {
            long amt;
            amt = 0L;
            if (hasstat(13)) return 4;
            strcpy(text1, midstring(igm_command, 7, 8));
            val = atol(text1);
            if (val == 1 || val == -1) amt = getlongvalue(expfromeach(lun.level), 0.25f, 1.0f);
            if (val == 2 || val == -2) amt = getlongvalue(expfromeach(lun.level) * 2, 0.5f, 1.0f);
            if (val == 3 || val == -3) amt = getlongvalue(expfromeach(lun.level) * 3, 0.75f, 1.0f);
            if (val < 0) amt = amt / 2;
            if (val > 0) lun.exp += amt;
            if (val < 0) lun.exp -= amt;
            if (lun.exp < 0L) lun.exp = 0L;
            igm.fight_limit = amt;
            givestat(13);
            memsave();
            return 0;
        }
        if (sameto("/HEALHITS", igm_command)) {
            if (hasstat(13)) return 4;
            lun.hits = getmaxhits(lun.level);
            givestat(13);
            return 0;
        }
        if (sameto("/FIGHTS:", igm_command)) {
            int fights = 0;
            if (hasstat(13)) return 4;
            strcpy(text1, midstring(igm_command, 8, 8));
            val = atol(text1);
            if (val == 1) fights = getrandom(1, 2);
            if (val == 2) fights = getrandom(2, 3);
            if (val == 3) fights = getrandom(3, 5);
            lun.shadow_fights += fights;
            igm.fight_limit = fights;
            givestat(13);
            memsave();
            return 0;
        }
        if (sameto("/REMOVEFIGHT", igm_command)) {
            (lun.shadow_fights)--;
            if (lun.shadow_fights < 0) lun.shadow_fights = 0;
            return 0;
        }
        if (sameto("/CHOICE:", igm_command)) {
            strcpy(text1, midstring(igm_command, 8, 8));
            igm.choices = atol(text1);
            if (igm.choices < 1L) igm.choices = 1L;
            if (igm.choices > 9L) igm.choices = 9L;
            return 5;
        }
        if (sameto("/HASFIGHTS:", igm_command)) {
            strcpy(text1, midstring(igm_command, 11, 12));
#ifdef GCWINNT
            if (atol(text1) <= lun.shadow_fights) return 0;
#else
            val = atol(text1);
            if (lun.shadow_fights >= val) return 0;
#endif
            strcpy(igm.label, "/ENDFIGHTS");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/PAUSE", igm_command)) {
            if (sameto("/PAUSE:", igm_command)) {
                strcpy(text1, midstring(igm_command, 7, strlen(igm_command)));
                sprintf(text3, "%s ", absolute(text1));
                printcolor(text3);
                return 1;
            } else {
                printcolor("`0\376 `2Press <enter> To Continue `0\376 ");
            }
            return 1;
        }
        if (sameto("/HALT", igm_command)) {
            showmainprompt();
            clrmlt();
            return 4;
        }
        if (sameto("/ABORT", igm_command)) {
            if (sameto("/ABORT:", igm_command)) {
                strcpy(text1, midstring(igm_command, 7, strlen(igm_command)));
                sprintf(text3, "%s ", absolute(text1));
                printcolor(text3);
                return 4;
            } else {
                printcolor("\n`#Please press <enter> to continue: ");
            }
            return 4;
        }
        if (sameto("/ANYQUIT", igm_command)) {
            if (sameto("/ANYQUIT:", igm_command)) {
                strcpy(text1, midstring(igm_command, 9, strlen(igm_command)));
                sprintf(text3, "%s ", absolute(text1));
                printcolor(text3);
                return 3;
            }
            printcolor("`0\376 `2Press <enter> To Continue or <Q> To Quit `0\376 ");
            return 1;
        }
        if (sameto("/MANIAC", igm_command)) {
            if (lun.illness == 1) return 0;
            strcpy(igm.label, "/ENDCLASS");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/DEPRESS", igm_command)) {
            if (lun.illness == 2) return 0;
            strcpy(igm.label, "/ENDCLASS");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/PARANOID", igm_command)) {
            if (lun.illness == 3) return 0;
            strcpy(igm.label, "/ENDCLASS");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/MALE", igm_command)) {
            if (lun.userid[0x8c] == 'M') return 0;
            strcpy(igm.label, "/ENDSEX");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/FEMALE", igm_command)) {
            if (lun.userid[0x8c] == 'F') return 0;
            strcpy(igm.label, "/ENDSEX");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/ADULT", igm_command)) {
#ifdef GCWINNT
            if (((unsigned char *)usaptr)[0xd4] >= adult_age) return 0;
#else
            if ((unsigned char)usaptr->age >= adult_age) return 0;
#endif
            strcpy(igm.label, "/ENDADULT");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/LEVEL:", igm_command)) {
            int lvl;
            strcpy(text1, midstring(igm_command, 7, 9));
            lvl = atol(text1);
            if (lvl >= 0) {
                if (lun.level >= lvl) return 0;
                strcpy(igm.label, "/ENDLEVEL");
                igm.mode = 1;
                return 2;
            } else {
                lvl = -lvl;
                if (lun.level <= lvl) return 0;
            }
            strcpy(igm.label, "/ENDLEVEL");
            igm.mode = 1;
            return 2;
        }
        if (sameto("/VAL", igm_command)) {
            setval(igm_command);
            return 0;
        }
        if (sameto("/IFVAL", igm_command)) {
            return ifval(igm_command);
        }
        if (sameto("/NEWS", igm_command)) {
            fseek(today_file, 0L, 2);
            if (sameto("/NEWS:", igm_command)) {
                strcpy(text1, midstring(igm_command, 6, strlen(igm_command)));
                strcpy(text2, text1);
                strcpy(text1, absolute(text2));
                strcat(text1, "`h`7`(");
                fprintf(today_file, "%s\n", text1);
            }
            if (sameto("/NEWSLINE", igm_command)) {
                fprintf(today_file, "%s\n", "`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
            }
            return 0;
        }
        if (sameto("/NOTIFY:", igm_command)) {
            user_online = instat((char *)&lun.userid, module_state);
            if (user_online != 0) {
                strcpy(text1, midstring(igm_command, 8, strlen(igm_command)));
                strcpy(text2, absolute(text1));
                strcat(text2, "`h`7`(");
                saystuff(text2, 2, -1);
            }
            return 0;
        }
        if (sameto("/INPUT", igm_command)) {
            strcpy(text1, "`&INPUT");
            if (sameto("/INPUT:", igm_command)) {
                strcpy(text1, midstring(igm_command, 7, 31));
            }
            igm.choices = 0L;
            strncpy(igm.str[7], absolute(text1), 25);
            return 5;
        }
        if (sameto("/STRIP", igm_command)) {
            stripit(igm_command);
            return 0;
        }
        if (sameto("/UCASE", igm_command)) {
            swapcase(igm_command, 1);
            return 0;
        }
        if (sameto("/LCASE", igm_command)) {
            swapcase(igm_command, 2);
            return 0;
        }
        if (sameto("/MCASE", igm_command)) {
            swapcase(igm_command, 3);
            return 0;
        }
        if (sameto("/OCASE", igm_command)) {
            swapcase(igm_command, 4);
            return 0;
        }
        if (sameto("/ALLTRIM", igm_command)) {
            dotrim(igm_command);
            return 0;
        }
        if (sameto("/COPY", igm_command)) {
            copyto(igm_command);
            return 0;
        }
        if (sameto("/STRING", igm_command)) {
            string_e(igm_command);
            return 0;
        }
        if (sameto("/MID", igm_command)) {
            string_mid(igm_command);
            return 0;
        }
        if (sameto("/SAMEAS", igm_command)) {
            return string_sameas(igm_command);
        }
        if (sameto("/INSIDE", igm_command)) {
            return string_inside(igm_command);
        }
        if (sameto("/SAMETO", igm_command)) {
            return string_beginswith(igm_command);
        }
        if (sameto("/SAMEND", igm_command)) {
            return string_endswith(igm_command);
        }
        if (sameto("/END", igm_command)) {
            return 0;
        }
    }
    if (*igm_command == ';') return 0;
    keep_colors = 1;
    printcolor(igm_command);
    keep_colors = 0;
    return 0;
}

#ifdef GCWINNT
/* Read the hospital's configuration file.
 * Original address: 0x0041527E.
 */
#else
/* Read the hospital's configuration file.
 * Original address: 0003:7AD2.
 */
#endif
void cnfload(void)
{
    if ((work_file = fopen("cwdlopts.dat", "r+t")) == 0)
        catastro("CWDLOPTS.DAT was not found. Please run the Lunatix INSTALL to create it.");
    if (feof(work_file)) catastro("Missing LINE 1 in CwdLopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(reg_sysop, text3, 59);
    if (feof(work_file)) catastro("Missing LINE 2 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(reg_bbs, text3, 59);
    if (feof(work_file)) catastro("Missing LINE 3 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(reg_code1, text3, 19);
    if (feof(work_file)) catastro("Missing LINE 4 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(reg_code2, text3, 19);
    if (feof(work_file)) catastro("Missing LINE 5 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(sysop_key, text3, 19);
    if (feof(work_file)) catastro("Missing LINE 6 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(hospital_name, text3, 39);
    if (feof(work_file)) catastro("Missing LINE 7 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    delete_days = (int)atol(text3);
    if (delete_days < 5) delete_days = 5;
    if (delete_days > 60) delete_days = 60;
    if (feof(work_file)) catastro("Missing LINE 8 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    max_players = (int)atol(text3);
    if (max_players < 25) max_players = 25;
    if (max_players > 500) max_players = 500;
    if (feof(work_file)) catastro("Missing LINE 9 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    mail_days = (int)atol(text3);
    if (mail_days < 2) mail_days = 2;
    if (mail_days > 10) mail_days = 10;
    if (feof(work_file)) catastro("Missing LINE 10 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    mail_limit = (int)atol(text3);
    if (mail_limit < 3) mail_limit = 3;
    if (mail_limit > 150) mail_limit = 150;
    if (feof(work_file)) catastro("Missing LINE 11 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    closet_fights = (int)atol(text3);
    if (closet_fights < 15) closet_fights = 15;
    if (closet_fights > 30) closet_fights = 30;
    if (feof(work_file)) catastro("Missing LINE 12 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    player_fights = (int)atol(text3);
    if (player_fights < 1) player_fights = 1;
    if (player_fights > 3) player_fights = 3;
    if (feof(work_file)) catastro("Missing LINE 13 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    show_promo = (int)atol(text3);
    if (show_promo < 0) show_promo = 0;
    if (show_promo > 1) show_promo = 1;
    if (feof(work_file)) catastro("Missing LINE 14 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    allow_winner = (int)atol(text3);
    if (allow_winner < 0) allow_winner = 0;
    if (allow_winner > 1) allow_winner = 1;
    if (feof(work_file)) catastro("Missing LINE 15 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text3, text1);
    color_key = text3[0];
    if (color_key != '+' && color_key != '~' && color_key != '|' &&
        color_key != '\\' && color_key != '_' && color_key != '<' &&
        color_key != '*' && color_key != '=')
        color_key = '`';
    if (feof(work_file)) catastro("Missing LINE 16 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    same_sex_flirts = (int)atol(text3);
    if (same_sex_flirts < 0) same_sex_flirts = 0;
    if (same_sex_flirts > 1) same_sex_flirts = 1;
    if (feof(work_file)) catastro("Missing LINE 17 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(activation_code, text3, 19);
    if (feof(work_file)) catastro("Missing LINE 18 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    adult_age = (int)atol(text3);
    if (adult_age < 0) delete_days = 0;
    if (adult_age > 199) delete_days = 199;
    if (feof(work_file)) catastro("Missing LINE 19 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    bonus_trips = (unsigned char)atol(text3);
    if (bonus_trips < 1) bonus_trips = 1;
    if (bonus_trips > 20) bonus_trips = 20;
    if (feof(work_file)) catastro("Missing LINE 20 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    strncpy(level_key, text3, 18);
    if (feof(work_file)) catastro("Missing LINE 21 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    cycle_threshold = (int)atol(text3);
    if (cycle_threshold < 1) cycle_threshold = 1;
    if (cycle_threshold > 20) cycle_threshold = 20;
    if (feof(work_file)) catastro("Missing LINE 22 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    show_reg_names = (int)atol(text3);
    if (show_reg_names < 0) show_reg_names = 0;
    if (show_reg_names > 1) show_reg_names = 1;
    if (feof(work_file)) catastro("Missing LINE 23 in cwdlopts. Delete cwdlopts.DAT and run INSTALL.");
    file_text = fgets(text1, 250, work_file);
    strcpy(text2, text1);
    strcpy(text3, absolute(text2));
    allow_transfers = (int)atol(text3);
    if (allow_transfers != 0 && allow_transfers != 1) allow_transfers = 0;
    fclose(work_file);
}

#ifdef GCWINNT
/* Show the configuration editor.
 * Original address: 0x00415CEC.
 */
#else
/* Show the configuration editor.
 * Original address: 0003:8B7F.
 */
#endif
void configedit(void)
{
 char a[16],b[16],c[16],d[16],e[16],f[16];
 strcpy(a,colorcode("`4NO",0));
 strcpy(b,a);strcpy(c,a);strcpy(d,a);strcpy(e,a);strcpy(f,a);
 if(show_promo) strcpy(a,"YES");
 if(allow_winner) strcpy(b,"YES");
 if(same_sex_flirts) strcpy(d,"YES");
 if(show_reg_names) strcpy(e,"YES");
 if(allow_transfers) strcpy(f,"YES");
 if(registered>0 && strlen(reg_sysop)>4 && strlen(reg_bbs)>4)
  strcpy(c,"YES");
 setmbk(main_msgs);
 prfmsg(67,c,reg_sysop,reg_bbs,reg_code1,reg_code2,sysop_key,hospital_name,
 delete_days,max_players,mail_days,mail_limit,closet_fights,player_fights,a,b,
 color_key,d,activation_code,adult_age,bonus_trips,level_key,cycle_threshold,e,f);
 rstmbk();
}

#ifdef GCWINNT
/* Explain the selected configuration field.
 * Original address: 0x00415EC0.
 */
#else
/* Explain the selected configuration field.
 * Original address: 0003:8DBC.
 */
#endif
void showeditcnf(int n)
{
 if(n==1) {
  printcolor("\n`3Enter the FIRST line of your Lunatix registration codes.\n");
  igm.input_max=59L;
 }
 if(n==2) {
  printcolor("\n`3Enter the SECOND line of your Lunatix registration codes.\n");
  igm.input_max=59L;
 }
 if(n==3) {
  printcolor("\n`3Enter the THIRD line of your Lunatix registration codes.\n");
  igm.input_max=15L;
 }
 if(n==4) {
  printcolor("\n`3Enter the FOURTH line of your Lunatix registration codes.\n");
  igm.input_max=15L;
 }
 if(n==5) {
  printcolor("\n`3Enter the KEY required to access SYSOP features such as this!\n");
  printcolor("`3Be careful here....\n");
  igm.input_max=19L;
 }
 if(n==6) {
  printcolor("\n`3Please enter the name of your Lunatix Hospital.\n");
  igm.input_max=39L;
 }
 if(n==7) {
  printcolor("\n`3This is the number of days to wait before deleting players who have not\n");
  printcolor("`3been playing. The default is `@15`3. Valid values are from `%5 `3to `%60`3.\n");
  igm.input_max=2L;
 }
 if(n==8) {
  printcolor("\n`3This is the maximum number of players Lunatix can store. The default\n");
  printcolor("`3is `@250`3. Valid values are from `%25 `3to `%500`3.\n");
  igm.input_max=3L;
 }
 if(n==9) {
  printcolor("\n`3The Player Mail file can get quite large. Mail is deleted as a player\n");
  printcolor("`3reads it, however unread mail will just pile up. Lunatix will auto-delete\n");
  printcolor("`3mail that has not been read after a certain amount of days. The default\n");
  printcolor("`3is `@5 `3days. Valid values are from `%2 `3to `%10`3.\n");
  igm.input_max=2L;
 }
 if(n==10) {
  printcolor("\n`3To prevent trouble-making players from purposely filling up the player\n");
  printcolor("`3mail files, a limit is imposed on the amount of mail lines each player\n");
  printcolor("`3may send per day. The default is `@50`3. Valid values are from `%3`3 to `%150`3.\n");
  igm.input_max=3L;
 }
 if(n==11) {
  printcolor("\n`3How many closet fights should a player start with each day?\n");
  printcolor("`3The default is `@20`3. Valid values are from `%15 `3to `%30`3.\n");
  igm.input_max=2L;
 }
 if(n==12) {
  printcolor("\n`3How many player fights should a player start with each day?\n");
  printcolor("`3The default is `@1`3. Valid values are from `%1 `3to `%3`3.\n");
  igm.input_max=1L;
 }
 if(n==13) {
  printcolor("\n`3Lunatix can show a `!promo `3ANSI each time a user logs on.\n");
  printcolor("`3Do you wish to show this ansi? `0Y`6=`2yes  `0N`6=`2no.\n");
  igm.input_max=1L;
 }
 if(n==14) {
  printcolor("\n`3Lunatix can be set to RESET after a player escapes at level 12 for\n");
  printcolor("`3the third time. This usually takes several months, and is a good goal for\n");
  printcolor("`3a player to `!beat `3the game and reset it. However this might not be\n");
  printcolor("`3desirable to you or the other players and can be disabled.\n");
  printcolor("`3Do you wish to allow a `!Winner? `0Y`6=`2yes  `0N`6=`2no.\n");
  igm.input_max=1L;
 }
 if(n==15) {
  printcolor("\n`3By default, the `%");
  prf("`");
  printcolor("`3 key is the Lunatix Color Code key.\n");
  printcolor("`3Other valid values are + ~~ | \\ _ < * =\n");
  igm.input_max=1L;
 }
 if(n==16) {
  printcolor("\n`3Players in Lunatix can post romantic notes to other players. By default,\n");
  printcolor("`3players are prevented from writing romantic notes to other players of\n");
  printcolor("`3the same sex. Do you wish to allow same-sex flirting? `0Y`6=`2yes  `0N`6=`2no.\n");
  igm.input_max=1L;
 }
 if(n==17) {
  printcolor("\n`3Enter the ACTIVATION line of your Lunatix registration codes.\n");
  igm.input_max=15L;
 }
 if(n==18) {
  printcolor("\n`3A LunScript (IGM) code can be used to block out younger users from some\n");
  printcolor("`3parts of IGM's (in case of adult material). What is the minimum age you\n");
  printcolor("`3wish to be allowed as ADULT if you run any \"adult\" IGM's? Valid ranges\n");
  printcolor("`3are from 0 (allow everybody in) to 199 (surely nobody is that old, and\n");
  printcolor("`3it will prevent everybody from accessing adult portions of IGM's. The\n");
  printcolor("`3default \"adult\" age is 18. `!Enter the minimum adult age.\n\n");
  printcolor("`7Note: Most IGM's will not even use this. This is only in case somebody\n");
  printcolor("`7writes one that *does* have adult material and you wish to run it.\n");
  igm.input_max=3L;
 }
 if(n==19) {
  printcolor("\n`3Users get FIVE normal IGM trips a day, during which they may earn money,\n");
  printcolor("`3experience, items, and so on. As an incentive to keep players in the game\n");
  printcolor("`3longer each day, they may use `!BONUS `3IGM trips, which are the same as\n");
  printcolor("`3normal trips, but you determine how many per day they will use. How many of\n");
  printcolor("`3these Bonus IGM trips do you wish to allow per day. `!1 `3to `!20`3.\n");
  igm.input_max=2L;
 }
 if(n==20) {
  printcolor("\n`3If you have REGISTERED your copy of Lunatix, you may wish to help offset\n");
  printcolor("`3the cost by having a key that a user must have to advance past level 5.\n");
  printcolor("`3this defaults to `!NORMAL `3so your demo or trial users would might be\n");
  printcolor("`3encouraged to buy time or pay to play. People WITHOUT this key will be not\n");
  printcolor("`3be able to advance past level 5 in the registered game. To turn this\n");
  printcolor("`3feature off and allow all players as normal, type `!DISABLE `3instead.\n");
  printcolor("`3What key must normal/paying players have?\n");
  igm.input_max=18L;
 }
 if(n==21) {
  printcolor("\n`3This option will set the IGM CYCLE threshold. Due to the way that WG\n");
  printcolor("`3operates, no long amount of time may be spent doing any one task by any\n");
  printcolor("`3one user. This option will determine how many lines of an IGM script to\n");
  printcolor("`3process before CYCLEing out to allow other users CPU time. Originally this\n");
  printcolor("`3was always just `!1`3 which makes IGM's run slower but allows other users\n");
  printcolor("`3ample CPU time. Due to opening and closing files rapidly, this in itself\n");
  printcolor("`3might cause an amount of lag. A higher number will allow more IGM script\n");
  printcolor("`3lines to be processed before any given CYCLE, but if too high, it will cause\n");
  printcolor("`3worse lag for other users. The default is a threshold of `!6 `3but any value\n");
  printcolor("`3from `71 `3to `720 `3is acceptable. The higher the number, the more IGM lines\n");
  printcolor("`3will be processed before calling CYCLE for other users.\n");
  igm.input_max=2L;
 }
 if(n==22) {
  printcolor("\n`3When lunatix is registered, users will see (at startup) a message\n");
  printcolor("`3that states Lunatix is REGISTERED to (sysop_name) of (bbs_name). Do\n");
  printcolor("`3you wish to supress this message so it just reads Lunatix is REGISTERED\n");
  printcolor("`3without showing the sysop name & bbs name as they appear in the codes?\n");
  printcolor("`3Use `%Y `3to show the SYSOP & BBS name if registered, or `%N`3 to supress it.\n");
  igm.input_max=1L;
 }
 if(n==23) {
  printcolor("\n`3When lunatix is registered, and when you enable this option, players\n");
  printcolor("`3will have the ability to transfer money to other players in the game.\n");
  printcolor("`3Because of cheating, you will probably NOT want to allow this! Because\n");
  printcolor("`3of requests for this option, it has been added though. Remember, even\n");
  printcolor("`3if enabled, it will only work if Lunatix has been registered.\n");
  printcolor("`3Use `%Y `3to allow Crazy Buck Transfers, or `%N`3 to not allow them.\n");
  igm.input_max=1L;
 }
 printcolor("\n`0Enter new value, or `#<ENTER> `0alone to abort.\n");
 printcolor("`8---`7---`%---`0> `2");
 memsave();
}

#ifdef GCWINNT
/* Apply an answer in the configuration editor.
 * Original address: 0x00416412.
 */
#else
/* Apply an answer in the configuration editor.
 * Original address: 0003:93DF.
 */
#endif
void changecnf(void)
{
    int n;
    unsigned char c;
    rstrin();
    strncpy(text1, input, igm.input_max);
    text1[igm.input_max] = 0;
    if (igm.mode == 1) strcpy(reg_sysop, text1);
    if (igm.mode == 2) strcpy(reg_bbs, text1);
    if (igm.mode == 3) strcpy(reg_code1, text1);
    if (igm.mode == 4) strcpy(reg_code2, text1);
    if (igm.mode == 5) strncpy(sysop_key, text1, 20);
    if (igm.mode == 6) strcpy(hospital_name, text1);
    if (igm.mode == 7) {
        n = atol(text1);
        if (n < 5) n = 5;
        if (n > 60) n = 60;
        delete_days = n;
    }
    if (igm.mode == 8) {
        n = atol(text1);
        if (n < 25) n = 25;
        if (n > 500) n = 500;
        max_players = n;
    }
    if (igm.mode == 9) {
        n = atol(text1);
        if (n < 2) n = 2;
        if (n > 10) n = 10;
        mail_days = n;
    }
    if (igm.mode == 10) {
        n = atol(text1);
        if (n < 3) n = 3;
        if (n > 150) n = 150;
        mail_limit = n;
    }
    if (igm.mode == 11) {
        n = atol(text1);
        if (n < 15) n = 15;
        if (n > 30) n = 30;
        closet_fights = n;
    }
    if (igm.mode == 12) {
        n = atol(text1);
        if (n < 1) n = 1;
        if (n > 3) n = 3;
        player_fights = n;
    }
    if (igm.mode == 13) {
        c = getyesno();
        if (c == 'Y') show_promo = 1;
        if (c == 'N') show_promo = 0;
    }
    if (igm.mode == 14) {
        c = getyesno();
        if (c == 'Y') allow_winner = 1;
        if (c == 'N') allow_winner = 0;
    }
    if (igm.mode == 15) {
        c = text1[0];
        if (c == '+' || c == '~' || c == '|' || c == 92 || c == '_' || c == '<' || c == '*' || c == '`' || c == '=') color_key = c;
    }
    if (igm.mode == 16) {
        c = getyesno();
        if (c == 'Y') same_sex_flirts = 1;
        if (c == 'N') same_sex_flirts = 0;
    }
    if (igm.mode == 17) strcpy(activation_code, text1);
    if (igm.mode == 18) {
        adult_age = atol(text1);
        if (adult_age < 0) adult_age = 0;
        if (adult_age > 199) adult_age = 199;
    }
    if (igm.mode == 19) {
        bonus_trips = atol(text1);
        if (bonus_trips < 1) bonus_trips = 1;
        if (bonus_trips > 20) bonus_trips = 20;
    }
    if (igm.mode == 20) strncpy(level_key, text1, 20);
    if (igm.mode == 21) {
        cycle_threshold = atol(text1);
        if (cycle_threshold < 1) cycle_threshold = 1;
        if (cycle_threshold > 20) cycle_threshold = 20;
    }
    if (igm.mode == 22) {
        c = getyesno();
        if (c == 'Y') show_reg_names = 1;
        if (c == 'N') show_reg_names = 0;
    }
    if (igm.mode == 23) {
        c = getyesno();
        if (c == 'Y') allow_transfers = 1;
        if (c == 'N') allow_transfers = 0;
    }
    registered = 0;
    two_user_license = 0;
    strcpy(text1, makecode(reg_sysop, 2, 4, 15));
    strcpy(text3, makecode(reg_bbs, 2, 4, 15));
    strcpy(text2, makecode(bbs_number, 2, 4, 15));
    if (sameas(reg_code1, text1) && sameas(reg_code2, text3) && sameas(activation_code, text2)) registered = getrandom(1, 9999);
    if (registered == 0) {
        strcpy(text3, makecode(reg_bbs, 3, 5, 17));
        strcpy(text1, makecode(reg_sysop, 3, 5, 17));
        strcpy(text2, makecode(bbs_number, 3, 5, 17));
        if (sameas(reg_code1, text1) && sameas(reg_code2, text3) && sameas(activation_code, text2)) {
            registered = getrandom(1, 9999);
            two_user_license = 1;
        }
    }
    memsave();
    usrptr->substt = 20;
    displayroom(lun.room);
    outprf(usrnum);
}

#ifdef GCWINNT
/* Write the hospital's configuration file.
 * Original address: 0x00416917.
 */
#else
/* Write the hospital's configuration file.
 * Original address: 0003:9AD5.
 */
#endif
void cnfsave(void)
{
    if ((work_file = fopen("cwdlopts.dat", "r+t")) == 0) catastro("cwdlopts.DAT could not be opened for CNF saving!");
    fprintf(work_file, "%s\n", reg_sysop);
    fprintf(work_file, "%s\n", reg_bbs);
    fprintf(work_file, "%s\n", reg_code1);
    fprintf(work_file, "%s\n", reg_code2);
    fprintf(work_file, "%s\n", sysop_key);
    fprintf(work_file, "%s\n", hospital_name);
    fprintf(work_file, "%d\n", delete_days);
    fprintf(work_file, "%d\n", max_players);
    fprintf(work_file, "%d\n", mail_days);
    fprintf(work_file, "%d\n", mail_limit);
    fprintf(work_file, "%d\n", closet_fights);
    fprintf(work_file, "%d\n", player_fights);
    fprintf(work_file, "%d\n", show_promo);
    fprintf(work_file, "%d\n", allow_winner);
    fprintf(work_file, "%c\n", color_key);
    fprintf(work_file, "%d\n", same_sex_flirts);
    fprintf(work_file, "%s\n", activation_code);
    fprintf(work_file, "%d\n", adult_age);
    fprintf(work_file, "%d\n", bonus_trips);
    fprintf(work_file, "%s\n", level_key);
    fprintf(work_file, "%d\n", cycle_threshold);
    fprintf(work_file, "%d\n", show_reg_names);
    fprintf(work_file, "%d\n", allow_transfers);
    fclose(work_file);
}

#ifdef GCWINNT
/* Assign a value to an IGM variable.
 * Original address: 0x00416B6D.
 */
#else
/* Assign a value to an IGM variable.
 * Original address: 0003:9E5D.
 */
#endif
void setval(char *p)
{
 int op=0;unsigned char n,m;int index,reference=0,slot=0;long value=0;
 if(sameto("/VAL",p) && strlen(p)>=7) {
 n=p[4];index=n-48;if(index<1)index=0;if(index>9)index=0;
 if(p[5]=='=')op=1;if(p[5]=='+')op=2;if(p[5]=='-')op=3;if(p[5]=='*')op=4;if(p[5]=='/')op=5;
 if(op) {
 strcpy(text1,midstring(p,6,50));
 if(sameto("VAL",text1) && strlen(text1)>=4) {
 m=text1[3];reference=m-48;if(reference<1)reference=0;if(reference>9)reference=0;
 } else if(sameto("CONVERT",text1) && strlen(text1)>=8) {
 if(text1[7]=='1')slot=1;
 if(text1[7]=='2')slot=2;
 if(text1[7]=='3')slot=3;
 if(text1[7]=='4')slot=4;
 if(text1[7]=='5')slot=5;
 if(text1[7]=='6')slot=6;
 op=6;
 } else value=atol(text1);
 }
 if(reference>=1 && reference<=9)value=igm.val[reference];
 if(op==1 && index>=1 && index<=9)igm.val[index]=value;
 if(op==2 && index>=1 && index<=9)igm.val[index]+=value;
 if(op==3 && index>=1 && index<=9)igm.val[index]-=value;
 if(op==4 && index>=1 && index<=9)igm.val[index]*=value;
 if(op==5 && index>=1 && index<=9)igm.val[index]/=value;
 if(op==6 && index>=1 && index<=9 && slot>=1 && slot<=6)igm.val[index]=atol(igm.str[slot]);
 }
}

#ifdef GCWINNT
/* Evaluate an IGM condition.
 * Original address: 0x00416DF6.
 */
#else
/* Evaluate an IGM condition.
 * Original address: 0003:A1E9.
 */
#endif
int ifval(char *text)
{
    unsigned char c;
    int op = 0;
#ifndef GCWINNT
    unsigned char digit;
#endif
    int n;
    int other = 0;
    int start = 8;
    long right = 0L;
    long left = 0L;
    int result = 0;
    if (sameto("/IFVAL", text) && strlen(text) >= 9) {
#ifdef GCWINNT
        c = text[6];
        n = c - 48;
#else
        digit = text[6];
        n = digit - 48;
#endif
        if (n < 1) n = 0;
        if (n > 9) n = 0;
        c = text[7];
        if (c == '=') op = 1;
        else if (c == '<') {
            c = text[8];
            if (c == '=') { op = 5; start = 9; }
            else if (c == '>') { op = 6; start = 9; }
            else op = 2;
        } else if (c == '>') {
            c = text[8];
            if (c == '=') { op = 4; start = 9; }
            else op = 3;
        }
        strcpy(text1, midstring(text, start, 18));
        if (sameto("VAL", text1) && strlen(text1) >= 4) {
            c = text1[3];
            other = c - 48;
            if (other < 1) other = 0;
            if (other > 9) other = 0;
        } else right = atol(text1);
        if (n >= 1 && n <= 9) left = igm.val[n];
        if (other >= 1 && other <= 9) right = igm.val[other];
        if (op == 1 && left == right) result = 1;
        if (op == 2 && left < right) result = 1;
        if (op == 3 && left > right) result = 1;
        if (op == 4 && left >= right) result = 1;
        if (op == 5 && left <= right) result = 1;
        if (op == 6 && left != right) result = 1;
        if (result != 0) return 0;
        sprintf(text1, "/ENDVAL%d", n);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    return 0;
}

#ifdef GCWINNT
/* Interpret an IGM random-number expression.
 * Original address: 0x0041701C.
 */
#else
/* Interpret an IGM random-number expression.
 * Original address: 0003:A4A1.
 */
#endif
int igmrand(char *text)
{
    int value;
    if (sameto("/RANDOM:", text)) {
        strcpy(text1, midstring(text, 8, 11));
        value = (int)atol(text1);
        value = getrandom(1, value);
        sprintf(text1, "/%dRANDOM", value);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    if (sameto("/RAND:", text)) {
        strcpy(text1, midstring(text, 6, 9));
        value = (int)atol(text1);
        value = getrandom(1, value);
        igm.val[1] = value;
        return 0;
    }
    return 0;
}

#ifdef GCWINNT
/* Copy text into the requested IGM variable.
 * Original address: 0x004170F1.
 */
#else
/* Copy text into the requested IGM variable.
 * Original address: 0003:A5A4.
 */
#endif
void copyto(char * text)
{
 char a[2],b[2];
 int x,y;
 a[0]=0; b[0]=0; a[1]=0; b[1]=0;
 if(strlen(text)>=9) {
  a[0]=text[5];b[0]=text[8];
  x=atol(a); y=atol(b);
  if(x>=1 && x<=6 && y>=1 && y<=6)
   strcpy(igm.str[y],igm.str[x]);
 }
}

#ifdef GCWINNT
/* Change the case of text in the requested way.
 * Original address: 0x0041716B.
 */
#else
/* Change the case of text in the requested way.
 * Original address: 0003:A642.
 */
#endif
void swapcase(char *text, int mode)
{
    char digit[2];
    int n;
    digit[0] = 0;
    digit[1] = 0;
    if (strlen(text) >= 7) {
        digit[0] = text[6];
        n = atol(digit);
        if (n >= 1 && n <= 6) {
            if (mode == 1) {
                strcpy(text1, ucase(igm.str[n]));
                strcpy(igm.str[n], text1);
            }
            if (mode == 2) {
                strcpy(text1, lcase(igm.str[n]));
                strcpy(igm.str[n], text1);
            }
            if (mode == 3) {
                strcpy(text1, mcase(igm.str[n]));
                strcpy(igm.str[n], text1);
            }
            if (mode == 4) {
                strcpy(text1, ocase(igm.str[n]));
                strcpy(igm.str[n], text1);
            }
        }
    }
}

#ifdef GCWINNT
/* Remove unwanted characters from IGM text.
 * Original address: 0x004172A0.
 */
#else
/* Remove unwanted characters from IGM text.
 * Original address: 0003:A7B5.
 */
#endif
void stripit(char *text)
{
    char digit[2];
    int n;
    digit[0] = 0;
    digit[1] = 0;
    if (strlen(text) >= 7) {
        digit[0] = text[6];
        n = atol(digit);
        if (n >= 1 && n <= 6) {
            strcpy(text1, removecolor(igm.str[n]));
            strcpy(igm.str[n], text1);
        }
    }
}

#ifdef GCWINNT
/* Evaluate an IGM string expression.
 * Original address: 0x00417311.
 */
#else
/* Evaluate an IGM string expression.
 * Original address: 0003:A847.
 */
#endif
void string_e(char *p)
{
 char n;
 if(strlen(p)<10)return;
 n=p[7]; strcpy(text1,midstring(p,9,33));
 strcpy(text2,absolute(text1));
 if(n=='1')strcpy(igm.str[1],text2);
 if(n=='2')strcpy(igm.str[2],text2);
 if(n=='3')strcpy(igm.str[3],text2);
 if(n=='4')strcpy(igm.str[4],text2);
 if(n=='5')strcpy(igm.str[5],text2);
 if(n=='6')strcpy(igm.str[6],text2);
}

#ifdef GCWINNT
/* Select part of an IGM string.
 * Original address: 0x004173EE.
 */
#else
/* Select part of an IGM string.
 * Original address: 0003:A953.
 */
#endif
void string_mid(char *s)
{
 char number[4];
 int i=1;
 int first;
 int last;
 if(strlen(s)>=5) {
 strcpy(text1,midstring(s,4,33));
 strcpy(text2,absolute(text1));
 number[2]=0;
 number[1]=0;
 number[0]=text2[0];
 if((unsigned char)text2[1]>='0' && (unsigned char)text2[1]<='9') {
  i++;
  number[1]=text2[1];
 }
 if(text2[i]==',') {
 first=atol(number);
 strcpy(number,midstring(text2,i+1,i+2));
 strcpy(text3,absolute(number));
 last=atol(text3)+first-1;
 strcpy(text1,midstring(igm.str[1],first-1,last-1));
 strncpy(igm.str[1],absolute(text1),25);
 }
 }
}

#ifdef GCWINNT
/* Test the end of an IGM string.
 * Original address: 0x0041750C.
 */
#else
/* Test the end of an IGM string.
 * Original address: 0003:AABF.
 */
#endif
int string_endswith(char *text)
{
    unsigned char digit;

    strcpy(text2, text);
    strcpy(text1, midstring(text2, 9, 33));
    strcpy(text2, absolute(text1));
    if (strlen(text) >= 10) {
        digit = text[7];
        strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        if (sameto("STRING1", text2)) strcpy(text2, igm.str[1]);
        if (sameto("STRING2", text2)) strcpy(text2, igm.str[2]);
        if (sameto("STRING3", text2)) strcpy(text2, igm.str[3]);
        if (sameto("STRING4", text2)) strcpy(text2, igm.str[4]);
        if (sameto("STRING5", text2)) strcpy(text2, igm.str[5]);
        if (sameto("STRING6", text2)) strcpy(text2, igm.str[6]);
        if (digit == '1') strcpy(text3, igm.str[1]);
        if (digit == '2') strcpy(text3, igm.str[2]);
        if (digit == '3') strcpy(text3, igm.str[3]);
        if (digit == '4') strcpy(text3, igm.str[4]);
        if (digit == '5') strcpy(text3, igm.str[5]);
        if (digit == '6') strcpy(text3, igm.str[6]);
        if (samend(text3, text2)) return 0;
        sprintf(text1, "/ENDSAMEND%c", digit);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    return 0;
}

#ifdef GCWINNT
/* Test the beginning of an IGM string.
 * Original address: 0x0041771F.
 */
#else
/* Test the beginning of an IGM string.
 * Original address: 0003:AD44.
 */
#endif
int string_beginswith(char *s)
{
    unsigned char digit;

    strcpy(text2, s);
    strcpy(text1, midstring(text2, 9, 33));
    strcpy(text2, absolute(text1));
    if (strlen(s) >= 10) {
        digit = s[7];
        strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        if (sameto("STRING1", text2)) strcpy(text2, igm.str[1]);
        if (sameto("STRING2", text2)) strcpy(text2, igm.str[2]);
        if (sameto("STRING3", text2)) strcpy(text2, igm.str[3]);
        if (sameto("STRING4", text2)) strcpy(text2, igm.str[4]);
        if (sameto("STRING5", text2)) strcpy(text2, igm.str[5]);
        if (sameto("STRING6", text2)) strcpy(text2, igm.str[6]);
        if (digit == '1') strcpy(text3, igm.str[1]);
        if (digit == '2') strcpy(text3, igm.str[2]);
        if (digit == '3') strcpy(text3, igm.str[3]);
        if (digit == '4') strcpy(text3, igm.str[4]);
        if (digit == '5') strcpy(text3, igm.str[5]);
        if (digit == '6') strcpy(text3, igm.str[6]);
        if (sameto(text2,text3)) return 0;
        sprintf(text1, "/ENDSAMETO%c", digit);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    return 0;
}

#ifdef GCWINNT
/* Find text within an IGM string.
 * Original address: 0x00417932.
 */
#else
/* Find text within an IGM string.
 * Original address: 0003:AFC9.
 */
#endif
int string_inside(char *text)
{
    unsigned char digit;

    strcpy(text2, text);
    strcpy(text1, midstring(text2, 9, 33));
    strcpy(text2, absolute(text1));
    if (strlen(text) >= 10) {
        digit = text[7];
        strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        if (sameto("STRING1", text2)) strcpy(text2, igm.str[1]);
        if (sameto("STRING2", text2)) strcpy(text2, igm.str[2]);
        if (sameto("STRING3", text2)) strcpy(text2, igm.str[3]);
        if (sameto("STRING4", text2)) strcpy(text2, igm.str[4]);
        if (sameto("STRING5", text2)) strcpy(text2, igm.str[5]);
        if (sameto("STRING6", text2)) strcpy(text2, igm.str[6]);
        if (digit == '1') strcpy(text3, igm.str[1]);
        if (digit == '2') strcpy(text3, igm.str[2]);
        if (digit == '3') strcpy(text3, igm.str[3]);
        if (digit == '4') strcpy(text3, igm.str[4]);
        if (digit == '5') strcpy(text3, igm.str[5]);
        if (digit == '6') strcpy(text3, igm.str[6]);
        if (samein(text2,text3)) return 0;
        sprintf(text1, "/ENDINSIDE%c", digit);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    return 0;
}

#ifdef GCWINNT
/* Compare two IGM strings.
 * Original address: 0x00417B45.
 */
#else
/* Compare two IGM strings.
 * Original address: 0003:B24E.
 */
#endif
int string_sameas(char *p)
{
    unsigned char digit;

    strcpy(text2, p);
    strcpy(text1, midstring(text2, 9, 33));
    strcpy(text2, absolute(text1));
    if (strlen(p) >= 10) {
        digit = p[7];
        strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
        if (sameto("STRING1", text2)) strcpy(text2, igm.str[1]);
        if (sameto("STRING2", text2)) strcpy(text2, igm.str[2]);
        if (sameto("STRING3", text2)) strcpy(text2, igm.str[3]);
        if (sameto("STRING4", text2)) strcpy(text2, igm.str[4]);
        if (sameto("STRING5", text2)) strcpy(text2, igm.str[5]);
        if (sameto("STRING6", text2)) strcpy(text2, igm.str[6]);
        if (digit == '1') strcpy(text3, igm.str[1]);
        if (digit == '2') strcpy(text3, igm.str[2]);
        if (digit == '3') strcpy(text3, igm.str[3]);
        if (digit == '4') strcpy(text3, igm.str[4]);
        if (digit == '5') strcpy(text3, igm.str[5]);
        if (digit == '6') strcpy(text3, igm.str[6]);
        if (sameas(text3,text2)) return 0;
        sprintf(text1, "/ENDSTRING%c", digit);
        strcpy(igm.label, text1);
        igm.mode = 1;
        return 2;
    }
    return 0;
}

#ifdef GCWINNT
/* Show the hospital's hall of fame.
 * Original address: 0x00417D58.
 */
#else
/* Show the hospital's hall of fame.
 * Original address: 0003:B4D3.
 */
#endif
void hallfame(void)
{
    prfmsg(69);
    if ((work_file = fopen("lun5data\\winners.txt", "rt")) == 0) {
        printcolor("`2>> `!Sad, Sad... nobody has WON yet....\n");
    } else {
        while (!(feof(work_file))) {
#ifdef GCWINNT
            strcpy(text3, "\0\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
            strcpy(text1, "\0\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
#else
            strcpy(text3, "\0\0\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
            strcpy(text1, "\0\0\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
#endif
            file_text = fgets(text1, 250, work_file);
            if (strlen(text1) > 5) {
                sprintf(text3, "%s\0", colorcode(text1, 0)); /* (sic) Explicit terminator preserves Borland string pooling. */
                printcolor(text3);
            }
        }
        fclose(work_file);
    }
    if (allow_winner) printcolor("\n`7Lunatix is in `!WINNER `7mode. Escape 3 times at level 12 to `3WIN.\n\n\n");
    else printcolor("\n`7Lunatix is in `!INFINITE `7mode. The game will `3not `7reset.\n\n\n");
    pressenter();
    outprf(usrnum);
}

#ifdef GCWINNT
/* List the patients in this room.
 * Original address: 0x00417E61.
 */
#else
/* List the patients in this room.
 * Original address: 0003:B60E.
 */
#endif
void whoishere(void)
{
    int room = lun.room, found = 0;
    if (issharedroom(room)) {
        printcolor("`2Others present: ");
        strcpy(text2, "");
        level_under = 1;
        while (level_under <= online_count) {
            if (!sameas(lun.id, online[level_under].key)) {
                strcpy(text1, online[level_under].userid);
                user_online = instat(text1, module_state);
                if (user_online != 0 && online[level_under].room == room) {
                    sprintf(text3, "%s`3%s", text2, online[level_under].name);
                    printcolor(text3);
                    found = 1;
                    strcpy(text2, "`2, ");
                }
            }
            level_under++;
        }
        if (!found) printcolor("`6nobody");
        printcolor("`2.\n");
    }
}

#ifdef GCWINNT
/* Build a terminal color sequence.
 * Original address: 0x00417F84.
 */
#else
/* Build a terminal color sequence.
 * Original address: 0003:B78C.
 */
#endif
char * makecolor(int forecode, int backcode, int attribute)
{
    int fg, bg, attr = -1;
    char a[5] = "", f[5] = "", b[5] = "";
    char *text = "            ";
    fg = foreground(forecode);
    bg = background(backcode);
    if (fg >= 0 && fg <= 7) { attr = attribute; fg = fg + 30; }
    if (fg >= 8 && fg <= 15) { attr = 1; fg = fg + 22; }
    if (bg >= 0 && bg <= 7) bg = bg + 40;
    if (attr >= 0) itoa(attr, a, 10);
    else { strcpy(a, " "); a[0] = 0; }
    if (fg >= 0) itoa(fg, f, 10);
    else { strcpy(f, " "); f[0] = 0; }
    if (bg >= 0) itoa(bg, b, 10);
    else { strcpy(b, " "); b[0] = 0; }
    text[0] = 27;
    text[1] = '[';
    text[2] = 0;
    strcat(text, a);
    if (strlen(a) && (strlen(f) || strlen(b))) strcat(text, ";");
    strcat(text, f);
    if (strlen(f) && strlen(b)) strcat(text, ";");
    strcat(text, b);
    strcat(text, "m");
    return text;
}

#ifdef GCWINNT
/* Select the foreground and background colors.
 * Original address: 0x00418144.
 */
#else
/* Select the foreground and background colors.
 * Original address: 0003:B9AD.
 */
#endif
void setcolor(int a,int b) { prf("%s",makecolor(a,b,0)); }

#ifdef GCWINNT
/* Look up a prompt in the message file.
 * Original address: 0x00418167.
 */
#else
/* Look up a prompt in the message file.
 * Original address: 0003:B9DA.
 */
#endif
char * prompt(int n)
{
    char *result = "                                                                                                                                                         ";
    char busy[10] = "[Busy] ";
    long value;
    strcpy(result, " ");
    if (hasstat(20) == 0) strcpy(busy, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    if (n == 7 || n == 18) {
        sprintf(text1, "%sPre-Play Command: [BXDYILVSC?]: ", busy);
        strcpy(result, text1);
    }
    if (n == 50) strcpy(result, "`2Do you wish to sell your Weapon? `%(Y/N)`$: ");
    if (n == 51) strcpy(result, "`2Do you wish to sell your Defense? `%(Y/N)`$: ");
    if (n == 52) strcpy(result, "`#Bribe the guard to let you in? `$(Y/N)`#: ");
    if (n == 55) {
        sprintf(text1, "`!%s `3has `!%s `3by the bed!\n`$Are you sure you wish to attack? (Y/N): `7", oth.name, lun.entry);
        strcpy(result, text1);
    }
    if (n == 60) {
        value = 5L * goldfromeach(lun.level);
        strcpy(text3, l2as(value));
        lun.counter = value;
        memsave();
        sprintf(text1, "`3The nurse smiles and says `!I can change your name for `^%s `!Crazy Bucks!\n`@Do you want to change your name? `5(Y/N)`#: ", text3);
        strcpy(result, text1);
    }
    if (n == 47) strcpy(result, "`!What do you wish to write in the daily news? `3(<enter> alone to exit)\n`@\376`@ ");
    if (n == 56) {
        setinputlen(75);
        sprintf(text1, "`!--`3 What do you wish to %s? `2ENTER to abort, `675 characters max!`3\n\376`! ", lun.entry);
        strcpy(result, text1);
    }
    if (n == 75) {
        setinputlen(75);
        if (lun.scan_mode == 1) sprintf(text1, "`!What sweet things do you wish to say? `7(ENTER alone to abort)`%:\n`2->`% ");
        if (lun.scan_mode == 2) sprintf(text1, "`!Please phrase your... ahem... invitation: `7(ENTER alone to abort)`%:\n`2->`% ");
        strcpy(result, text1);
    }
    if (n == 57) strcpy(result, "`9Using the `3POWERS `9of your `3MIND `9you prepare to project something.\n`0\376`% ");
    if (n == 76) strcpy(result, lun.search);
    if (n == 70) {
        lun.amount = goldfromeach(lun.level) * (long)(15 - lun.level);
        sprintf(text1, "`3--`! How much do you wish to borrow? `6(`@0`6 to `@%s`6)`9: ", l2as(lun.amount));
        strcpy(result, text1);
    }
    if (n == 83) {
        lun.amount = goldfromeach(oth.level) << 3;
        sprintf(text1, "`2--`0 Max Transfer Amount depends upon the OTHER player's level!\n`3--`! How much do you wish to transfer? `6(`@0`6 to `@%s`6)`9: ", l2as(lun.amount));
        strcpy(result, text1);
    }
    if (n == 71) {
        strcpy(text2, l2as(lun.counter));
        sprintf(text3, "`3--`! Okay with interest that would be... `$%s `!Crazy Bucks.\n`3-- Do it? `6(Y/N)`@: ", text2);
        strcpy(result, text3);
    }
    if (n == 84) {
        strcpy(text2, l2as(lun.counter));
        strcpy(text1, removecolor(oth.name));
        sprintf(text3, "`3--`! Transfer `0%s `!Crazy Bucks to `^%s`!? `6(Y/N)`@: ", text2, text1);
        strcpy(result, text3);
    }
    if (n == 77) strcpy(result, "`!Are you SURE you want to KILL yourself?\n`3You will be DELETED from the game!!!\n`7(Y/N) `$---> `7");
    return result;
}

#ifdef GCWINNT
/* Append a letter to the hospital mail file.
 * Original address: 0x004184FD.
 */
#else
/* Append a letter to the hospital mail file.
 * Original address: 0003:BE33.
 */
#endif
void writemail(char *first, char *second, char *text, int value)
{
    strcpy(mail.first, first);
    strcpy(mail.second, second);
    strncpy(mail.text, text, 78);
    mail.value = value;
    mail.is_read = 0;
    mail.age_days = 0;
    fseek(mail_file, 0L, 2);
    fwrite(&mail.first, 118, 1, mail_file);
}

#ifdef GCWINNT
/* Read the patient's next letter.
 * Original address: 0x0041856E.
 */
#else
/* Read the patient's next letter.
 * Original address: 0003:BEE4.
 */
#endif
void readmail(void)
{
    lun.return_step = usrptr->substt;
    lun.scan_start = 1;
    lun.scan_pos = 0L;
    lun.counter = 4L;
    lun.amount = 0L;
    prfmsg(53);
    outprf(usrnum);
    memsave();
    btuinj(usrnum, 240);
    usrptr->substt = 25;
}

#ifdef GCWINNT
/* Enter an IGM, optionally saving the return position.
 * Original address: 0x004185DF.
 */
#else
/* Enter an IGM, optionally saving the return position.
 * Original address: 0003:BF8E.
 */
#endif
void goigm(char *name, char *label, int save)
{
    memload();
    igm.mode = 0;
    igm.input_max = 0L;
    strcpy(igm.label, " ");
    igm.file_pos = 0L;
    igm.loop_pos = 0L;
    igm.resume_time = 0L;
    if (save) lun.igm_return_step = usrptr->substt;
    strcpy(lun.entry, name);
    if (save) removestat(13);
    if (save) lun.saved_room = lun.room;
    igm.fight_limit = 0L;
    cycle_lines = 0;
    if (strlen(label) > 1) {
        strncpy(igm.label, label, 12);
        igm.mode = 1;
    }
    if ((work_file = fopen(lun.entry, "rt")) == 0) {
        sprintf(text1, "\n`$Script file `^%s `$could not be found!\n", lun.entry);
        lun.room = lun.saved_room;
        printcolor(text1);
        prf("\n");
        pressenter();
        outprf(usrnum);
        usrptr->substt = 21;
    } else {
        fseek(work_file, igm.file_pos, 0);
        strcpy(line_buf, "  ");
        file_text = fgets(text1, 256, work_file);
        strcpy(line_buf, text1);
        if (!sameto("Lunatix IGM Script: ", line_buf)) {
            sprintf(text1, "\n`$Script file `^%s `$Is not a valid Lunatix IGM script!\n", lun.entry);
            printcolor(text1);
            prf("\n");
            pressenter();
            outprf(usrnum);
            usrptr->substt = lun.igm_return_step;
        } else {
            strcpy(text2, midstring(line_buf, 20, strlen(line_buf)));
            strcpy(text1, absolute(text2));
            strcpy(text3, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
            line_buf = strncat(text3, text1, 30);
            strcpy(text3, line_buf);
            saveonlinestat(4);
            igm.file_pos = ftell(work_file);
            fseek(work_file, 0L, 2);
            igm.file_end = ftell(work_file);
            fclose(work_file);
            memsave();
            btuinj(usrnum, 240);
            usrptr->substt = 27;
        }
    }
}

#ifdef GCWINNT
/* Place the patient back in the game.
 * Original address: 0x004188C1.
 */
#else
/* Place the patient back in the game.
 * Original address: 0003:C3BA.
 */
#endif
void begngame(void)
{
 memload();
 if(lun.idle_days && !lun.hits) {
  lun.hits=getmaxhits(lun.level);
  memsave();
 }
 if(!lun.mail_ready) {
  usrptr->substt=80;
  viewdaily(1);
 } else {
  usrptr->substt=79;
  prf("\033[2J");
  listonline();
  prf("\n");
  pressenter();
  outprf(usrnum);
 }
}

#ifdef GCWINNT
/* Reload the requested patient record and its file position.
 * Original address: 0x00418952.
 */
#else
/* Reload the requested patient record and its file position.
 * Original address: 0003:C46B.
 */
#endif
void reload(int which)
{
    memsave();
    if (which == 0) {
        fseek(save_file, lun.scan_pos, 0);
        read_size = fread(&lun.userid, 1, player_size, save_file);
    }
    if (which == 1) {
        fseek(save_file, oth.scan_pos, 0);
        read_size = fread(&oth.userid, 1, player_size, save_file);
    }
    memload();
}

#ifdef GCWINNT
/* Move the terminal cursor to a row and column.
 * Original address: 0x004189D9.
 */
#else
/* Move the terminal cursor to a row and column.
 * Original address: 0003:C545.
 */
#endif
void position(int row,int column) { sprintf(text1,"%c[%d;%dH",27,column,row); prf(text1); }

#ifdef GCWINNT
/* List the patients currently playing.
 * Original address: 0x00418A03.
 */
#else
/* List the patients currently playing.
 * Original address: 0003:C57D.
 */
#endif
void listonline(void)
{
    int n;
    int width;
    prfmsg(48);
    for (n = 1; n <= online_count; n++) {
        strcpy(text2, online[n].userid);
        strcpy(text3, online[n].name);
        user_online = instat(text2, module_state);
        if (user_online != 0) {
            strcpy(text1, "`#    ");
            if (online[n].sex == 'M') text1[1] = '9';
            text1[3] = online[n].sex;
            printcolor(text1);
            width = strlen(text3) - strlen(removecolor(text3)) + 24;
            strcpy(text1, pad(text3, width));
            printcolor("`$");
            printcolor(text1);
            strcpy(text1, pad(online[n].time, 11));
            printcolor("`2");
            printcolor(text1);
            strcpy(text1, prefix(l2as((long)online[n].level), 3));
            printcolor("`!");
            printcolor(text1);
            printcolor("   `3");
            strcpy(text1, whereat(online[n].room));
            if (strlen(online[n].status) > 1) strcpy(text1, online[n].status);
            printcolor(text1);
            prf("\n");
        }
    }
    prf("\n");
}

#ifdef GCWINNT
/* Check whether a character is a vowel.
 * Original address: 0x00418BE3.
 */
#else
/* Check whether a character is a vowel.
 * Original address: 0003:C7F6.
 */
#endif
int isvowel(char c) { int found=0; if(c=='a'||c=='A'||c=='e'||c=='E'||c=='i'||c=='I'||c=='o'||c=='O'||c=='u'||c=='U') found=1; return found; }

#ifdef GCWINNT
/* Check a proposed patient name.
 * Original address: 0x00418C1C.
 */
#else
/* Check a proposed patient name.
 * Original address: 0003:C831.
 */
#endif
int validatename(char *text)
{
    char character[2];
    int i, result = 0;
    strcpy(text1, removecolor(text));
    character[1] = 0;
    color_buf[0] = 0;
    for (i = 0; i < strlen(text1); i++) {
        character[0] = text1[i];
        if (character[0] == '`' || character[0] == color_key)
            i++;
        else if (character[0] == ' ')
            result = 1;
        else
            strcat(color_buf, character);
    }
    if (strlen(color_buf) < 2) result = 2;
    return result;
}

#ifdef GCWINNT
/* Append a maintenance or error marker to the hospital log.
 * Original address: 0x00418CB2.
 */
#else
/* Append a maintenance or error marker to the hospital log.
 * Original address: 0003:C90A.
 */
#endif
void tag(int reason)
{
    if ((work_file = fopen("CwdLErr0.log", "r+t")) == 0) catastro("Error Log CWDLERR0.LOG could not be used for Tagging!!!");
    fseek(work_file, 0L, 2);
#ifdef GCWINNT
    sprintf(text1, "%s  %s  Lunatix Version %s\n", ncdate(today()), nctime(now()), version);
#else
    sprintf(text1, "%s  %s  Lunatix Version %s\n", ncdate(today()), nctime(now()), game_version);
#endif
    fprintf(work_file, "-----------------------------------------------------------------------\n");
    fprintf(work_file, text1);
    if (reason == 0) fprintf(work_file, "CWDLERR LOG file initialize successfully! No problem to report yet.\n");
    if (reason == 1) {
        fprintf(work_file, "Problem: Attempted to MemSave() write to VDAPTR when inappropriate!\n");
        sprintf(text1, "STATE: %d  SUBSTT: %d  User: %s\n", usrptr->state, usrptr->substt, usaptr);
        fprintf(work_file, text1);
    }
    if (reason == 2) {
        fprintf(work_file, "Problem: Attempted to MemLoad() read from VDAPTR when inappropriate!\n");
        sprintf(text1, "STATE: %d  SUBSTT: %d  User: %s\n", usrptr->state, usrptr->substt, usaptr);
        fprintf(work_file, text1);
    }
    if (reason == 3) fprintf(work_file, "MAINT: Begin News Maintenance\n");
    if (reason == 4) fprintf(work_file, "MAINT: Begin Player Maintenance\n");
    if (reason == 5) fprintf(work_file, "MAINT: Inappropriate byte count in cwdlsave.dat!\n");
    if (reason == 6) fprintf(work_file, "MAINT: cwdlsave.dat read successfully\n");
    if (reason == 7) fprintf(work_file, "MAINT: Player Maintenance completed\n");
    if (reason == 8) fprintf(work_file, "MAINT: Begin Creating Player Backup Files\n");
    if (reason == 9) fprintf(work_file, "MAINT: Begin Mail Maintenance\n");
    if (reason == 10) fprintf(work_file, "MAINT: Begin Mail File Backup\n");
    if (reason == 11) fprintf(work_file, "MAINT: Begin Error Log File Backups\n");
    if (reason == 12) fprintf(work_file, "MAINT: Routine Completed\n");
    fclose(work_file);
}

#ifdef GCWINNT
/* Pick and display a title screen.
 * Original address: 0x00418EF9.
 */
#else
/* Pick and display a title screen.
 * Original address: 0003:CC49.
 */
#endif
void showtitle(void)
{
    int message;
    message = getrandom(0, 53);
    if (message + 1 >= 54) message = 53;
    setmbk(title_msgs);
    prfmsg(message);
    rstmbk();
}

#ifdef GCWINNT
/* Make the four-character code used by the game.
 * Original address: 0x00418F2F.
 */
#else
/* Make the four-character code used by the game.
 * Original address: 0003:CC9C.
 */
#endif
char * newcode(void)
{
    char code[5];
    int i;
    for (i = 0; i <= 3; i++) code[i] = '2' - getrandom(1, 2);
    code[4] = 0;
    strcpy(color_buf, code);
    return color_buf;
}

#ifdef GCWINNT
/* Add this patient to the online list.
 * Original address: 0x00418F72.
 */
#else
/* Add this patient to the online list.
 * Original address: 0003:CD04.
 */
#endif
void addonline(void)
{
    char *trimmed;
    char *text = "                                                                  ";
    user_online = instat(lun.userid, module_state);
    if (user_online != 0) {
        stzcpy(text2, spr("\n`@-=-=- `!%s`3 just `#WOKE UP `3from a long sleep!", lun.name), 275);
        saystuff(text2, 1, -1);
    }
    strcpy(text, lun.id);
    trimmed = skpwht(text);
    if (strlen(trimmed) == 0) {
        strcpy(text1, l2as((long)today()));
        strcat(text1, l2as((long)now()));
        strcpy(lun.id, text1);
    }
    lun.userid[50] = 0;
    online_count++;
    strcpy(online[online_count].userid, lun.userid);
    strcpy(online[online_count].name, lun.name);
    strcpy(online[online_count].key, lun.id);
    strcpy(online[online_count].status, "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    online[online_count].level = lun.level;
    online[online_count].sex = lun.userid[140];
    online[online_count].busy = hasstat(20);
    memsave();
    strcpy(online[online_count].time, make_time());
    saveonlinestat(1);
    givestat(9);
    memsave();
    savegame(0);
}

#ifdef GCWINNT
/* Look up a monster's name.
 * Original address: 0x00419120.
 */
#else
/* Look up a monster's name.
 * Original address: 0003:CF4A.
 */
#endif
char * monstername(int n)
{
 char result[60];
 strcpy(result,"Error: Undefined!");
 sprintf(text2,"lun5data\\LUNMON%d.TXT",n);
 strcpy(text1,randomline(text2));
 strcpy(result,absolute(text1));
 strcpy(color_buf,result);
 return color_buf;
}

#ifdef GCWINNT
/* Roll a number between the supplied limits.
 * Original address: 0x00419198.
 */
#else
/* Roll a number between the supplied limits.
 * Original address: 0003:CFE5.
 */
#endif
int getrandom(int low,int high) { if(low>high) return 0; if(low==0 && high==0) return 0; return rand()%(high+1-low)+low; }

#ifdef GCWINNT
/* Remove control characters from the text.
 * Original address: 0x004191CA.
 */
#else
/* Remove control characters from the text.
 * Original address: 0003:D021.
 */
#endif
char * absolute(char *p)
{
 unsigned char pair[2]; pair[1]=0; color_buf[0]=0;
 while(*p) { pair[0]=*p; if(pair[0]>=32) strcat(color_buf,pair); p++; }
 return color_buf;
}

#ifdef GCWINNT
/* Strip game color codes from text.
 * Original address: 0x0041920C.
 */
#else
/* Strip game color codes from text.
 * Original address: 0003:D08B.
 */
#endif
char * removecolor(char *p)
{
 unsigned char pair[2]; pair[1]=0; color_buf[0]=0;
 while(*p) { pair[0]=*p; if(strlen(color_buf)>240) return color_buf;
 if(pair[0]!='`' && pair[0]!=color_key) strcat(color_buf,pair); else p++;
 p++; }
 return color_buf;
}

#ifdef GCWINNT
/* Scale a long value by a random factor.
 * Original address: 0x0041926B.
 */
#else
/* Scale a long value by a random factor.
 * Original address: 0003:D124.
 */
#endif
long getlongvalue(long amount,float low,float high)
{
 int first;
 int last;
 int selected;
 float factor;
 first=low*100.0f;
 last=high*100.0f;
 selected=getrandom(first,last);
#ifdef GCWINNT
 factor=selected*0.01L;
#else
 factor=selected/100.0f;
#endif
 return amount*factor;
}

#ifdef GCWINNT
/* Scale an integer value by a random factor.
 * Original address: 0x004192CB.
 */
#else
/* Scale an integer value by a random factor.
 * Original address: 0003:D195.
 */
#endif
int getvalue(int a,float b,float c)
{
#ifdef GCWINNT
 float x=0,y=0,z=0;
#else
 float x,y,z;
#endif
 int ret;
 int range;
 if(a<=0) return 0;
 if(a<=2) return getrandom(0,1);
 x=a*b;
 y=a*c;
 z=y-x;
 if(z<0) z=-z;
 range=(int)z;
 ret=getrandom(0,range-1)+(int)x;
 return ret;
}

#ifdef GCWINNT
/* Send speech to the other patients who can hear it.
 * Original address: 0x00419357.
 */
#else
/* Send speech to the other patients who can hear it.
 * Original address: 0003:D240.
 */
#endif
void saystuff(char *text, int mode, int room)
{
    int i, sent = 0, busy = 0;
    char copy[502];
    strcpy(text3, "");
    strncpy(copy, colorcode(text, 0), 500);
    if (mode == 0) {
        sprintf(text3, "\n`4--`@--`7--`^-- %s`h`('s `3voice speaks to everyone's mind: `$", lun.name);
        if (lun.hits <= 0 && lun.room > 0)
            sprintf(text3, "\n`8--`7----`^-- `7The `8ghostly `7voice of `4%s`h`( `7whispers to everyone: `$", lun.name);
    }
    if (strlen(text) < 1) printcolor("`2Your mind is much too weak. You can't concentrate `6(nothing sent)`$\n");
    else {
        for (i = 1; i <= online_count; i++) {
            if (!sameas(lun.id, online[i].key)) {
                strcpy(text1, online[i].userid);
                user_online = instat(text1, module_state);
                if (user_online == 0 && onsysn(online[i].userid, 1) == 1 && othusp->state == module_state && othkey(sysop_key)) {
                    if ((online[i].room == room || room == -1) && online[i].busy == 0) {
                        if (mode == 2) prf("%c", 13);
                        printcolor(text3);
                        prf("%s", copy);
                        prf("%c", 13);
                        btuxmn(othusn, prfbuf);
                        target_user=usroff(othusn); target_user->flags|=INJOIP;
                        clrprf();
                    }
                }
                if (user_online != 0 && (online[i].room == room || room == -1)) {
                    if (online[i].busy == 0) {
                        if (mode == 2) prf("%c", 13);
                        printcolor(text3);
                        prf("%s", copy);
                        prf("%c", 13);
                        btuxmn(othusn, prfbuf);
                        target_user=usroff(othusn); target_user->flags|=INJOIP;
                        clrprf();
                        sent++;
                    } else busy++;
                }
            }
        }
        if (mode == 0) {
            if (busy) {
                sprintf(text1, "\n`8There were `7%d `8patient(s) who were BUSY and didn't hear you.", busy);
                printcolor(text1);
            }
            if (sent == 0) prfmsg(45);
            else if (sent == 1) printcolor("\n`3Your reach out with your mind and speak!\n\n");
            else {
                sprintf(text1, "\n`3Your wisdom touched the minds of `!%d `3other patients!\n\n", sent);
                printcolor(text1);
            }
        }
    }
}

#ifdef GCWINNT
/* Explain that both licensed player slots are already occupied.
 * Original address: 0x0041968B.
 */
#else
/* Explain that both licensed player slots are already occupied.
 * Original address: 0003:D5EA.
 */
#endif
void showstart78(void)
{
 printcolor("\033[2J\n\n");
 printcolor("`4    -------------------------------------------------\n");
 printcolor("`4      `7Dr Hammer notices you wake up. Why is he\n");
 printcolor("`4      `7standing here over your bed, you wonder? He\n");
 printcolor("`4      `7gives you a shot of some sort of sedative,\n");
 printcolor("`4      `7and it puts you back to sleep. `8Zzzz `7Zzzz\n");
 printcolor("`4    -------------------------------------------------\n\n");
 printcolor("`3      `3Lunatix is registered for only TWO USERS awake\n");
 printcolor("`3      `3at any one time, and two players are already\n");
 printcolor("`3      `3playing. To have more than 2 players in the\n");
 printcolor("`3      `3game at once, your sysop must buy an UPGRADED\n");
 printcolor("`3      `3registration code to allow UNLIMITED users.\n\n");
 printcolor("`2             Please Try Again `0Later `2to play.\n\n\n");
 pressenter();
 outprf(usrnum);
}

#ifdef GCWINNT
/* Send a private message to another patient.
 * Original address: 0x0041974F.
 */
#else
/* Send a private message to another patient.
 * Original address: 0003:D6A7.
 */
#endif
void whisper(char *who,char *text)
{
 char gender[6];
 char sex;
 int i;
 int count=0;
 int user=0;
 int mode=0;
 char message[502];
 char name[30];
 char original[256];
 strcpy(original,who);
 strcpy(text3,removecolor(who));
 for(i=1;i<=online_count;i++) {
  if(sameto(text3,removecolor(online[i].name))) {
   strcpy(text1,online[i].userid);
   user_online=instat(text1,module_state);
   if(user_online!=0) {
    user=othusn;
    sex=online[i].sex;
    strcpy(name,online[i].name);
    mode=online[i].busy;
    count++;
   }
  }
 }
 if(count==1 && mode==0) {
  sprintf(message,"\n`4From `@%s`h`( `4(Whispered)`7: `d`^%s`h`3",lun.name,text);
  printcolor(message);
  prf("%c",13);
  btuxmn(user,prfbuf);
  target_user=usroff(user); target_user->flags|=INJOIP;
  clrprf();
 }
 if(count<=0) {
  sprintf(text3,"`7Sorry, but `^%s`h`( `7does not match anybody in the game.\n",original);
  printcolor(text3);
 } else if(count==1) {
  if(mode==0)sprintf(text1,"\n`3You whisper to `!%s`h`('s `3mind only.\n\n",name);
  else {
   strcpy(gender,hisher(sex));
   sprintf(text1,"\n`7Sorry. `^%s`h`( `7has %s Lun`$BUSY `7on right now.\n\n",name,gender);
  }
  printcolor(text1);
 } else {
  sprintf(text3,"`7Sorry, `^%s `7matches more than one patient. Whisper not sent.\n",original);
  printcolor(text3);
 }
}

#ifdef GCWINNT
/* Deliver text to the named online patient.
 * Original address: 0x0041996D.
 */
#else
/* Deliver text to the named online patient.
 * Original address: 0003:D901.
 */
#endif
void direct(char *who,char *text,int room)
{
 int i;
 int count=0;
 int user=0;
 int mode=0;
 char sex;
 char gender[6];
 char message[502];
 char original[256];
 char name[30];
 (void)room; /* (sic) Keep BCC local/register weighting. */
 strcpy(original,who);
 strcpy(text3,removecolor(who));
 for(i=1;i<=online_count;i++) {
  if(sameto(text3,removecolor(online[i].name))) {
   strcpy(text1,online[i].userid);
   user_online=instat(text1,module_state);
   if(user_online!=0 && online[i].room==room) {
    user=othusn;
    mode=online[i].busy;
    sex=online[i].sex;
    strcpy(name,online[i].name);
    count++;
   }
  }
 }
 if(count==1) {
  for(i=1;i<=online_count;i++) {
   if(online[i].room==room) {
    strcpy(text1,online[i].userid);
    user_online=instat(text1,module_state);
    if(user_online!=0 && othusn!=usrnum && othusn!=user && online[i].busy==0) {
     sprintf(message,"\n`!%s`h`( `3(`9to %s`h`(`3)`7: `6%s`h`3",lun.name,name,text);
     printcolor(message);
     prf("%c",13);
     btuxmn(othusn,prfbuf);
     target_user=usroff(othusn); target_user->flags|=INJOIP;
     clrprf();
    }
   }
  }
  if(mode==0) {
   sprintf(message,"\n`!%s`h`( `3(`9to YOU`3)`7: `6%s`h`3",lun.name,text);
   printcolor(message);
   prf("%c",13);
   btuxmn(user,prfbuf);
   target_user=usroff(user); target_user->flags|=INJOIP;
   clrprf();
   sprintf(text1,"\n`4....directed to %s`4.\n\n",name);
   printcolor(text1);
  } else {
   strcpy(gender,hisher(sex));
   sprintf(text1,"\n`7Sorry. `^%s`h`( `7has %s Lun`$BUSY `7on right now.\n\n",name,gender);
   printcolor(text1);
  }
 } else if(count<=0) {
  sprintf(text3,"`7Sorry, but `^%s`h`( `7does not match anybody in here.\n",original);
  printcolor(text3);
 } else {
  sprintf(text3,"`7Sorry, `^%s`h`( `7matches more than one patient. Nothing said.\n",original);
  printcolor(text3);
 }
}

#ifdef GCWINNT
/* Clear the pending game-won flag.
 * Original address: 0x00419CC1.
 */
#else
/* Clear the pending game-won flag.
 * Original address: 0003:DCB0.
 */
#endif
void game_just_won(void) { game_won=0; }

#ifdef GCWINNT
/* Announce the winner to the other patients.
 * Original address: 0x00419CCB.
 */
#else
/* Announce the winner to the other patients.
 * Original address: 0003:DCC1.
 */
#endif
void notifywin(void)
{
    strcpy(text1, colorcode(last_player, 0));
    prfmsg(75, text1, hospital_name, text1, last_time);
    pressenter();
}

#ifdef GCWINNT
/* Format today's date for the game files.
 * Original address: 0x00419D0C.
 */
#else
/* Format today's date for the game files.
 * Original address: 0003:DD13.
 */
#endif
char * make_date(void) { strcpy(color_buf,ncdate(today())); return color_buf; }

#ifdef GCWINNT
/* Format the current time for the game files.
 * Original address: 0x00419D2D.
 */
#else
/* Format the current time for the game files.
 * Original address: 0003:DD52.
 */
#endif
char * make_time(void)
{
 char hour[6];
 char suffix[6];
 int h;
 char time[30];
 char result[30];
 strcpy(result,"         ");
 strcpy(time,nctime(now()));
 hour[0]=time[0];
 hour[1]=time[1];
 hour[2]=0;
 strcpy(suffix,"AM");
 h=atol(hour);
 if(h>=12) strcpy(suffix,"PM");
 if(h>12) h-=12;
 if(h==0) h=12;
 sprintf(result,"%s:%c%c %s",l2as((long)h),(unsigned char)time[3],(unsigned char)time[4],suffix);
 suffix[0]=0;
 time[0]=0;
 strcpy(color_buf,result);
 return color_buf;
}

#ifdef GCWINNT
/* Describe an action and its result to the room.
 * Original address: 0x00419DFF.
 */
#else
/* Describe an action and its result to the room.
 * Original address: 0003:DE50.
 */
#endif
void action(char *text, char *message, char *success)
{
    char small[6];
    char gender;
    int n, count = 0, target = 0, state = 0;
    char output[502], name[30], original[256], stripped[256];
    strcpy(original, text);
    strcpy(stripped, removecolor(text));
    for (n = 1; n <= online_count; n++) {
        if (sameto(stripped, removecolor(online[n].name))) {
            strcpy(text1, online[n].userid);
            user_online = instat(text1, module_state);
            if (user_online != 0) {
                target = othusn;
                gender = online[n].sex;
                strcpy(name, online[n].name);
                state = online[n].busy;
                count++;
            }
        }
    }
    if (count == 1 && state == 0) {
        printcolor("\n`8*`7**`%*> `$");
        printcolor(lun.name);
        printcolor("`h`7`( ");
        sprintf(output, "`3%s`h`3`(", message);
        printcolor(output);
        prf("\n");
        btuxmn(target, prfbuf);
        target_user=usroff(target); target_user->flags|=INJOIP;
        clrmlt();
    }
    if (count <= 0) {
        sprintf(stripped, "`7Sorry, but `^%s`h`( `7does not match anybody in the game.\n", original);
        printcolor(stripped);
    } else if (count == 1) {
        if (state == 0) strcpy(text1, success);
        else {
            strcpy(small, hisher(gender));
            sprintf(text1, "\n`7Sorry. `^%s`h`( `7has %s Lun`$BUSY `7on right now.\n\n", name, small);
        }
        printcolor(text1);
    } else {
        sprintf(stripped, "`7Sorry, `^%s `7matches more than one patient. Action not sent.\n", original);
        printcolor(stripped);
    }
}
