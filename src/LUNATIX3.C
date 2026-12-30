#include "lunatix.h"

#ifdef GCWINNT
/* Handle the patient's social action command.
 * Original address: 0x0041A03C.
 */
#else
/* Handle the patient's social action command.
 * Original address: 0004:0000.
 */
#endif
int getaction(void)
{
 if(margc<2) return 0;
 if(sameas(margv[0],"KISS")) {
  strcpy(text2,"`^just `@K`4i`@s`4s`@e`4d `7you!");
  strcpy(text3,"`4.....`9 kiss kiss kiss!\n");
  return 1;
 }
 if(sameas(margv[0],"CLAP")) {
  strcpy(text2,"`^is `!clapping `^in sheer `!admiration `^for you!");
  strcpy(text3,"`4.....`9 Kudos! Good going!\n");
  return 1;
 }
 if(sameas(margv[0],"HOWDY")) {
  strcpy(text2,"`^with the tip of a hat says `$Howdy `^to you.");
  strcpy(text3,"`4.....`9 Howdy partner...\n");
  return 1;
 }
 if(sameas(margv[0],"LOVE")) {
  strcpy(text2,"`^is in `4\003\003\003`@LOVE`4\003\003\003 `^with you!");
  strcpy(text3,"`4.....`9 Do they feel the same way?\n");
  return 1;
 }
 if(sameas(margv[0],"WINK")) {
  strcpy(text2,"`^gives you a quick ```9=`3``wink```9=`7");
  strcpy(text3,"`4.....`9 Something in your eye?\n");
  return 1;
 }
 if(sameas(margv[0],"IGM1")) {
  strcpy(text2,"`^says to you `0WHOA! This IGM ```$RULES!!!```^.");
  strcpy(text3,"`4.....`9 Found a winner, eh?.\n");
  return 1;
 }
 if(sameas(margv[0],"IGM2")) {
  strcpy(text2,"`^is off to the `9elevator `^to explore some `3IGM's`^.");
  strcpy(text3,"`4.....`9 Have fun!\n");
  return 1;
 }
 if(sameas(margv[0],"ANNOY")) {
  strcpy(text2,"`^is trying hard to `7annoy `3you.");
  strcpy(text3,"`4.....`9 Think it's working?\n");
  return 1;
 }
 if(sameas(margv[0],"GOBUSY")) {
  strcpy(text2,"`^is gonna turn on `#L`5un`#B`5usy `^for a while...");
  strcpy(text3,"`4.....`9 Tired of the talk, eh?\n");
  return 1;
 }
 if(sameas(margv[0],"BEHAVE")) {
  strcpy(text2,"`^wishes you would learn to `@BEHAVE yourself`^!!!");
  strcpy(text3,"`4.....`9 Yeah! Behave!\n");
  return 1;
 }
 if(sameas(margv[0],"OIC")) {
  strcpy(text2,"`^turns to you, raises an `$eyebrow`^, and says `#O I C`^.");
  strcpy(text3,"`4.....`9 Making sense to you yet?\n");
  return 1;
 }
 if(sameas(margv[0],"FIRE")) {
  strcpy(text2,"`^is playing with `4*```@fire```4* `^again.");
  strcpy(text3,"`4.....`9 You're gonna get burned...\n");
  return 1;
 }
 if(sameas(margv[0],"WAVE")) {
  strcpy(text2,"`^is `2w`0a`2v`0i`2n`0g `^to you.");
  strcpy(text3,"`4.....`9 buh-bye! Seeya! Toodles! Adios! Hasta la vista! Bon-voy'ahgeee.\n");
  return 1;
 }
 if(sameas(margv[0],"SNICKER")) {
  strcpy(text2,"`^is snickering `4devilishly `^at `3you`^.");
  strcpy(text3,"`4.....`9 Heh heh heh heh.\n");
  return 1;
 }
 if(sameas(margv[0],"NERD")) {
  strcpy(text2,"`^looks at you and says `3Ha ha ha! `!YOU NERD!");
  strcpy(text3,"`4.....`9 Pocket protecter and all? Wow.\n");
  return 1;
 }
 if(sameas(margv[0],"BABEH")) {
  strcpy(text2,"`^grins, winks, and says `$Heh... Babeh!");
  strcpy(text3,"`4.....`9 That's what Wyndo always says!\n");
  return 1;
 }
 if(sameas(margv[0],"COMFORT")) {
  strcpy(text2,"`^is `0comforting `^you in your time of `2need`^.");
  strcpy(text3,"`4.....`9 You're so caring.\n");
  return 1;
 }
 if(sameas(margv[0],"HUG")) {
  strcpy(text2,"`^is giving you a warm HUG!");
  strcpy(text3,"`4.....`9 Aren't you a sweetie!\n");
  return 1;
 }
 if(sameas(margv[0],"ACK")) {
  strcpy(text2,"`^turns to you in bewilderment and exclaims ```$ACK`^``!");
  strcpy(text3,"`4.....`9 Ack ack ack!\n");
  return 1;
 }
 if(sameas(margv[0],"GROWL")) {
  strcpy(text2,"`^is `$growling `0angrily `^at you!");
  strcpy(text3,"`4.....`9 Such a temper...\n");
  return 1;
 }
 if(sameas(margv[0],"GESTURE")) {
  strcpy(text2,"`^just made an `#Obscene Jesture `^at you!!");
  strcpy(text3,"`4.....`9 How rude!\n");
  return 1;
 }
 if(sameas(margv[0],"LEAVE")) {
  strcpy(text2,"`^thinks you should just leave the game. Now. `9NOW!");
  strcpy(text3,"`4.....`9 You really think they'll do it?\n");
  return 1;
 }
 if(sameas(margv[0],"DANCE")) {
  strcpy(text2,"`^begins to `2dance `0crazily `^with you!");
  strcpy(text3,"`4.....`9 Waltz? 2-Step? Boogie? Lambada?\n");
  return 1;
 }
 if(sameas(margv[0],"JUMP")) {
  strcpy(text2,"`^is ```!jumping ```^for joy! `4W`@OOO `4H`@OOOO`^!!!!");
  strcpy(text3,"`4.....`9 Wooohooooo!\n");
  return 1;
 }
 if(sameas(margv[0],"ROMANCE")) {
  strcpy(text2,"`^looks at you and gets that old familiar `@romantic feeling.");
  strcpy(text3,"`4.....`9 Do you think it's love?\n");
  return 1;
 }
 if(sameas(margv[0],"SLEEP")) {
  strcpy(text2,"`^wants to share an `@intimate `^evening alone with you.");
  strcpy(text3,"`4.....`9 Good luck!\n");
  return 1;
 }
 if(sameas(margv[0],"FROWN")) {
  strcpy(text2,"`^is frowning `8darkly `^at `7you`^.");
  strcpy(text3,"`4.....`9 Let's turn that frown upside down!\n");
  return 1;
 }
 if(sameas(margv[0],"SMILE")) {
  strcpy(text2,"`^flashes you that `3winning `7smile!");
  strcpy(text3,"`4.....`9 Don't worry. Be Happy.\n");
  return 1;
 }
 if(sameas(margv[0],"LAUGH")) {
  strcpy(text2,"`^is laughing quite loudly.");
  strcpy(text3,"`4.....`9 Wow, that was funny.\n");
  return 1;
 }
 if(sameas(margv[0],"ROFL")) {
  strcpy(text2,"`^falls to the floor in a fit of `$laughter`^.");
  strcpy(text3,"`4.....`9 Don't hurt yourself, It couldn't be THAT funny...\n");
  return 1;
 }
 if(sameas(margv[0],"GRIN")) {
  strcpy(text2,"`^looks at you with a `#sly grin`^.");
  strcpy(text3,"`4.....`9 Grin...\n");
  return 1;
 }
 if(sameas(margv[0],"POUT")) {
  strcpy(text2,"`^is pouting.");
  strcpy(text3,"`4.....`9 You're upset, aren't you?\n");
  return 1;
 }
 if(sameas(margv[0],"CRY")) {
  strcpy(text2,"`^turns to you in tears, `7crying `^woefully.");
  strcpy(text3,"`4.....`9 Waaahhaaaaa! Waaahaaaa!\n");
  return 1;
 }
 if(sameas(margv[0],"SMOOCH")) {
  strcpy(text2,"`^takes you to a private `!closet `^for a passionate `!SMOOOOOOCH`^!");
  strcpy(text3,"`4.....`9 SmooOOoooOOoooch!\n");
  return 1;
 }
 if(sameas(margv[0],"LICK")) {
  strcpy(text2,"`^makes you `7shiver `^by `$licking `^you `!all over!");
  strcpy(text3,"`4.....`9 Sluuuurrp! `3Yummy!!\n");
  return 1;
 }
 if(sameas(margv[0],"FART")) {
  strcpy(text2,"`5breaks `2wind `5toward you on `#purpose. `7Ack!");
  strcpy(text3,"`4.....`9 Eeeewww that's gross!\n");
  return 1;
 }
 if(sameas(margv[0],"ROSE")) {
  strcpy(text2,"`^presents you with a long-stem rose! `4@`8}`2--`6,`2---`6',`2---");
  strcpy(text3,"`4.....`9 Mmm! How nice of you! `4@`8}`2--`6,`2---`6',`2---\n");
  return 1;
 }
 if(sameas(margv[0],"PROZAC")) {
  strcpy(text2,"`^thinks you need a higher dosage of Prozac.");
  strcpy(text3,"`4.....`9 Keep them in line!\n");
  return 1;
 }
 if(sameas(margv[0],"KICK")) {
  strcpy(text2,"`^is `8*`!kicking`8* `^you all over the room!");
  strcpy(text3,"`4.....`9 Ever try out for football?\n");
  return 1;
 }
 if(sameas(margv[0],"BLUSH")) {
  strcpy(text2,"`^is blushing `4RED `^now!");
  strcpy(text3,"`4.....`9 Wow that's a lovely shade of red.\n");
  return 1;
 }
 if(sameas(margv[0],"UHM")) {
  strcpy(text2,"`^squints and says `!Uhhhmmm...... okay.");
  strcpy(text3,"`4.....`9 Uhhhhhm.... okay.\n");
  return 1;
 }
 if(sameas(margv[0],"SMACK")) {
  strcpy(text2,"`^is smacking you across the mouth!");
  strcpy(text3,"`4.....`9 Ouch! Did they deserve it?\n");
  return 1;
 }
 if(sameas(margv[0],"PONDER")) {
  strcpy(text2,"`^is seriously `$pondering `^the situation.");
  strcpy(text3,"`4.....`9 Deeeeep thoughts.....\n");
  return 1;
 }
 if(sameas(margv[0],"BCNU")) {
  strcpy(text2,"`^turns to you and says `#B C N U!");
  strcpy(text3,"`4.....`9 B C N U Later.\n");
  return 1;
 }
 if(sameas(margv[0],"SEXY")) {
  strcpy(text2,"`^thinks you are the ```6SEXIEST`^`` patient in here! Oooh la la!");
  strcpy(text3,"`4.....`9 Sure, except for the drool and that nervous tic.\n");
  return 1;
 }
 if(sameas(margv[0],"PAT")) {
  strcpy(text1,hisher(lun.userid[140]));
  sprintf(text2,"`^pats you on the head and `!rolls %s eyes `^in disdain.",text1);
  strcpy(text3,"`4.....`9 You're so patronizing. :)\n");
  return 1;
 }
 if(sameas(margv[0],"GASP")) {
  strcpy(text2,"`^is `$gasping `^in `!amazement `^at you.");
  strcpy(text3,"`4.....`9 Wow!!\n");
  return 1;
 }
 if(sameas(margv[0],"BOW")) {
  strcpy(text2,"`^is `!bowing `^humbly in your general direction.");
  strcpy(text3,"`4.....`9 Bow. Bow. Thankyaverymuch.\n");
  return 1;
 }
 if(sameas(margv[0],"FLIRT")) {
  strcpy(text2,"`^is trying `!really `^hard to `0flirt `^with you.");
  strcpy(text3,"`4.....`9 You'll win 'em over!\n");
  return 1;
 }
 if(sameas(margv[0],"WHISTLE")) {
  strcpy(text2,"`^is `!whistling `$lustfully `^at you!");
  strcpy(text3,"`4.....`9 Wheeeet Wheeew!!\n");
  return 1;
 }
 if(sameas(margv[0],"NOD")) {
  strcpy(text2,"`^is `$nodding `^to you in agreement.");
  strcpy(text3,"`4.....`9 You agree?\n");
  return 1;
 }
 if(sameas(margv[0],"LOOK")) {
  strcpy(text2,"`^is `7l`900`7king you over!");
  strcpy(text3,"`4.....`9 What a crazy looking person, don't you agree?\n");
  return 1;
 }
 if(sameas(margv[0],"GA")) {
  if(margc>2) {
   rstrin();
   strcpy(text2,margv[2]);
   parsin();
   strcpy(text3,"`4.....`9 Generic action sent!\n");
   return 1;
  }
  if(margc==2) {
   printcolor("`4******** `@To use the `#GA `@action you must give the text of the\n");
   printcolor("`4         `@action. For instance to hug Wyndo tightly you might type\n");
   printcolor("`4         `7GA WYNDO IS HUGGING YOU TIGHTLY. `@Then, user wyndo would see\n");
   sprintf(text1,"`4         `!%s`h`7`( `^is hugging you tightly.\n",lun.name);
   printcolor(text1);
   printcolor("`4         `@Using this method you can invent your OWN actions!\n");
   return 2;
  }
 }
 if(lun.illness==1) {
  if(sameas(margv[0],"DISMEMBER")) {
   strcpy(text2,"`^feels like ripping your `$arms `^and `$legs `^from your body!");
   strcpy(text3,"`4.....`9 Can you give me a hand?\n");
   return 1;
  }
  if(sameas(margv[0],"ANGRY")) {
   strcpy(text2,"`^is `4VERY `4VERY ```@angry```^ with you right now!");
   strcpy(text3,"`4.....`9 Whoa... chill...\n");
   return 1;
  }
  if(sameas(margv[0],"KILL")) {
   strcpy(text2,"`^is determined to `3kill `^you!");
   strcpy(text3,"`4.....`9 wait until they're asleep...\n");
   return 1;
  }
  if(sameas(margv[0],"COOK")) {
   strcpy(text2,"`^has plans to `0cook `^you and feed you to `@lamers`^.");
   strcpy(text3,"`4.....`9 Do you think that's very apetizing?\n");
   return 1;
  }
 }
 if(lun.illness==2) {
  if(sameas(margv[0],"DEPRESS")) {
   strcpy(text2,"`^thinks `6you `^are the ultimate `$depressant`^!");
   strcpy(text3,"`4.....`9 are they that depressing?\n");
   return 1;
  }
  if(sameas(margv[0],"PROBLEM")) {
   strcpy(text2,"`^is having some sort of `9emotional problem `^again.");
   strcpy(text3,"`4.....`9 Seek help...\n");
   return 1;
  }
  if(sameas(margv[0],"ALIVE")) {
   strcpy(text2,"`^feels `0s`2i`0c`2k`0e`2n`0e`2d`^ that you are even `7alive.");
   strcpy(text3,"`4.....`9 what a sad existence they must have?\n");
   return 1;
  }
  if(sameas(margv[0],"SUICIDE")) {
   strcpy(text2,"`^is contemplating suicide again.");
   strcpy(text3,"`4.....`9 I wouldn't do that if I were you.\n");
   return 1;
  }
 }
 if(lun.illness==3) {
  if(sameas(margv[0],"STALK")) {
   strcpy(text2,"`^quickly turns to you and says `!Stop following me!!!");
   strcpy(text3,"`4.....`9 They're after you, eh?\n");
   return 1;
  }
  if(sameas(margv[0],"PEEP")) {
   strcpy(text2,"`^thinks you are a `!peeping tom!");
   strcpy(text3,"`4.....`9 The nerve of some people!\n");
   return 1;
  }
  if(sameas(margv[0],"FRIEND")) {
   strcpy(text2,"`^thinks of you like an `9imaginary `3friend`^.");
   strcpy(text3,"`4.....`9 You just invented them?\n");
   return 1;
  }
  if(sameas(margv[0],"HIDE")) {
   strcpy(text2,"`^is `0hiding `^from you.");
   strcpy(text3,"`4.....`9 Don't let 'em get you!\n");
   return 1;
  }
 }
 return 0;
}

