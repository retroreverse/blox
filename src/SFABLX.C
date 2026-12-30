/***************************************************************************
 *   SFABLX.C                                                              *
 *                                                                         *
 *   Blox (Soft Arts Ltd.): falling shapes for users with ANSI.            *
 ***************************************************************************/

#ifdef GCWINNT
#define SFABLX_C
#include <windows.h>
#endif
#include "HOST.H"
#include "SFALIB.H"
#include "SFABLX.H"

void EXPORT init__sfablx(void);
void set_up(void);
GBOOL blx_sttrou(void);
void menu_command(void);
char *txv_scores(void);
void show_scores(void);
int enter_score(void);
void move_scores(int pos,int down);
void ask_level(void);
void start_game(void);
void draw_screen(void);
void game_over(void);
void leave_game(void);
void draw_chute(void);
void clear_chute(void);
void next_shape(void);
int chute_full(void);
void show_status(void);
void pick_shape(void);
void show_next(void);
void put_at(int x,int y,char *text);
void put_centered(int x,int y,int width,char *text);
char *color_text(int fore,int back);
void reset_scores(void);
void start_timer(void);
int rotate_shape(int how);
void drop_shape(void);
void land_shape(void);
int move_down(int quiet);
int move_left(void);
int move_right(void);
int shape_fits(int x,int y);
int draw_shape(int show);
int erase_shape(int show);
int set_cell(int show,int x,int y);
int clear_cell(int show,int x,int y);
void turn_shape(void);
void flip_shape(void);
int find_full_row(void);
int shift_row(void);
int refill_row(void);
int in_chute(int x,int y);
void forget_cursor(void);
void go_to_cell(int x,int y);
int count_bits(void);
void cursor_right(int n);
void cursor_to(int x,int y);
void send_color(int fore,int back);
void play_sound(int sound);
void rest_cursor(void);
void blx_timer(void);
#ifdef GCWINNT
void start_thread(void);
DWORD timer_thread(LPVOID arg);
#endif
char blx_key(int chan,int key);
void blx_stsrou(void);
int count_players(void);
void blx_huprou(void);
void blx_finrou(void);

/*--- the module's data ---------------------------------------------------*/

#ifdef GCWINNT
char version[]="1.00";
#else
char version[]="1.01";
#endif
char mdfname[]="SFABLX.MDF";
struct module blxmod={
     "",NULL,blx_sttrou,blx_stsrou,NULL,NULL,blx_huprou,NULL,NULL,blx_finrou
};
HMCVFILE blxmb=NULL;
#ifdef GCWINNT
HMODULE blxdll=NULL;               /* this DLL                               */
HANDLE timerthread=NULL;           /* runs blx_timer()                       */
#endif
int regmsgs[]={ACTCOD,0};
#ifdef GCWINNT
char scoretxt[1000];               /* text of the variable SFABLX_HGHSCR     */
#else
char scoretxt[1000]={0};           /* text of the variable SFABLX_HGHSCR     */
#endif

char *hostname;
int modstt;
char sequence[40];                 /* an ANSI sequence being made            */
char *seqend;
char *resetkey;                    /* RESETKEY: may clear the high scores    */
int surcharge;                     /* SURCHG: added to the credit rate       */
int gamechan;                      /* the channel whose game is worked on    */
struct blxvda *blxptr;             /* data of the present user               */
struct blxvda *game;               /*   and of gamechan                      */
struct blxvda **games;             /* data of all channels                   */
struct hiscore *hiscore;           /* the high scores                        */
DFAFILE *blxdat;
#ifdef GCWINNT
DWORD threadid;                    /* number of the timer's thread          */
#endif

void EXPORT                        /* the module's entry point               */
init__sfablx(void)
{
     hostname=HOSTNAME;
     vertxt=version;
     blxmb=regcheck("SFABLX",regmsgs,0);
     stzcpy(blxmod.descrp,gmdnam(mdfname),MNMSIZ);
     modstt=register_module(&blxmod);
     register_textvar("SFABLX_HGHSCR",txv_scores);
     surcharge=numopt(SURCHG,-32767,32767);
     resetkey=stgopt(RESETKEY);
     hiscore=(struct hiscore *)alcmem(sizeof(struct hiscore));
     blxdat=dfaOpen("SFABLX.DAT",sizeof(struct hiscore),NULL);
     if (!dfaAcqEQ(hiscore,"key",0)) {
          setmem(hiscore,sizeof(struct hiscore),0);
          strcpy(hiscore->key,"key");
          dfaInsert(hiscore);
     }
     dclvda(sizeof(struct blxvda));
     rtkick(1,start_timer);
     show_product_line(blxmod.descrp);
}

void                               /* for every call from the host           */
set_up(void)
{
     setmbk(blxmb);
     dfaSetBlk(blxdat);
     blxptr=(struct blxvda *)vdaptr;
}

