/***************************************************************************
 *   SFABLX.H                                                              *
 *                                                                         *
 *   Blox (Soft Arts Ltd.): records and constants of SFABLX.C.             *
 ***************************************************************************/
#ifdef GCWINNT
#ifndef SFABLX_H
#define SFABLX_H

#include "SFABLXM.H"               /* message and option numbers             */

#define WIDTH    10                /* columns of the chute                   */
#define HEIGHT   22                /* rows of the chute                      */
#define SHPSIZ   4                 /* a shape fits in 4 by 4 bits            */
#define NSHAPES  9                 /* kinds of shapes                        */
#define NCOLORS  13                /* colors that shapes have                */
#define TOPLEVEL 9                 /* highest level                          */
#define NSCORES  10                /* players in the list of high scores     */

#define TOPBIT   0x8000            /* upper left bit of a shape              */
#define TOPROW   0xF000            /*   its upper row                        */
#define LEFTCOL  0x1000            /*   lower left bit, first of a turn      */

/* columns and rows of the screen */
#define CHUTEX   41                /* left edge of the chute                 */
#define CHUTEY   2                 /* its first row                          */
#define NEXTX    68                /* the next shape                         */
#define NEXTY    19
#define HOMEX    43                /* where the cursor rests                 */

/* Colors: the names are those of <conio.h>, which the SDK's headers bring in.
   ANSI counts red and blue the other way round, so what is called red here
   is blue on the screen. */

struct shape {                     /* a shape, falling or next               */
     int kind;                     /* +0  not used                           */
     unsigned short bits;          /* +4  4 rows of 4 bits, top row highest  */
     int color;                    /* +8  its color, 1 to 15                 */
};

struct blxvda {                    /* what is kept for each channel          */
     struct shape cur;             /* +000 the falling shape                 */
     int x;                        /* +00C   its column                      */
     int y;                        /* +010   its row, negative = above       */
     struct shape next;            /* +014 the shape after it                */
     char chute[HEIGHT][WIDTH];    /* +020 0 = free, else color*16+1         */
     long score;                   /* +0FC                                   */
     int level;                    /* +100 0 to TOPLEVEL                     */
     int nshapes;                  /* +104 shapes played                     */
     int nbits;                    /* +108 bits played                       */
     int nrows;                    /* +10C rows cleared                      */
     int row;                      /* +110 row that is being worked on       */
     int step;                     /* +114 part of the screen being drawn    */
     int ticks;                    /* +118 since the shape last fell         */
     int curx;                     /* +11C where the cursor is in the chute, */
     int cury;                     /* +120   -1 = elsewhere                  */
     int fore;                     /* +124 colors that were sent last        */
     int back;                     /* +128                                   */
     char dfltchr;                 /* +12C default answer of the prompt      */
     FILE *fp;                     /* +130 the file that is being shown      */
     int options;                  /* +134 OPT_ flags                        */
     int state;                    /* +138 ST_ flags                         */
};

#define OPT_EXIT  0x01             /* leaves the module                      */
#define OPT_COLOR 0x02             /* has ANSI colors                        */
#define OPT_SOUND 0x04             /* wants to hear ANSI music               */

#define ST_DRAW   0x001            /* the screen is being drawn              */
#define ST_BUSY   0x002            /* no keys until the output is sent       */
#define ST_WAIT   0x004            /* waits for any key                      */
#define ST_HOLD   0x008            /* nothing falls                          */
#define ST_NEXT   0x010            /* a shape was just shown                 */
#define ST_REFILL 0x020            /* the chute is being drawn again         */
#define ST_ENTER  0x040            /* a new shape comes in                   */
#define ST_CHECK  0x080            /* look for full rows                     */
#define ST_SHIFT  0x100            /* rows are moving down                   */
#define ST_OVER   0x200            /* the game is over                       */
#define ST_PLAY   0x400            /* a shape is in the chute                */

struct hiscore {                   /* the only record of SFABLX.DAT          */
     char key[4];                  /* +000 "key"                             */
     long score[NSCORES];          /* +004 best first                        */
     char userid[NSCORES][UIDSIZ]; /* +02C who                               */
     short date[NSCORES];          /* +158   and when                        */
     short time[NSCORES];          /* +16C                                   */
     char spare[120];              /* +180                                   */
};

struct kind {                      /* a kind of shape                        */
     int number;                   /* +0  not used                           */
     char *bits;                   /* +4  its 16 bits as a text              */
};

/* rotate_shape(): how */
#define TURN_LEFT  1
#define TURN_RIGHT 2
#define FLIP       3

/* play_sound(): index of sounds[] */
#define SND_DOWN 0
#define SND_LAND 1
#define SND_DROP 2
#define SND_ROW  3
#define SND_TURN 4

#define IS_MASTER() ((usrptr->flags&MASTER) ? 1 : 0)
                                   /* may the user clear the high scores?    */
#define CAN_RESET() (IS_MASTER() || (resetkey != "" && has_key(resetkey)))

#endif
#else
#ifndef SFABLX_H
#define SFABLX_H

#include "SFABLXM.H"               /* message and option numbers             */