#ifdef GCWINNT
/* Describe the use of a defensive item.
 * Original address: 0x0041B2DC.
 */
#else
/* Describe the use of a defensive item.
 * Original address: 0004:12BB.
 */
#endif
char * getdefuse(short n)
{
    char *result = "                                                     ";
    strcpy(result, "Nothing");
    if (n == 1) strcpy(result, "They make nice boots");
    if (n == 2) strcpy(result, "It offers some body protection");
    if (n == 3) strcpy(result, "It can protect from embarrasing stains");
    if (n == 4) strcpy(result, "You can wear it as a helmet");
    if (n == 5) strcpy(result, "You can wear it as armor");
    if (n == 6) strcpy(result, "It makes a fashionable cloak");
    if (n == 7) strcpy(result, "It's just like light body armor");
    if (n == 8) strcpy(result, "It makes a great helmet");
    if (n == 9) strcpy(result, "It can be used as a suit of armor");
    if (n == 10) strcpy(result, "It's a functional shield");
    if (n == 11) strcpy(result, "It is a perfect full-face helmet");
    if (n == 12) strcpy(result, "It can make you invisible");
    return result;
}

#ifdef GCWINNT
/* Read the first answer character in upper case.
 * Original address: 0x0041B40F.
 */
#else
/* Read the first answer character in upper case.
 * Original address: 0004:140C.
 */