GBOOL                              /* a line of input                        */
blx_sttrou(void)
{
     if (usrptr->flags&OPCHAT) {
          blx_huprou();
          btuxmt(usrnum,"\33[2J");
          return(0);
     }
     set_up();
     if (usrptr->flags&INJOIP) {
          show_prompt(usrptr->substt);
          if (usrptr->flags&ABOIP) {
               switch (usrptr->substt) {
               case RDFILE:
                    closefile(&blxptr->fp);
                    show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
                    break;
               }
          }
     }
     else {
          switch (usrptr->substt) {
#ifndef GCWINNT
          case INGAME:
               break;
#endif
          case RDFILE:
               btuclo(usrnum);
               closefile(&blxptr->fp);
               show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
#ifdef GCWINNT
               break;
          case INGAME:
#endif
               break;
          default:
               do {
                    bgncnc();
                    if (margc == 0) {
                         if (blxptr->dfltchr) {
                              input[0]=blxptr->dfltchr;
                              input[1]='\0';
                              margv[0]=input;
                              margn[0]=input+1;
                              margc=1;
                              inplen=1;
                              bgncnc();
                         }
                         else {
                              show_prompt(usrptr->substt);
                         }
                    }
                    else if (sameto("?",nxtcmd)) {
                         switch (usrptr->substt) {
                         case BLXPMT:
                         case BLXSPMT:
                              show_prompt(CAN_RESET() ? BLXSMNU : BLXMNU);
                              break;
                         default:
                              show_prompt(usrptr->substt);
                              break;
                         }
                         cncall();
                    }
                    else if (sameas("x",nxtcmd)) {
                         switch (usrptr->substt) {
                         case BLXPMT:
                         case BLXSPMT:
                              prfmsg(EXIBLX);
                              blxptr->options|=OPT_EXIT;
                              break;
                         default:
                              show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
                              break;
                         }
                         cncall();
                    }
                    else {
                         switch (usrptr->substt) {
                         case 0:
                              cncchr();
                              show_prompt(CAN_RESET() ? BLXSMNU : BLXMNU);
                              if (usaptr->ansifl&ANSON) {
                                   blxptr->options|=OPT_COLOR;
                              }
                              break;
                         case BLXPMT:
                         case BLXSPMT:
                              menu_command();
                              break;
                         case BGNLVL:
                              ask_level();
                              break;
                         default:
                              fatalmsg("Sub-state Error");
                         }
                    }
               } while (!endcnc());
          }
     }
     prf("");
     outprf(usrnum);
     return(!(blxptr->options&OPT_EXIT));
}

void
show_prompt(                       /* ask for input; the menus are followed  */
int substt)                        /*   by their prompt                      */
{
     char *last;

     btumil(usrnum,127);
     switch (substt) {
     case BLXMNU:
     case BLXSMNU:
          prfmsg(substt,reglabel());
          substt=CAN_RESET() ? BLXSPMT : BLXPMT;
          break;
     default:
          prfmsg(substt);
     }
     usrptr->substt=substt;
     blxptr->dfltchr='\0';
     if (prfptr > prfbuf) {        /* a last character is the default answer */
          last=prfptr-1;
          if (!isspace(*last) && *last != ':' && *last != '\b') {
               blxptr->dfltchr=*last;
               *last='\0';
          }
     }
}

void
menu_command(void)
{
     int command;

     switch (command=cncchr()) {
     case 'I':
          if ((blxptr->fp=showopen("SFABLX.INS")) == NULL) {
               msgreprompt(INSFNF);
          }
          else {
               show_prompt(RDFILE);
          }
          break;
     case 'S':
          show_scores();
          break;
     case 'P':
          if (!hasmkey(BLXKEY)) {
               msgreprompt(LIVONL);
          }
          else if (regedition > 0 && count_players() >= regedition) {
               msgreprompt(PLRLIM);
          }
          else {
               if (surcharge) {
                    prfmsg(SCNOTE,surcharge);
                    usrptr->crdrat+=surcharge;
               }
               show_prompt(BGNLVL);
          }
          break;
     case 'R':
          if (CAN_RESET()) {
               reset_scores();
#ifdef GCWINNT
               show_prompt(BLXSPMT);
#else
               show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
#endif
               break;
          }
     default:
          msgreprompt(*nxtcmd == '\0' ? BADSEL : BADCMD,command);
     }
}

char *                             /* the high scores, for other modules     */
txv_scores(void)
{
     int i;

     setmem(scoretxt,sizeof(scoretxt),0);
     if (hiscore->score[0] > 0L) {
          clrprf();
          prfmsg(HSCHDR);
          for (i=0 ; i < NSCORES && hiscore->score[i] > 0L ; i++) {
               prfmsg(i > 0 ? HSCPLR : HSCPLR1,i+1,l2as(hiscore->score[i]),
                      ncdate(hiscore->date[i]),nctime(hiscore->time[i]),
                      hiscore->userid[i]);
          }
          movmem(prfbuf,scoretxt,strlen(prfbuf));
          clrprf();
     }
     return(scoretxt);
}

void
show_scores(void)
{
     int i;

     if (hiscore->score[0] > 0L) {
          prfmsg(HSCHDR);
          for (i=0 ; i < NSCORES && hiscore->score[i] > 0L ; i++) {
               prfmsg(i > 0 ? HSCPLR : HSCPLR1,i+1,l2as(hiscore->score[i]),
                      ncdate(hiscore->date[i]),nctime(hiscore->time[i]),
                      hiscore->userid[i]);
          }
          show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
     }
     else {
          msgreprompt(NOSCRS);
     }
}

int                                /* returns 1 if the user's score comes    */
enter_score(void)                  /*   into the list                        */
{
     int i;
     int j;
     int found;
     long old;

     found=0;
     old=0L;
     for (i=0 ; i < NSCORES ; i++) {
          if (sameas(usaptr->userid,hiscore->userid[i])) {
               found=1;
               old=hiscore->score[i];
               break;
          }
     }
     if (found && blxptr->score < old) {
          return(0);
     }
     for (i=0 ; i < NSCORES ; i++) {
          if (blxptr->score > hiscore->score[i]) {
               move_scores(i,1);
               strcpy(hiscore->userid[i],usaptr->userid);
               hiscore->score[i]=blxptr->score;
               hiscore->date[i]=today();
               hiscore->time[i]=now();
               for (j=i+1 ; j < NSCORES ; j++) {
                    if (sameas(usaptr->userid,hiscore->userid[j])) {
                         move_scores(j,0);
                    }
               }
               dfaAcqLO(NULL,0);
               dfaUpdate(hiscore);
               return(1);
          }
     }
     return(0);
}