#define WIDTH    10                /* columns of the chute                   */
#define HEIGHT   22                /* rows of the chute                      */
#define SHPSIZ   4                 /* a shape fits in 4 by 4 bits            */
#define NSHAPES  9                 /* kinds of shapes                        */
#define NCOLORS  13                /* colors that shapes have                */
#define TOPLEVEL 9                 /* highest level                          */
#define NSCORES  10                /* players in the list of high scores     */

#define TOPBIT   0x8000            /* upper left bit of a shape              */
#define TOPROW   0xF000            /*   its upper row                        */
#define LEFTCOL  0x1000            /*   lower left bit, first of a turn      */

/* columns and rows of the screen */
#define CHUTEX   41                /* left edge of the chute                 */
#define CHUTEY   2                 /* its first row                          */
#define NEXTX    66                /* the next shape                         */
#define NEXTY    19
#define HOMEX    43                /* where the cursor rests                 */

/* Colors.  ANSI counts them in this order, plus 8 for the bright ones.  The
   Worldgroup 3 SDK brings its own names in, those of <conio.h>, where red and
   blue are the other way round: that version shows other colors than the
   others do. */
#ifndef GCDOS
enum {
     BLACK,RED,GREEN,BROWN,BLUE,MAGENTA,CYAN,LIGHTGRAY,
     DARKGRAY,LIGHTRED,LIGHTGREEN,YELLOW,LIGHTBLUE,LIGHTMAGENTA,LIGHTCYAN,WHITE
};
#endif

struct shape {                     /* a shape, falling or next               */
     int kind;                     /* +0  not used                           */
     unsigned bits;                /* +2  4 rows of 4 bits, top row highest  */
     int color;                    /* +4  its color, 1 to 15                 */
};

struct blxvda {                    /* what is kept for each channel          */
     struct shape cur;             /* +000 the falling shape                 */
     int x;                        /* +006   its column                      */
     int y;                        /* +008   its row, negative = above       */
     struct shape next;            /* +00A the shape after it                */
     char chute[HEIGHT][WIDTH];    /* +010 0 = free, else color*16+1         */
     long score;                   /* +0EC                                   */
     int level;                    /* +0F0 0 to TOPLEVEL                     */
     int nshapes;                  /* +0F2 shapes played                     */
     int nbits;                    /* +0F4 bits played                       */
     int nrows;                    /* +0F6 rows cleared                      */
     int row;                      /* +0F8 row that is being worked on       */
     int step;                     /* +0FA part of the screen being drawn    */
     int ticks;                    /* +0FC since the shape last fell         */
     int curx;                     /* +0FE where the cursor is in the chute, */
     int cury;                     /* +100   -1 = elsewhere                  */
     int fore;                     /* +102 colors that were sent last        */
     int back;                     /* +104                                   */
     char dfltchr;                 /* +106 default answer of the prompt      */
     FILE *fp;                     /* +107 the file that is being shown      */
     int options;                  /* +10B OPT_ flags                        */
     int state;                    /* +10D ST_ flags                         */
};

#define OPT_EXIT  0x01             /* leaves the module                      */
#define OPT_COLOR 0x02             /* has ANSI colors                        */
#define OPT_SOUND 0x04             /* wants to hear ANSI music               */

#define ST_DRAW   0x001            /* the screen is being drawn              */
#define ST_BUSY   0x002            /* no keys until the output is sent       */
#define ST_WAIT   0x004            /* waits for any key                      */
#define ST_HOLD   0x008            /* nothing falls                          */
#define ST_NEXT   0x010            /* a shape was just shown                 */
#define ST_REFILL 0x020            /* the chute is being drawn again         */
#define ST_ENTER  0x040            /* a new shape comes in                   */
#define ST_CHECK  0x080            /* look for full rows                     */
#define ST_SHIFT  0x100            /* rows are moving down                   */
#define ST_OVER   0x200            /* the game is over                       */
#define ST_PLAY   0x400            /* a shape is in the chute                */

struct hiscore {                   /* the only record of SFABLX.DAT          */
     char key[4];                  /* +000 "key"                             */
     long score[NSCORES];          /* +004 best first                        */
     char userid[NSCORES][UIDSIZ]; /* +02C who                               */
     int date[NSCORES];            /* +158   and when                        */
     int time[NSCORES];            /* +16C                                   */
     char spare[122];              /* +180                                   */
};

struct kind {                      /* a kind of shape                        */
     int number;                   /* +0  not used                           */
     char *bits;                   /* +2  its 16 bits as a text              */
};

/* rotate_shape(): how */
#define TURN_LEFT  1
#define TURN_RIGHT 2
#define FLIP       3

/* play_sound(): index of sounds[] */
#define SND_DOWN 0
#define SND_LAND 1
#define SND_DROP 2
#define SND_ROW  3
#define SND_TURN 4

#define IS_MASTER() ((usrptr->flags&MASTER) ? 1 : 0)
                                   /* may the user clear the high scores?    */
#define CAN_RESET() (IS_MASTER() || (resetkey != "" && has_key(resetkey)))

#endif
#endif