#endif
char getyesno(void) { char c; rstrin(); c=input[0]; if(c=='n'||c=='N') return 'N'; if(c=='y'||c=='Y') return 'Y'; return '*'; }

#ifdef GCWINNT
/* Describe the use of a weapon.
 * Original address: 0x0041B434.
 */
#else
/* Describe the use of a weapon.
 * Original address: 0004:1445.
 */
#endif
char * getwepuse(short n)
{
    char *result = "                                                     ";
    strcpy(result, "They seem kind of weak");
    if (n == 1) strcpy(result, "It's kind of a little dagger");
    if (n == 2) strcpy(result, "It's a dagger");
    if (n == 3) strcpy(result, "It can be used as a short sword");
    if (n == 4) strcpy(result, "It can be used as a small ax");
    if (n == 5) strcpy(result, "It's a long sword");
    if (n == 6) strcpy(result, "It's like a mace");
    if (n == 7) strcpy(result, "Uh... well... it smells funny");
    if (n == 8) strcpy(result, "Squirt someone in the eyes with this");
    if (n == 9) strcpy(result, "It's a dangerous whip");
    if (n == 10) strcpy(result, "It's like a supply of hand grenades");
    if (n == 11) strcpy(result, "It's a powerful whip");
    if (n == 12) strcpy(result, "Uh... I don't know what good they are");
    return result;
}