void
move_scores(                       /* make room at a place, or close it      */
int pos,
int down)
{
     if (down) {
#ifdef GCWINNT
          movmem(hiscore->userid+pos,hiscore->userid+pos+1,
                 (NSCORES-(pos+1))*UIDSIZ);
          movmem(hiscore->score+pos,hiscore->score+pos+1,
                 (NSCORES-(pos+1))*sizeof(long));
          movmem(hiscore->date+pos,hiscore->date+pos+1,
                 (NSCORES-(pos+1))*sizeof(short));
          movmem(hiscore->time+pos,hiscore->time+pos+1,
                 (NSCORES-(pos+1))*sizeof(short));
#else
          movmem(hiscore->userid[pos],hiscore->userid[pos+1],
                 (NSCORES-(pos+1))*UIDSIZ);
          movmem(&hiscore->score[pos],&hiscore->score[pos+1],
                 (NSCORES-(pos+1))*sizeof(long));
          movmem(&hiscore->date[pos],&hiscore->date[pos+1],
                 (NSCORES-(pos+1))*sizeof(int));
          movmem(&hiscore->time[pos],&hiscore->time[pos+1],
                 (NSCORES-(pos+1))*sizeof(int));
#endif
     }
     else if (pos < NSCORES-1) {
#ifdef GCWINNT
          movmem(hiscore->userid+pos+1,hiscore->userid+pos,
                 (NSCORES-(pos+1))*UIDSIZ);
          movmem(hiscore->score+pos+1,hiscore->score+pos,
                 (NSCORES-(pos+1))*sizeof(long));
          movmem(hiscore->date+pos+1,hiscore->date+pos,
                 (NSCORES-(pos+1))*sizeof(short));
          movmem(hiscore->time+pos+1,hiscore->time+pos,
                 (NSCORES-(pos+1))*sizeof(short));
#else
          movmem(hiscore->userid[pos+1],hiscore->userid[pos],
                 (NSCORES-(pos+1))*UIDSIZ);
          movmem(&hiscore->score[pos+1],&hiscore->score[pos],
                 (NSCORES-(pos+1))*sizeof(long));
          movmem(&hiscore->date[pos+1],&hiscore->date[pos],
                 (NSCORES-(pos+1))*sizeof(int));
          movmem(&hiscore->time[pos+1],&hiscore->time[pos],
                 (NSCORES-(pos+1))*sizeof(int));
#endif
     }
     else {
          setmem(hiscore->userid[NSCORES-1],UIDSIZ,0);
          hiscore->score[NSCORES-1]=0L;
          hiscore->date[NSCORES-1]=0;
          hiscore->time[NSCORES-1]=0;
     }
}

void                               /* the level at which to begin            */
ask_level(void)
{
     if ((blxptr->level=cncint()) >= 0 && blxptr->level <= TOPLEVEL) {
          start_game();
     }
     else {
          msgreprompt(INVLVL);
     }
}

void
start_game(void)
{
     usrptr->substt=INGAME;
     usrptr->flags|=NOINJO;
     btucmd(usrnum,"[");
     blxptr->state=ST_HOLD|ST_BUSY;
     setmem(&blxptr->cur,sizeof(struct shape),0);
     blxptr->score=0L;
     blxptr->nshapes=0;
     blxptr->nbits=0;
     blxptr->nrows=0;
     clear_chute();
     btuche(usrnum,1);
     btuchi(usrnum,blx_key);
     draw_screen();
     cncall();
}

void                               /* begin to draw; blx_stsrou() goes on    */
draw_screen(void)
{
     ansirstrxf();
     blxptr->state|=ST_DRAW;
     btuoes(usrnum,1);
     blxptr->step=0;
     btuxmt(usrnum,"\33[0m");
     btuxmt(usrnum,"\33[2J");
}

void
game_over(void)
{
     if (regdemo) {
          prfmsg(DEMOVR);
     }
     else if (enter_score()) {
          prfmsg(GAMOVRHS);
     }
     else {
          prfmsg(GAMEOVER);
     }
     outprf(usrnum);
     blxptr->state|=ST_OVER|ST_WAIT;
}

void                               /* back to the menu                       */
leave_game(void)
{
     btuche(usrnum,0);
     btuchi(usrnum,NULL);
     rstrxf();
     stansi();
     usrptr->flags&=~NOINJO;
     btuxmt(usrnum,"\33[0m");
     btuxmt(usrnum,"\33[2J");
     if (surcharge) {
          prfmsg(SCOVER);
          usrptr->crdrat-=surcharge;
     }
     show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
     outprf(usrnum);
}

void                               /* the empty chute                        */
draw_chute(void)
{
     int i;

     btuxmt(usrnum,color_text(YELLOW,BLUE));
     put_at(CHUTEX,CHUTEY-1," ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄ ");
     for (i=1 ; i <= HEIGHT ; i++) {
          put_at(CHUTEX,i+1," ▌");
          put_at(CHUTEX+22,i+1,"▐ ");
     }
     put_at(CHUTEX,CHUTEY+HEIGHT," ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀ ");
}

void
clear_chute(void)
{
     int x;
     int y;

     for (y=0 ; y < HEIGHT ; y++) {
          for (x=0 ; x < WIDTH ; x++) {
               blxptr->chute[y][x]=0;
          }
     }
}

void                               /* let the next shape come in             */
next_shape(void)
{
     show_status();
     if (chute_full() || (regdemo && blxptr->level > 1)) {
          game_over();
     }
     else {
          movmem(&blxptr->next,&blxptr->cur,sizeof(struct shape));
          blxptr->x=(WIDTH-SHPSIZ)/2;
          blxptr->y=-SHPSIZ;
          pick_shape();
          show_next();
          blxptr->state|=ST_ENTER|ST_NEXT;
     }
     btuoes(usrnum,1);
}

int                                /* is there anything in the top row?      */
chute_full(void)
{
     int x;

     for (x=0 ; x < WIDTH ; x++) {
          if (blxptr->chute[0][x] > 0) {
               return(1);
          }
     }
     return(0);
}

