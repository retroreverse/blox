#ifdef GCWINNT
/***************************************************************************
 *   AUDLINE.C                                                             *
 *                                                                         *
 *   Lines of a module for the audit trail, and an audit file of its own.  *
 ***************************************************************************/
#else
/***************************************************************************
 *   AUDLINE.C                                                             *
 *                                                                         *
 *   Writes a line of a module to the audit trail.                         *
 ***************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"
#ifdef GCWINNT
#include "DATETIME.H"

static int audopen=0;              /* 1 = there is an audit file             */
static FILE *audfile=NULL;
#endif

void
audit_line(                        /* "<module>: <title>", from no channel   */
char *title,
char *text,                        /*   its first 62 characters are shown    */
char *modname)
{
     int chan;

     chan=usrnum;
     usrnum=-1;
     shocst(spr2("%s: %s",modname,title),spr2("%-.62s",text));
     usrnum=chan;
}
#ifdef GCWINNT

void
audit_to_file(                     /* the same in the audit file, laid out   */
char *title,                       /*   as the host's audit trail            */
char *text,
char *modname)
{
     char *line;

     if (audopen) {
          line=spr2("%s %s %s Console\n",format_time(10,now()),
                    format_date(1,today()),
                    spr2("%-32.32s",spr2("%s: %s",modname,title)));
          fwrite(line,strlen(line),1,audfile);
          line=spr2("%-.62s\n",text);
          fwrite(line,strlen(line),1,audfile);
     }
}

int                                /* returns 1 if it is open                */
open_audit_file(
char *name)
{
     if ((audfile=fopen(name,"at")) != NULL) {
          audopen=1;
     }
     return(audopen);
}

void
close_audit_file(void)
{
     if (audfile != NULL) {
          fclose(audfile);
          audfile=NULL;
          audopen=0;
     }
}
#endif