#ifdef GCWINNT
/* Ask for the selected word used to describe the patient's room.
 * Original address: 0x0041B567.
 */
#else
/* Ask for the selected word used to describe the patient's room.
 * Original address: 0004:1596.
 */
#endif
void qmadlib(short n)
{
 setinputlen(10);
 if(n==1)printcolor("`0Name a `!SHAPE: `2(no more than 10 letters)`$: ");
 if(n==2)printcolor("`0Name a `!COLOR: `2(no more than 10 letters)`$: ");
 if(n==3)printcolor("`0Name a `!THING: `2(no more than 10 letters)`$: ");
 if(n==4) {printcolor("`0Name a `!PERSON: `2(no more than 20 letters)`$: ");setinputlen(20);}
 if(n==5)printcolor("`0Name an `!ADJECTIVE: `2(no more than 10 letters)`$: ");
}

#ifdef GCWINNT
/* Translate a background color number.
 * Original address: 0x0041B5D6.
 */
#else
/* Translate a background color number.
 * Original address: 0004:1610.
 */
#endif
int background(int n)
{
 int c=-1;
 if(n==0)c=0; if(n==1)c=4; if(n==2)c=2; if(n==3)c=6;
 if(n==4)c=1; if(n==5)c=5; if(n==6)c=3; if(n==7)c=7;
 return c;
}

#ifdef GCWINNT
/* Translate a foreground color number.
 * Original address: 0x0041B62F.
 */
#else
/* Translate a foreground color number.
 * Original address: 0004:165D.
 */
#endif
int foreground(int n)
{
 int result = -1;
 if (n == 0) result = 0;
 if (n == 1) result = 4;
 if (n == 2) result = 2;
 if (n == 3) result = 6;
 if (n == 4) result = 1;
 if (n == 5) result = 5;
 if (n == 6) result = 3;
 if (n == 7) result = 7;
 if (n == 8) result = 8;
 if (n == 9) result = 12;
 if (n == 10) result = 10;
 if (n == 11) result = 14;
 if (n == 12) result = 9;
 if (n == 13) result = 13;
 if (n == 14) result = 11;
 if (n == 15) result = 15;
 return result;
}

#ifdef GCWINNT
/* Find the maximum hit points for a level.
 * Original address: 0x0041B6D8.
 */
#else
/* Find the maximum hit points for a level.
 * Original address: 0004:16EA.
 */
#endif
short getmaxhits(short level)
{
    short value = 0;
    if (level == 1) value = 20;
    if (level == 2) value = 30;
    if (level == 3) value = 40;
    if (level == 4) value = 60;
    if (level == 5) value = 80;
    if (level == 6) value = 100;
    if (level == 7) value = 120;
    if (level == 8) value = 140;
    if (level == 9) value = 200;
    if (level == 10) value = 300;
    if (level == 11) value = 450;
    if (level == 12) value = 700;
    return value;
}

#ifdef GCWINNT
/* Find the healing amount for a level.
 * Original address: 0x0041B75C.
 */
#else
/* Find the healing amount for a level.
 * Original address: 0004:1758.
 */
#endif
short healahit(int level)
{
    short value = 0;
    if (level == 1) value = 2;
    if (level == 2) value = 3;
    if (level == 3) value = 4;
    if (level == 4) value = 6;
    if (level == 5) value = 8;
    if (level == 6) value = 12;
    if (level == 7) value = 16;
    if (level == 8) value = 20;
    if (level == 9) value = 25;
    if (level == 10) value = 30;
    if (level == 11) value = 35;
    if (level == 12) value = 40;
    return value;
}

#ifdef GCWINNT
/* Look up the nurse's name.
 * Original address: 0x0041B7D4.
 */
#else
/* Look up the nurse's name.
 * Original address: 0004:17C6.
 */
#endif
char * nursename(short n)
{
 char *result="Undefined Name!";
 if(n==1) strcpy(result,"Sandy");
 if(n==2) strcpy(result,"Erlene");
 if(n==3) strcpy(result,"Fanny");
 if(n==4) strcpy(result,"Mean Carol");
 if(n==5) strcpy(result,"Ms. Gahrowch");
 if(n==6) strcpy(result,"Valkyrn");
 if(n==7) strcpy(result,"Big Bertha");
 if(n==8) strcpy(result,"Mrs. Steroidya");
 if(n==9) strcpy(result,"The Slicer");
 if(n==10) strcpy(result,"Hagatha");
 if(n==11) strcpy(result,"Supremess");
 return result;
}

#ifdef GCWINNT
/* Look up a weapon's name.
 * Original address: 0x0041B8E1.
 */
#else
/* Look up a weapon's name.
 * Original address: 0004:18ED.
 */
#endif
char * getwepname(short n)
{
 char *result="                                                     ";
 strcpy(result,"Your Fists");
 if(n==1) strcpy(result,"Toothpick");
 if(n==2) strcpy(result,"Pencil");
 if(n==3) strcpy(result,"Plunger");
 if(n==4) strcpy(result,"Toilet Brush");
 if(n==5) strcpy(result,"Broom");
 if(n==6) strcpy(result,"Paddle Ball");
 if(n==7) strcpy(result,"Potato");
 if(n==8) strcpy(result,"Water Gun");
 if(n==9) strcpy(result,"Extension Cord");
 if(n==10) strcpy(result,"Water Balloons");
 if(n==11) strcpy(result,"Wet Towel");
 if(n==12) strcpy(result,"Hairspray & a Lighter");
 return result;
}

#ifdef GCWINNT
/* Look up an armor name.
 * Original address: 0x0041BA14.
 */
#else
/* Look up an armor name.
 * Original address: 0004:1A3E.
 */