void                               /* the score box                          */
show_status(void)
{
     btuxmt(usrnum,color_text(YELLOW,BLACK));
     put_at(68,3,spr2("%09ld",blxptr->score));
     put_centered(71,6,3,spr2("%d",blxptr->level));
     put_centered(67,9,11,spr2("%d",blxptr->nshapes));
     put_centered(67,12,11,spr2("%d",blxptr->nbits));
     put_centered(67,15,11,spr2("%d",blxptr->nrows));
}

void                               /* a random shape in a random position    */
pick_shape(void)
{
     static int colors[NCOLORS]={
          RED,LIGHTRED,GREEN,LIGHTGREEN,LIGHTBLUE,YELLOW,MAGENTA,LIGHTMAGENTA,
          CYAN,LIGHTCYAN,LIGHTGRAY,WHITE,BLUE
     };
     static struct kind kinds[NSHAPES]={
          {0,"0000011001100000"},
          {0,"0010011100100000"},
          {0,"0000010101110000"},
          {0,"0000001101100000"},
          {0,"0000011100100000"},
          {0,"0000011101000000"},
          {0,"0000111100000000"},
          {0,"0000011001000000"},
          {0,"0000011000000000"}
     };
#ifdef GCWINNT
     int y;
#endif
     int turns;
#ifdef GCWINNT
     unsigned short bits;
     unsigned short from;
     unsigned short to;
     unsigned short column;
#else
     unsigned bits;
     unsigned from;
     unsigned to;
     unsigned column;
#endif
     char *s;
#ifdef GCWINNT
     unsigned short old;
#else
     unsigned old;
     int y;
#endif
     int x;

     bits=0;
     for (s=kinds[rndint(1,NSHAPES)-1].bits ; *s ; s++) {
          bits<<=1;
          bits|=*s-'0';
     }
     if (rndint(1,100) > 50) {     /* as flip_shape()                        */
          old=bits;
          bits=0;
          bits|=(old&0xF000)>>12;
          bits|=(old&0x000F)<<12;
          bits|=(old&0x0F00)>>4;
          bits|=(old&0x00F0)<<4;
     }
     for (turns=rndint(0,3) ; turns-- > 0 ; ) {   /* as turn_shape()         */
          old=bits;
          bits=0;
          to=TOPBIT;
          column=LEFTCOL;
          for (y=0 ; y < SHPSIZ ; y++) {
               from=column;
               for (x=0 ; x < SHPSIZ ; x++) {
#ifdef GCWINNT
                    if (old&from) {
#else
                    if (from&old) {
#endif
                         bits|=to;
                    }
                    to>>=1;
                    from>>=4;
               }
               column<<=1;
          }
     }
     blxptr->next.bits=bits;
     blxptr->next.color=colors[rndint(1,NCOLORS)-1];
}

void
show_next(void)
{
     int x;
     int y;
#ifdef GCWINNT
     unsigned short bit;
#else
     unsigned bit;
#endif

     bit=TOPBIT;
     for (y=0 ; y < SHPSIZ ; y++) {
          for (x=0 ; x < SHPSIZ ; x++) {
#ifdef GCWINNT
               btuxmt(usrnum,spr("\33[%d;%dH",y+NEXTY,x*2+NEXTX));
#else
               btuxmt(usrnum,spr("\33[%d;%dH",y+NEXTY,(x+1)*2+NEXTX));
#endif
               btuxmt(usrnum,color_text(blxptr->next.color,BLACK));
               if (blxptr->next.bits&bit) {
                    prf("██");
               }
               else {
                    prf("  ");
               }
               outprf(usrnum);
               bit>>=1;
          }
     }
}

void
put_at(                            /* a text at a place on the screen        */
int x,
int y,
char *text)
{
     btuxmt(usrnum,spr("\33[%d;%dH",y,x));
     btuxmt(usrnum,text);
}

void
put_centered(                      /* a text in the middle of a box          */
int x,
int y,
int width,
char *text)
{
     put_at(x+(width-strlen(text))/2,y,text);
}

char *
color_text(                        /* the ANSI sequence of a color, if it is */
int fore,                          /*   not the present one                  */
int back)
{
     int bold;

     if (blxptr->options&OPT_COLOR &&
         (blxptr->fore != fore || blxptr->back != back)) {
          blxptr->fore=fore;
          blxptr->fore=back;                      /* (sic)                   */
#ifdef GCWINNT
          bold=fore > 7 ? 1 : 0;
#else
          bold=fore > 7;
#endif
          return(spr2("\33[%d;%d;%dm",bold,fore%8+30,back+40));
     }
     return("");
}

void                               /* Sysop: clear the high scores           */
reset_scores(void)
{
     dfaClose(blxdat);
     if (new_data_file("SFABLX","SFABLX")) {
          audit_line("FILE MAINTENANCE",
                     spr2("Blox High Score file reset by %s",usaptr->userid),
                     "Blox");
          blxdat=dfaOpen("SFABLX.DAT",sizeof(struct hiscore),NULL);
          setmem(hiscore,sizeof(struct hiscore),0);
          strcpy(hiscore->key,"key");
          dfaInsert(hiscore);
          prfmsg(BLXRESET);
     }
     else {
          prfmsg(BLXNORST);
     }
}

void                               /* once, when the host is up              */
start_timer(void)
{
     int i;

     games=(struct blxvda **)alcmem(nterms*sizeof(struct blxvda *));
     for (i=0 ; i < nterms ; i++) {
          games[i]=(struct blxvda *)vdaoff(i);
     }
#ifdef GCWINNT
     start_thread();
#else
     rtihdlr(blx_timer);
#endif
}

#ifdef GCWINNT
/*--- the game on gamechan: called by the timer's thread and by GALGSBL ----*/
#else
/*--- the game on gamechan: called from the host's interrupts --------------*/
#endif

int                                /* returns 0 if there is no room          */
rotate_shape(
int how)
{
#ifdef GCWINNT
     unsigned short old;
     unsigned short turned;
#else
     unsigned old;
     unsigned turned;
#endif

     erase_shape(0);
     old=game->cur.bits;
     switch (how) {
     case TURN_LEFT:
          turn_shape();
          break;
     case TURN_RIGHT:
          turn_shape();
          turn_shape();
          turn_shape();
          break;
     case FLIP:
          flip_shape();
          break;
     }
     turned=game->cur.bits;
     if (shape_fits(game->x,game->y)) {
          game->cur.bits=old;
          erase_shape(1);
          game->cur.bits=turned;
          draw_shape(1);
          rest_cursor();
          play_sound(SND_TURN);
          return(1);
     }
     game->cur.bits=old;
     draw_shape(0);
     return(0);
}

void                               /* down to the bottom at once             */
drop_shape(void)
{
     int rows;

     rows=0;
     erase_shape(1);
     while (move_down(1)) {
          rows++;
     }
     game->score+=rows*10L;
     if (rows > 0) {
          play_sound(SND_DROP);
     }
     draw_shape(1);
     land_shape();
}

void                               /* the shape has come to rest             */
land_shape(void)
{
     game->state|=ST_CHECK|ST_HOLD|ST_BUSY;
     rest_cursor();
     play_sound(SND_LAND);
     game->score+=count_bits()*5L;
     game->nshapes++;
     game->nbits+=count_bits();
}

int                                /* returns 0 if there is no room          */
move_down(
int quiet)                         /*   1 = do not show it                   */
{
     int x;
     int y;
#ifdef GCWINNT
     unsigned short bit;
#else
     unsigned bit;
#endif

     erase_shape(0);
     if (!shape_fits(game->x,game->y+1)) {
          draw_shape(0);
          return(0);
     }
     bit=TOPBIT;
     for (x=game->x ; x < game->x+SHPSIZ ; x++) {
          if (game->cur.bits&bit) {
               clear_cell(!quiet,x,game->y);
          }
          bit>>=1;
     }
     game->y++;
     bit=TOPBIT;
     for (y=game->y ; y < game->y+SHPSIZ ; y++) {
          for (x=game->x ; x < game->x+SHPSIZ ; x++) {
               if (game->cur.bits&bit && !(game->cur.bits&(bit>>4))) {
                    set_cell(!quiet,x,y);
               }
               else if (!(game->cur.bits&bit) && game->cur.bits&(bit>>4)) {
                    clear_cell(!quiet,x,y);
               }
               bit>>=1;
          }
     }
     if (!quiet) {
          rest_cursor();
          play_sound(SND_DOWN);
     }
     return(1);
}

int                                /* returns 0 if there is no room          */
move_left(void)
{
     int x;
     int y;
#ifdef GCWINNT
     unsigned short bit;
     unsigned short bits;
#else
     unsigned bit;
     unsigned bits;
#endif

     erase_shape(0);
     if (shape_fits(game->x-1,game->y)) {
          game->x--;
          bits=game->cur.bits;
          for (y=game->y ; y < game->y+SHPSIZ ; y++) {
               bit=TOPBIT;
               for (x=game->x ; x < game->x+SHPSIZ ; x++) {
                    if (bits&bit && !(bits&(bit<<1))) {
                         set_cell(1,x,y);
                    }
                    else if (!(bits&bit) && bits&(bit<<1)) {
                         clear_cell(1,x,y);
                    }
                    bit>>=1;
               }
               if (bits&(bit<<1)) {
                    clear_cell(1,game->x+SHPSIZ,y);
               }
               bits<<=4;
          }
          rest_cursor();
          return(1);
     }
     return(0);
}

int                                /* returns 0 if there is no room          */
move_right(void)
{
     int x;
     int y;
#ifdef GCWINNT
     unsigned short bit;
     unsigned short bits;
     unsigned short row;
#else
     unsigned bit;
     unsigned bits;
     unsigned row;
#endif

     erase_shape(0);
     if (shape_fits(game->x+1,game->y)) {
          game->x++;
          row=TOPROW;
          bit=TOPBIT;
          for (y=game->y ; y < game->y+SHPSIZ ; y++) {
               bits=game->cur.bits&row;
               if (bits&bit) {
                    clear_cell(1,game->x-1,y);
               }
               for (x=game->x ; x < game->x+SHPSIZ ; x++) {
                    if (bits&bit && !(bits&(bit>>1))) {
                         set_cell(1,x,y);
                    }
                    else if (!(bits&bit) && bits&(bit>>1)) {
                         clear_cell(1,x,y);
                    }
                    bit>>=1;
               }
               row>>=4;
          }
          rest_cursor();
          return(1);
     }
     return(0);
}

int                                /* is there room for the shape?           */
shape_fits(
int left,
int top)
{
     int x;
     int y;
#ifdef GCWINNT
     unsigned short bit;
#else
     unsigned bit;
#endif

     bit=TOPBIT;
     for (y=top ; y < top+SHPSIZ ; y++) {
          for (x=left ; x < left+SHPSIZ ; x++) {
               if (game->cur.bits&bit) {
                    if (y < 0) {
                         if (x < 0 || x >= WIDTH) {
                              return(0);
                         }
                    }
                    else if (!in_chute(x,y) || game->chute[y][x] > 0) {
                         return(0);
                    }
               }
               bit>>=1;
          }
     }
     return(1);
}

int                                /* returns how many bits are in the chute */
draw_shape(
int show)
{
     int x;
     int y;
     int n;
#ifdef GCWINNT
     unsigned short bit;
#else
     unsigned bit;
#endif

     n=0;
     forget_cursor();
     bit=TOPBIT;
     for (y=game->y ; y < game->y+SHPSIZ ; y++) {
          for (x=game->x ; x < game->x+SHPSIZ ; x++) {
#ifdef GCWINNT
               if (game->cur.bits&bit) {
                    if (set_cell(show,x,y)) {
                         n++;
                    }
#else
               if (game->cur.bits&bit && set_cell(show,x,y)) {
                    n++;
#endif
               }
               bit>>=1;
          }
     }
     forget_cursor();
     return(n);
}

int                                /* returns how many bits were in it       */
erase_shape(
int show)
{
     int x;
     int y;
     int n;
#ifdef GCWINNT
     unsigned short bit;
#else
     unsigned bit;
#endif

     n=0;
     forget_cursor();
     bit=TOPBIT;
     for (y=game->y ; y < game->y+SHPSIZ ; y++) {
          for (x=game->x ; x < game->x+SHPSIZ ; x++) {
#ifdef GCWINNT
               if (game->cur.bits&bit) {
                    if (clear_cell(show,x,y)) {
                         n++;
                    }
#else
               if (game->cur.bits&bit && clear_cell(show,x,y)) {
                    n++;
#endif
               }
               bit>>=1;
          }
     }
     forget_cursor();
     return(n);
}

int                                /* returns 0 if it is not in the chute    */
set_cell(
int show,
int x,
int y)
{
     if (in_chute(x,y)) {
          game->chute[y][x]=(game->cur.color<<4)+1;
          if (show) {
               go_to_cell(x,y);
               send_color(game->cur.color,BLACK);
               chious(gamechan,"██");
          }
          return(1);
     }
     return(0);
}

int                                /* returns 0 if it is not in the chute    */
clear_cell(
int show,
int x,
int y)
{
     if (in_chute(x,y)) {
          game->chute[y][x]=0;
          if (show) {
               go_to_cell(x,y);
               send_color(game->fore,BLACK);
               chious(gamechan,"  ");
          }
          return(1);
     }
     return(0);
}

void                               /* a quarter turn to the left             */
turn_shape(void)
{
     int y;
     int x;
#ifdef GCWINNT
     unsigned short from;
     unsigned short column;
     unsigned short bits;
     unsigned short to;
#else
     unsigned from;
     unsigned column;
     unsigned bits;
     unsigned to;
#endif

     bits=0;
     to=TOPBIT;
     column=LEFTCOL;
     for (y=0 ; y < SHPSIZ ; y++) {
          from=column;
          for (x=0 ; x < SHPSIZ ; x++) {
               if (game->cur.bits&from) {
                    bits|=to;
               }
               to>>=1;
               from>>=4;
          }
          column<<=1;
     }
     game->cur.bits=bits;
}

void                               /* upside down                            */
flip_shape(void)
{
#ifdef GCWINNT
     unsigned short old;
#else
     unsigned old;
#endif

     old=game->cur.bits;
     game->cur.bits=0;
     game->cur.bits|=(old&0xF000)>>12;
     game->cur.bits|=(old&0x000F)<<12;
     game->cur.bits|=(old&0x0F00)>>4;
     game->cur.bits|=(old&0x00F0)<<4;
}

int                                /* puts the lowest full row in game->row  */
find_full_row(void)
{
     int x;
     int y;
     int n;

     for (y=HEIGHT-1 ; y >= 0 ; y--) {
          n=0;
          for (x=0 ; x < WIDTH ; x++) {
               if (game->chute[y][x] > 0) {
                    n++;
               }
          }
          if (n == WIDTH) {
               game->row=y;
               return(1);
          }
          if (n == 0) {
               break;
          }
     }
     return(0);
}

int                                /* the row above comes down; returns how  */
shift_row(void)                    /*   many bits it had                     */
{
     int x;
     int n;

     forget_cursor();
     n=0;
     for (x=0 ; x < WIDTH ; x++) {
#ifdef GCWINNT
          if (game->row > 0 && (*(game->chute+game->row-1))[x] > 0) {
               game->cur.color=(*(game->chute+game->row-1))[x]>>4;
#else
          if (game->row > 0 && game->chute[game->row-1][x] > 0) {
               game->cur.color=game->chute[game->row-1][x]>>4;
#endif
               set_cell(1,x,game->row);
               n++;
          }
          else {
               clear_cell(1,x,game->row);
          }
     }
     game->row--;
     return(n);
}

int                                /* draw a row again, from the bottom up;  */
refill_row(void)                   /*   returns how many bits it has         */
{
     int x;
     int color;
     int n;

     forget_cursor();
     n=0;
     if (--game->row >= 0) {
          color=game->cur.color;
          for (x=0 ; x < WIDTH ; x++) {
               if (game->chute[game->row][x]) {
                    game->cur.color=game->chute[game->row][x]>>4;
                    set_cell(1,x,game->row);
                    n++;
               }
          }
          game->cur.color=color;
     }
     return(n);
}

int
in_chute(
int x,
int y)
{
     return(x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void                               /* the next go_to_cell() says it all      */
forget_cursor(void)
{
     game->curx=-1;
     game->cury=-1;
}

void
go_to_cell(                        /* in the shortest way                    */
int x,
int y)
{
     if (game->cury == y && game->curx < x) {
          if (x-game->curx > 1) {
#ifdef GCWINNT
               cursor_right((x-game->curx)*2-2);
#else
               cursor_right((x-game->curx-1)*2);
#endif
          }
     }
     else {
#ifdef GCWINNT
          cursor_to(x*2+CHUTEX+2,y+CHUTEY);
#else
          cursor_to((x+1)*2+CHUTEX,y+CHUTEY);
#endif
     }
     game->curx=x;
     game->cury=y;
}

int                                /* bits of the falling shape              */
count_bits(void)
{
     int n;
#ifdef GCWINNT
     unsigned short bits;
#else
     unsigned bits;
#endif

     n=0;
     for (bits=game->cur.bits ; bits > 0 ; bits<<=1) {
          if (bits&TOPBIT) {
               n++;
          }
     }
     return(n);
}

#ifdef GCWINNT
/* the ANSI sequences are made by hand, without spr(): on the DOS hosts this
   code runs in interrupts */
#else
/* the ANSI sequences are made by hand: spr() is not for interrupts */
#endif

void
cursor_right(
int n)
{
     seqend=sequence;
     *seqend++='\33';
     *seqend++='[';
     if (n > 9) {
          *seqend++=n/10+'0';
     }
     *seqend++=n%10+'0';
     *seqend++='C';
     *seqend++='\0';
     chious(gamechan,sequence);
}

void
cursor_to(
int x,
int y)
{
     seqend=sequence;
     *seqend++='\33';
     *seqend++='[';
     if (y > 9) {
          *seqend++=y/10+'0';
     }
     *seqend++=y%10+'0';
     *seqend++=';';
     if (x > 9) {
          *seqend++=x/10+'0';
     }
     *seqend++=x%10+'0';
     *seqend++='H';
     *seqend++='\0';
     chious(gamechan,sequence);
}

void
send_color(                        /* if it is not the present one           */
int fore,
int back)
{
     char bold;

#ifdef GCWINNT
     if (game->options&OPT_COLOR) {
          if (game->fore != fore || game->back != back) {
               game->fore=fore;
               game->back=back;
               bold=fore > 7 ? '1' : '0';
               fore=fore%8+30;
               back+=40;
               seqend=sequence;
               *seqend++='\33';
               *seqend++='[';
               *seqend++=bold;
               *seqend++=';';
               *seqend++=fore/10+'0';
               *seqend++=fore%10+'0';
               *seqend++=';';
               *seqend++=back/10+'0';
               *seqend++=back%10+'0';
               *seqend++='m';
               *seqend++='\0';
               chious(gamechan,sequence);
          }
#else
     if (game->options&OPT_COLOR &&
         (game->fore != fore || game->back != back)) {
          game->fore=fore;
          game->back=back;
          bold=fore > 7 ? '1' : '0';
          fore=fore%8+30;
          back+=40;
          seqend=sequence;
          *seqend++='\33';
          *seqend++='[';
          *seqend++=bold;
          *seqend++=';';
          *seqend++=fore/10+'0';
          *seqend++=fore%10+'0';
          *seqend++=';';
          *seqend++=back/10+'0';
          *seqend++=back%10+'0';
          *seqend++='m';
          *seqend++='\0';
          chious(gamechan,sequence);
#endif
     }
}

void
play_sound(
int sound)
{
     static char *sounds[]={       /* ANSI music, by SND_                    */
          "MLO0B100",
          "MLO5G100",
          "MLO5G100F100E100D100C100B100A100",
          "MLO5A200B200C200D200E200F200G200",
          "MLO3A200B200C200D200E200F200G200",
          "MLO3G100A100F100B100E100C100D100",
          "MLO3A20C20E20G20"
     };

     if (game->options&OPT_SOUND) {
          chious(gamechan,"\33[");
          chious(gamechan,sounds[sound]);
          chiout(gamechan,14);
     }
}

void                               /* put the cursor out of the way          */
rest_cursor(void)
{
     cursor_to(HOMEX,1);
}

void                               /* at every tick of the clock             */
#ifdef GCWINNT
blx_timer(void)                    /*   (it also writes a line to BLOX.LOG)  */
#else
blx_timer(void)
#endif
{
#ifdef GCWINNT
     log_line("blxrti(): !","BLOX.LOG","",1);
#endif
     for (gamechan=0 ; gamechan < nterms ; gamechan++) {
          if (usroff(gamechan)->state == modstt) {
               game=games[gamechan];
               if (usroff(gamechan)->substt == INGAME &&
                   !(game->state&ST_HOLD)) {
                    if (game->state&ST_ENTER) {
                         game->state&=~ST_ENTER;
                         game->state|=ST_PLAY;
                         while (game->y++ < 0) {
                              if (draw_shape(0)) {
                                   break;
                              }
                         }
                         draw_shape(1);
                         rest_cursor();
#ifdef GCWINNT
                         game->ticks=0;
#endif
                    }
                    else if (game->state&ST_REFILL) {
                         game->state|=ST_PLAY|ST_HOLD;
                         game->row=HEIGHT;
                         draw_shape(1);
#ifdef GCWINNT
                         game->ticks=0;
#endif
                    }
                    else if (++game->ticks == (12-game->level)*2) {
                         if (!move_down(0)) {
                              land_shape();
                         }
#ifdef GCWINNT
                         game->ticks=0;
#endif
                    }
#ifndef GCWINNT
                    else {
                         continue;
                    }
                    game->ticks=0;
#endif
               }
          }
     }
#ifdef GCWINNT
}

void                               /* the thread takes the place of the timer */
start_thread(void)                 /*   interrupt of DOS, rtihdlr()          */
{
     DWORD error;

     if ((blxdll=GetModuleHandle("SFABLX.DLL")) != NULL) {
          audit_line("MODULE HANDLE",
                     spr2("Blox got module handle [$%X]",blxdll),"SFABLX");
          if ((timerthread=CreateThread(NULL,0,
                                        (LPTHREAD_START_ROUTINE)timer_thread,
                                        NULL,0,&threadid)) == NULL) {
               error=GetLastError();
               catastro(spr2("Blox thread creation error! code=[%lu]",error),
                        "BLOX.LOG","",1);
          }
          else {
               audit_line("THREAD STARTED",
                          spr2("Thread ID [%d]",timerthread),"SFABLX");
          }
     }
     else {
          error=GetLastError();
          catastro(spr2("Blox couldn't get Module Handle! Errcode=[%lu]",
                        error));
     }
}

DWORD
timer_thread(
LPVOID arg)
{
     for ( ; ; ) {
          blx_timer();
          SleepEx(55,FALSE);
     }
     return((DWORD)arg);
#endif
}

char                               /* a key, or -1 = all output is sent      */
blx_key(
int chan,
int key)
{
     gamechan=chan;
     game=games[chan];
     if (key == -1) {
          if (game->state&ST_PLAY) {
               if (game->state&ST_CHECK) {
                    game->state&=~ST_CHECK;
                    if (find_full_row()) {
                         game->score+=1000L;
                         if (++game->nrows%5 == 0 && game->level < TOPLEVEL) {
                              game->level++;
                         }
                         game->state|=ST_SHIFT;
                         rest_cursor();
                         play_sound(SND_ROW);
                    }
                    else {
                         game->state&=~ST_PLAY;
                         chiinj(gamechan,CYCLE);
                    }
               }
               else if (game->state&ST_SHIFT) {
                    if (!shift_row()) {
                         game->state&=~ST_SHIFT;
                         game->state|=ST_CHECK;
                         rest_cursor();
                    }
               }
               else if (game->state&ST_REFILL) {
                    if (!refill_row()) {
                         rest_cursor();
                         game->state&=~(ST_REFILL|ST_HOLD);
                    }
               }
               else {
                    game->state&=~ST_BUSY;
               }
          }
     }
     else if (!(game->state&ST_BUSY)) {
          game->state|=ST_BUSY;
          if (game->state&ST_WAIT) {
               game->state&=~ST_WAIT;
               if (game->state&ST_OVER) {
                    chiinj(gamechan,CYCLE);
               }
               else {
                    game->state&=~ST_HOLD;
               }
          }
          else {
               key&=eurmsk;
               if (key >= 'a' && key <= 'z') {
                    key&=~('a'-'A');
               }
               switch (key) {
               case '8':
                    rotate_shape(FLIP);
                    break;
               case '4':
                    move_left();
                    break;
               case '5':
                    move_down(0);
                    break;
               case ' ':
                    drop_shape();
                    break;
               case '6':
                    move_right();
                    break;
               case '7':
                    rotate_shape(TURN_LEFT);
                    break;
               case '9':
                    rotate_shape(TURN_RIGHT);
                    break;
               case 'P':
                    game->state&=~ST_BUSY;
                    game->state|=ST_HOLD|ST_WAIT;
                    break;
               case 'R':
                    game->state&=~ST_PLAY;
                    game->state|=ST_HOLD|ST_DRAW;
                    chiinj(gamechan,CYCLE);
                    break;
               case 'S':
                    if (game->options&OPT_SOUND) {
                         game->options&=~OPT_SOUND;
                    }
                    else {
                         game->options|=OPT_SOUND;
                    }
                    break;
               case 'Q':
               case 'X':
                    game->state|=ST_OVER|ST_HOLD;
                    chiinj(gamechan,CYCLE);
                    break;
               }
          }
     }
     return(0);
}

/*--- calls from the host -------------------------------------------------*/

void                               /* a status of the channel                */
blx_stsrou(void)
{
     set_up();
     switch (status) {
     case CYCLE:
          switch (usrptr->substt) {
          case RDFILE:
               if (!showpage(&blxptr->fp)) {
                    show_prompt(CAN_RESET() ? BLXSPMT : BLXPMT);
                    outprf(usrnum);
               }
               return;
          case INGAME:
               if (blxptr->state&ST_OVER) {
                    blxptr->state&=~ST_OVER;
                    leave_game();
               }
               else if (blxptr->state&ST_DRAW) {
                    draw_screen();
               }
               else {
                    next_shape();
               }
               break;
          }
          dfsthn();
          return;
     case OUTMT:
          if (blxptr->state&ST_OVER) {
               blxptr->state&=~ST_BUSY;
          }
          else if (blxptr->state&ST_NEXT) {
               btuoes(usrnum,0);
               blxptr->state&=~(ST_NEXT|ST_HOLD);
          }
          else if (blxptr->state&ST_DRAW) {
               switch (++blxptr->step) {
               case 1:
                    prfmsg(COPYRT);
                    outprf(usrnum);
                    break;
               case 2:
                    prfmsg(KEYHLP);
                    outprf(usrnum);
                    break;
               case 3:
                    draw_chute();
                    break;
               case 4:
                    prfmsg(SCRSTF);
                    outprf(usrnum);
                    break;
               default:
                    blxptr->state&=~ST_DRAW;
                    if (blxptr->cur.bits) {
                         show_status();
                         show_next();
                         blxptr->state|=ST_REFILL|ST_NEXT;
                    }
                    else {
                         pick_shape();
                         next_shape();
                    }
               }
          }
          break;
     }
     dfsthn();
}

int                                /* users who play or are about to         */
count_players(void)
{
     int i;
     int n;

     n=0;
     for (i=0 ; i < nterms ; i++) {
          if (usroff(i)->usrcls == ACTUSR && usroff(i)->state == modstt) {
               switch (usroff(i)->substt) {
               case BGNLVL:
               case INGAME:
                    n++;
                    break;
               }
          }
     }
     return(n);
}

void                               /* a user hangs up                        */
blx_huprou(void)
{
     if (usrptr->state == modstt) {
          set_up();
          closefile(&blxptr->fp);
          if (usrptr->substt == INGAME) {
               leave_game();
          }
          btuclo(usrnum);
     }
}

void                               /* the host goes down                     */
blx_finrou(void)
{
     if (blxmb != NULL) {
          clsmsg(blxmb);
          blxmb=NULL;
     }
     dfaClose(blxdat);
#ifdef GCWINNT
     if (timerthread != NULL) {
          if (TerminateThread(timerthread,0)) {
               audit_line("THEAD STOPPED",
                          spr2("Thread ID [%d]",timerthread),"SFABLX");
          }
     }
#endif
}