#endif
char * getdefname(short level)
{
    char *text = "                                                     ";
    strcpy(text, "Nothing!");
    if (level == 1) strcpy(text, "Fuzzy Bunny Slippers");
    if (level == 2) strcpy(text, "Pillow");
    if (level == 3) strcpy(text, "Cook's Apron");
    if (level == 4) strcpy(text, "Used Bedpan");
    if (level == 5) strcpy(text, "Trash Bag");
    if (level == 6) strcpy(text, "Table Cloth");
    if (level == 7) strcpy(text, "Electric Blanket");
    if (level == 8) strcpy(text, "New Bedpan");
    if (level == 9) strcpy(text, "Cardboard Box");
    if (level == 10) strcpy(text, "Cafeteria Tray");
    if (level == 11) strcpy(text, "Mop Bucket");
    if (level == 12) strcpy(text, "Clear Fingernail Polish");
    return text;
}

#ifdef GCWINNT
/* Choose the possessive pronoun for this sex.
 * Original address: 0x0041BB47.
 */
#else
/* Choose the possessive pronoun for this sex.
 * Original address: 0004:1B8F.
 */
#endif
char * hisher(char c)
{
 char *p="       ";
 strcpy(p,"his"); if(c=='f'||c=='F')strcpy(p,"her"); return p;
}

#ifdef GCWINNT
/* Update the patient's entry in the online list.
 * Original address: 0x0041BB80.
 */
#else
/* Update the patient's entry in the online list.
 * Original address: 0004:1BDE.
 */
#endif
void saveonlinestat(int n)
{
 int i=0,found=0;
 for(;i<=online_count && found==0;i++) {
 if(sameas(lun.id,online[i].key)) {
 if(n==1) {
 if(online[i].room!=lun.room) {
 if(issharedroom(online[i].room)) {
 user_online=instat(lun.userid,module_state);
 if(user_online) {
 sprintf(text2,"\n`0%s`h`(`2 has just left the room.",lun.name);
 if(lun.room==1) {strcpy(text1,hisher(lun.sex));sprintf(text2,"\n%s`2`h`( just went back into %s room.",lun.name,text1);}
 if(lun.room==3)sprintf(text2,"\n%s`h`(`2 has just gone back to the hallway.",lun.name);
 if(lun.room==4)sprintf(text2,"\n%s`h`(`2 has gone to the cafeteria.",lun.name);
 saystuff(text2,1,online[i].room);
 }
 }
 online[i].room=lun.room;
 if(issharedroom(online[i].room)) {
 user_online=instat(lun.userid,module_state);
 if(user_online) {sprintf(text2,"\n`0%s`h`(`2 has just entered the room.",lun.name);saystuff(text2,1,online[i].room);}
 }
 }
 }
 if(n==2)online[i].level=lun.level;
 if(n==3)strcpy(online[i].name,lun.name);
 if(n==4)strcpy(online[i].status,text3);
 if(n==5)online[i].busy=hasstat(20);
 found=1;
 }
 }
}

#ifdef GCWINNT
/* Remove a patient from the online list and optionally announce it.
 * Original address: 0x0041BDDB.
 */
#else
/* Remove a patient from the online list and optionally announce it.
 * Original address: 0004:1E99.
 */
#endif
void removeonline(char *key, int notify)
{
    int found = 0;
    int n;
    for (n = 1; n <= online_count; n++) {
        if (found == 0) found = sameas(key, online[n].key);
        if (found != 0 && n < online_count) {
            strcpy(online[n].userid, online[n+1].userid);
            strcpy(online[n].name, online[n+1].name);
            strcpy(online[n].key, online[n+1].key);
            strcpy(online[n].time, online[n+1].time);
            strcpy(online[n].status, online[n+1].status);
            online[n].level = online[n+1].level;
            online[n].room = online[n+1].room;
            online[n].sex = online[n+1].sex;
            online[n].busy = online[n+1].busy;
        }
    }
    if (found != 0) {
        online_count--;
        if (notify) {
            user_online = instat((char *)&lun.userid, module_state);
            if (user_online != 0) {
                sprintf(text2, "\n`@-=-=- `!%s`3 has just gone `#BACK `3to sleep!", lun.name);
                saystuff(text2, 2, -1);
            }
        }
        removestat(9);
        memsave();
        savegame(0);
    }
}

#ifdef GCWINNT
/* Trim spaces from both ends of text.
 * Original address: 0x0041BF94.
 */
#else
/* Trim spaces from both ends of text.
 * Original address: 0004:2092.
 */
#endif
char * alltrim(char *text)
{
 int n;
 igm_command=skpwht(text);
 n=depad(igm_command);
 if(n==0) ;
 strcpy(line_buf,igm_command);
 return line_buf;
}

#ifdef GCWINNT
/* Remove trailing spaces in place.
 * Original address: 0x0041BFD1.
 */
#else
/* Remove trailing spaces in place.
 * Original address: 0004:2111.
 */
#endif
void dotrim(char *text)
{
    char digit[2];
    int n;
    digit[0] = 0;
    digit[1] = 0;
    if (strlen(text) >= 9) {
        digit[0] = text[8];
        n = atol(digit);
        if (n >= 1 && n <= 6) {
            strcpy(text1, alltrim(igm.str[n]));
            strcpy(igm.str[n], text1);
        }
    }
}

#ifdef GCWINNT
/* Age the records, rebuild the scores and rotate the hospital files.
 * Original address: 0x0041C042.
 */
#else
/* Age the records, rebuild the scores and rotate the hospital files.
 * Original address: 0004:21A2.
 */
#endif
void maint(void)
{
#ifdef GCWINNT
 long pos=0L; /* (sic) Dead initializer retains the original store and register weighting. */
#else
 long pos;
#endif
 FILE *fp;
 int count,i,n;
 struct player rec;
 tag(3);
 fclose(today_file);
 fclose(yesterday_file);
 syscopy("cwdtoday.txt","cwdyestr.txt");
 if((today_file=fopen("cwdtoday.txt","wt"))==0) catastro("\"CWDTODAY.TXT\" did not pass maintenance! (1)");
 strncpy(line_buf,randomline("lun5data\\lundaily.txt"),79);
 fseek(today_file,0L,0);
 fprintf(today_file,"%s",line_buf);
 fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
 fclose(today_file);
 if((today_file=fopen("cwdtoday.txt","r+t"))==0) catastro("\"CWDTODAY.TXT\" did not pass maintenance! (2)");
 if((yesterday_file=fopen("cwdyestr.txt","r+t"))==0) catastro("\"CWDYESTR.TXT\" did not pass maintenance! (1)");
 tag(4);
 pos=0L;
 count=0;
 if((fp=fopen("cwdltemp.dat","wb"))==0) catastro("The \"CWDLTEMP.DAT\" player save file could not initialize!");
#ifdef GCWINNT
 do {
#else
 for(;;) {
#endif
  fseek(save_file,pos,0);
  read_size=fread(&rec,1,player_size,save_file);
  if((feof(save_file)) || read_size==0) {
   tag(6);
   break;
  }
  if(read_size<player_size || read_size>player_size) {
   tag(5);
   break;
  }
  pos=ftell(save_file);
  count++;
  sorts[count].pos=pos-player_size;
  sorts[count].exp=rec.exp;

#ifdef GCWINNT
 } while(1);
#else
 }
#endif

 if(count>1) qshell(count);
 if(count>0) {
  for(i=1;i<=count;i++) {
   fseek(save_file,sorts[i].pos,0);
   read_size=fread(&rec,1,player_size,save_file);
   if(read_size<player_size || read_size>player_size || (feof(save_file))) {
    tag(7);
    continue;
   }
   rec.shadow_fights=closet_fights;
   if(rec.items[0]=='*') {
    rec.items[0]=' ';
    strcpy(text1,"`2Your `0Killer Sphere `2dissolved while you slept last night!");
    writemail("000",rec.id,text1,4);
    writemail("000",rec.id,"   ",4);
   }
   if(rec.items[3]=='*') {
    rec.items[3]=' ';
    strcpy(text1,"`2Your `0Crazy Statue `2came to life and left during the night.");
    writemail("000",rec.id,text1,4);
    writemail("000",rec.id,"   ",4);
   }
   if(getrandom(1,3)==2 && rec.items[4]=='*') {
    rec.items[4]=' ';
    strcpy(text1,"`0Your `4Red Herring `0swam away last night.");
    writemail("000",rec.id,text1,4);
    writemail("000",rec.id,"   ",4);
   }
   if(getrandom(1,4)==2 && rec.items[12]=='*') {
    rec.items[12]=' ';
    strcpy(text1,"`0Your `^``Antimatter`0`` imploded during the night. Now it's gone.");
    writemail("000",rec.id,text1,4);
    writemail("000",rec.id,"   ",4);
   }
   if(getrandom(1,4)==3 && rec.items[16]=='*') {
    rec.items[16]=' ';
    strcpy(text1,"`2The air conditioning went on the fritz overnight.");
    writemail("000",rec.id,text1,4);
    strcpy(text1,"`0Your `$Candy Bar `0has melted and is now gone.");
    writemail("000",rec.id,text1,4);
    writemail("000",rec.id,"   ",4);
   }
   rec.items[6]=' ';rec.items[8]=' ';rec.items[9]=' ';rec.items[11]=' ';rec.items[13]=' ';rec.items[15]=' ';rec.items[18]=' ';
   rec.patient_fights=player_fights;
   rec.mail_sent=0;
   if(registered>0 && strlen(reg_sysop)>4 && strlen(reg_bbs)>4) {
#ifdef GCWINNT
    rec.bank+=(long)(rec.bank*0.1);
#else
    long interest;
    interest=rec.bank*0.1;
    rec.bank+=interest;
#endif
   }
   if(rec.gold>=500000000L) rec.gold=500000000L;
   if(rec.bank>=500000000L) rec.bank=500000000L;
   if(rec.exp>=100000000L) rec.exp=100000000L;
   if(rec.notches>250) rec.notches=250;
   rec.stats[1]='*';rec.stats[3]='*';rec.stats[5]='*';rec.stats[6]='*';rec.stats[7]='*';rec.stats[8]='*';
   rec.stats[9]=' ';rec.stats[11]='*';rec.stats[15]='0';rec.stats[16]='*';rec.stats[18]='*';rec.stats[19]=0;rec.stats[22]='*';
   if(rec.hits<=0 && rec.idle_days) rec.hits=getmaxhits(rec.level);
   rec.idle_days++;
   rec.file_pos=ftell(fp);
   if(rec.loan) {
    char ch=rec.stats[14];
    if(ch!='1' && ch!='2' && ch!='3') ch='0';
    if(ch=='1') {
     long half;
     strcpy(text1,"`2Something unusual happened to you last night...");
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`6You were sleeping soundly when suddenly your door was knocked down!");
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`6Half asleep, you almost didn't notice Ghengis Khan hovering over you!");
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`6You have been `$TOTALLY THRASHED `6by Ghengis Khan!!!");
     writemail("000",rec.id,text1,4);
     half=rec.exp/2L;
     rec.exp-=half;
     sprintf(text1,"`5You have lost `#HALF `5your experience! `7(%s points)!",l2as(half));
     writemail("000",rec.id,text1,4);
     writemail("000",rec.id,"   ",4);
     rec.loan=0L;
     rec.stats[14]='0';
     fseek(today_file,0L,2);
     fprintf(today_file,"`^%s`(`h `7got `2totally thrashed `7by `@Ghengis Khan!\n",rec.name);
     fprintf(today_file,"`7The beating took away HALF of %s`(`h's `7experience!!!  `8<snicker>\n",rec.name);
     fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
    }
    if(ch=='2') {
     strcpy(text1,"`2-=- -=- -=- `0A friendly little note from Ghengis Khan `2-=- -=- -=-");
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`!WHERE IS MY MONEY?!?!?! DON'T MAKE ME COME AFTER YOU!!!!");
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`3If I don't see my money today, kiss your @&)&!@#$*@ ```!GOODBY!!!");
     writemail("000",rec.id,text1,4);
     writemail("000",rec.id,"   ",4);
     rec.stats[14]='1';
    }
    if(ch=='3') {
     strcpy(text1,"`2-=- -=- -=- `0A friendly little note from Ghengis Khan `2-=- -=- -=-");
     writemail("000",rec.id,text1,4);
     sprintf(text1,"`5 YOU OWE ME MONEY!!!! `#You owe me `$%s `#Crazy Bucks!",l2as(rec.loan));
     writemail("000",rec.id,text1,4);
     strcpy(text1,"`6 If you don't pay me back today, you had better pay me back tomorrow!");
     writemail("000",rec.id,text1,4);
     writemail("000",rec.id,"   ",4);
     rec.stats[14]='2';
    }
   }
   if(delete_days>=rec.idle_days) {
    n=fwrite(&rec,player_size,1,fp);
#ifdef GCWINNT
    if(n==0) continue;
#else
    if(n!=0) continue;
#endif
    continue;
   } else if(rec.idle_days<250) {
    fseek(today_file,0L,2);
    fprintf(today_file,"`$%s`h`( `#was released today due to spontaneous normalcy.\n",rec.name);
    fprintf(today_file,"`#Current whereabouts are unknown. `$%s`h`(`# wasn't crazy enough!\n",rec.name);
    fprintf(today_file,"%s\n","`8                -=\360=-`4=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=-=\360=`8-=\360=-");
   }
  }
 }
 fclose(save_file);
 fclose(fp);
 tag(8);
 syscopy("cwdlold2.dat","cwdlold3.dat");
 syscopy("cwdlold1.dat","cwdlold2.dat");
 syscopy("cwdlsave.dat","cwdlold1.dat");
 syscopy("cwdltemp.dat","cwdlsave.dat");
 if((save_file=fopen("cwdlsave.dat","r+b"))==0) catastro("The \"CWDLSAVE.DAT\" file did not pass maintenance!");
 pos=0L;
 tag(9);
 if((fp=fopen("cwdmtemp.dat","wb"))==0) catastro("The \"CWDMTEMP.DAT\" player mail file could not initialize!");
#ifdef GCWINNT
 do {
#else
 for(;;) {
#endif
  fseek(mail_file,pos,0);
  read_size=fread(&mail,1,118,mail_file);
  if(read_size<118 || read_size>118 || (feof(mail_file))) break;
  pos=ftell(mail_file);
  mail.age_days++;
  if(mail.age_days>mail_days) continue;
  if(mail.is_read) continue;
  n=fwrite(&mail,118,1,fp);
#ifdef GCWINNT
  if(n==0) continue;
#else
  if(n!=0) continue;
#endif
  continue;
#ifdef GCWINNT
 } while(1);
#else
 }
#endif

 fclose(mail_file);
 fclose(fp);
 tag(10);
 syscopy("cwdlmail.dat","cwdlmail.old");
 syscopy("cwdmtemp.dat","cwdlmail.dat");
 if((mail_file=fopen("cwdlmail.dat","r+b"))==0) catastro("The \"CWDLMAIL.DAT\" file did not pass maintenance!");
 tag(11);
 syscopy("Cwdlerr2.log","CwdLErr3.log");
 syscopy("Cwdlerr1.log","CwdLErr2.log");
 syscopy("Cwdlerr0.log","CwdLErr1.log");
 if((work_file=fopen("CwdLErr0.log","wt"))==0) catastro("\"CWDLERR0.LOG\" did not pass maintenance!");
 else fprintf(work_file,"Lunatix IGM Script: Error Log\n");
 fclose(work_file);
 tag(12);
}

#ifdef GCWINNT
/* Replace one character with another throughout the text.
 * Original address: 0x0041CC8A.
 */
#else
/* Replace one character with another throughout the text.
 * Original address: 0004:2F83.
 */
#endif
char * replace(char *text, char from, char to)
{
    char pair[2];
    pair[1] = 0;
    *color_buf = 0;
    while (*text) {
        if (strlen(color_buf) > 250) return color_buf;
        pair[0] = *text;
        if (pair[0] == from) pair[0] = to;
        strcat(color_buf, pair);
        text++;
    }
    return color_buf;
}

#ifdef GCWINNT
/* Enter the hospital text IGM with a fresh return position.
 * Original address: 0x0041CCE6.
 */
#else
/* Enter the hospital text IGM with a fresh return position.
 * Original address: 0004:3011.
 */
#endif
void text_before(void)
{
    usrptr->substt = 20;
    lun.room = 28;
    memsave();
    strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    igm.saved_pos = 0L;
    igm.saved_input_max = 0L;
    igm.saved_loop_pos = 0L;
    goigm("cwd5igms.txt", "\0", 1); /* (sic) Explicit terminator preserves Borland string pooling. */
}

#ifdef GCWINNT
/* Clear the IGM values, working strings and saved positions.
 * Original address: 0x0041CD40.
 */
#else
/* Clear the IGM values, working strings and saved positions.
 * Original address: 0004:309B.
 */
#endif
void text_after(void)
{
    igm.val[1] = 0L;
    igm.val[2] = 0L;
    igm.val[3] = 0L;
    igm.val[4] = 0L;
    igm.val[5] = 0L;
    igm.val[6] = 0L;
    igm.val[7] = 0L;
    igm.val[8] = 0L;
    igm.val[9] = 0L;
    strcpy(igm.str[1], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    strcpy(igm.str[2], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    strcpy(igm.str[3], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    strcpy(igm.str[8], "\0"); /* (sic) Explicit terminator preserves Borland string pooling. */
    igm.saved_pos = 0L;
    igm.saved_input_max = 0L;
    igm.saved_loop_pos = 0L;
}

#ifdef GCWINNT
/* Convert text to upper case.
 * Original address: 0x0041CDDA.
 */
#else
/* Convert text to upper case.
 * Original address: 0004:31D3.
 */
#endif
char * ucase(char *s)
{
 int i;
 strcpy(text1,s);
 for(i=0;i<strlen(text1);i++)
  text1[i]=toupper((unsigned char)text1[i]);
 strcpy(color_buf,text1);
 return color_buf;
}

#ifdef GCWINNT
/* Convert text to lower case.
 * Original address: 0x0041CE27.
 */
#else
/* Convert text to lower case.
 * Original address: 0004:3263.
 */
#endif
char * lcase(char *text)
{
    int n;
    strcpy(text1, text);
    for (n = 0; n < strlen(text1); n++)
        text1[n] = tolower(text1[n]);
    strcpy(color_buf, text1);
    return color_buf;
}

#ifdef GCWINNT
/* Use lower-case vowels and upper-case consonants for this voice.
 * Original address: 0x0041CE74.
 */
#else
/* Use lower-case vowels and upper-case consonants for this voice.
 * Original address: 0004:32F3.
 */
#endif
char * ocase(char *text)
{
    int n;
    char ch;
    strcpy(text2, text);
    strcpy(text1, ucase(text2));
    for (n = 0; n < strlen(text1); n++) {
        ch = text1[n];
        text1[n] = toupper(ch);
        ch = text1[n];
        if (ch == 'A' || ch == 'I' || ch == 'O' || ch == 'E' || ch == 'U')
            text1[n] = tolower(ch);
    }
    strcpy(color_buf, text1);
    return color_buf;
}

#ifdef GCWINNT
/* Capitalize the words in the text.
 * Original address: 0x0041CF08.
 */
#else
/* Capitalize the words in the text.
 * Original address: 0004:33E0.
 */
#endif
char * mcase(char *p)
{
 int i,first=1;
 strcpy(text1,p);
 for(i=0;i<strlen(text1);i++) {
 if(first==1)text1[i]=toupper(text1[i]); else text1[i]=tolower(text1[i]);
 if(text1[i]==' ')first=1; else first=0;
 }
 strcpy(color_buf,text1);return color_buf;
}

#ifdef GCWINNT
/* Format the license check's result for its caller.
 * Original address: 0x0041CF7F.
 */
#else
/* Format the license check's result for its caller.
 * Original address: 0004:34AE.
 */
#endif
char * makecode(char *text, int a, int b, int c)
{
    char first[10], second[10], third[10];
    char *result;
    int n, sum;
    char output[256] = "";
    unsigned char input[76];
    register unsigned char ch;
    result = "                               ";
    if (strlen(text) < 5) {
        strcpy(color_buf, "!");
        return color_buf;
    }
    strcpy(input, text);
    sum = 0;
    for (n = 0; n < strlen(input); n++) { ch = input[n]; sum += ch * a; }
    sprintf(first, "%d", sum);
    sum = 0;
    for (n = 0; n < strlen(input); n += 2) { ch = input[n]; sum += ch * b; }
    sprintf(second, "%d", sum);
    sum = 0;
    for (n = 0; n < strlen(input); n += 3) { ch = input[n]; sum += ch + c; }
    sprintf(third, "%d", sum);
    sprintf(output, "%s%s%s", first, second, third);
    strcpy(result, output);
    return result;
}

#ifdef GCWINNT
/* Append the compatibility note when the companion wall module is absent.
 * Original address: 0x0041D0CB.
 */
#else
/* Append the compatibility note when the companion wall module is absent.
 * Original address: 0004:3647.
 */
#endif
void lun_compatible(int number, char *text)
{
    void *file;
    int found;
    struct ffblk entry;
    found = fnd1st(&entry, "mpswall.dll", 0);
    if (found != 0) {
        if ((file = fopen("mpsclunc.dat", "r+t")) == 0) {
            if ((file = fopen("mpsclunc.dat", "wt")) == 0) return;
        }
        fseek(file, 0L, 2);
        fprintf(file, "%d        ;%s\n", number, text);
        fclose(file);
    }
}

#ifdef GCWINNT
/* Print the prompt to press Enter.
 * Original address: 0x0041D14F.
 */
#else
/* Print the prompt to press Enter.
 * Original address: 0004:36E5.
 */
#endif
void pressenter(void) { setmbk(main_msgs); prfmsg(2); prf("%c[35C",27); rstmbk(); }

#ifdef GCWINNT
/* Save this patient's working state in host memory.
 * Original address: 0x0041D178.
 */
#else
/* Save this patient's working state in host memory.
 * Original address: 0004:3723.
 */
#endif
void memsave(void)
{
    if (usrptr->state == module_state) {
        memmove(vdaptr, lun.userid, player_size);
        memmove(vdaptr + player_size, oth.userid, player_size);
        memmove(vdaptr + player_size + player_size, &igm, script_size);
    } else tag(1);
}

#ifdef GCWINNT
/* Restore this patient's working state from host memory.
 * Original address: 0x0041D1F7.
 */
#else
/* Restore this patient's working state from host memory.
 * Original address: 0004:37ED.
 */
#endif
void memload(void)
{
    if (usrptr->state == module_state) {
        memmove(&lun.userid, vdaptr, player_size);
        memmove(oth.userid, vdaptr + player_size, player_size);
        memmove(&igm, vdaptr + player_size + player_size, script_size);
    } else tag(2);
}

#ifdef GCWINNT
/* Write the requested patient record to disk.
 * Original address: 0x0041D276.
 */
#else
/* Write the requested patient record to disk.
 * Original address: 0004:38B7.
 */
#endif
void savegame(short n)
{
 int written;long end,position;
 memsave();
 position=n==0?lun.file_pos:oth.file_pos;
 fseek(save_file,0L,2);end=ftell(save_file);
 if(position>=0L && position<end && strlen(lun.name) && !sameas(lun.name,"NEW!?!?!")) {
 fseek(save_file,position,0);
 if(n==0)written=fwrite(lun.userid,player_size,1,save_file);
 if(n==1)written=fwrite(oth.userid,player_size,1,save_file);
 if(written==0) {}
 }
}

#ifdef GCWINNT
/* Look up the patient's class name.
 * Original address: 0x0041D344.
 */
#else
/* Look up the patient's class name.
 * Original address: 0004:3A11.
 */
#endif
char * getclassname(short n) { if(n==1) return "Homicidal Maniac"; if(n==2) return "Manic Depressive"; if(n==3) return "Paranoid Schizophrenic"; return "Undefined Class"; }

#ifdef GCWINNT
/* Print the opening menu.
 * Original address: 0x0041D378.
 */
#else
/* Print the opening menu.
 * Original address: 0004:3A4D.
 */
#endif
void showstartmenu(void)
{
#ifdef GCWINNT
    prfmsg(7, version);
#else
    prfmsg(7, game_version);
#endif
    setcolor(9, 0);
    prf(prompt(7));
    lun.room = 0;
    memsave();
    outprf(usrnum);
}

#ifdef GCWINNT
/* Save the patient and leave the hospital.
 * Original address: 0x0041D3BE.
 */
#else
/* Save the patient and leave the hospital.
 * Original address: 0004:3AA7.
 */
#endif
void exitgame(void)
{
 if(usrptr->state==module_state) {
 if(usrptr->substt>15) {
 removestat(9);memsave();savegame(0);removeonline(lun.id,1);
 }
 }
}

