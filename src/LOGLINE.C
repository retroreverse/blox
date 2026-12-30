/***************************************************************************
 *   LOGLINE.C                                                             *
 *                                                                         *
 *   Appends a line to a log file, for tracing.                            *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
log_line(
char *text,
char *logname,
char *flagname,                    /* not if this file exists                */
int stamp)                         /* 1 = with the date and time             */
{
     FILE *fp;
     char *prefix;

     if (flagname == "" || flagname == NULL || !file_exists(flagname)) {
          if ((fp=fopen(logname,"at")) != NULL) {
               prefix=stamp ? spr2("%s:%s ",date_text(11),time_text(0)) : "";
               fprintf(fp,"%s%s\n",prefix,text);
               fclose(fp);
          }
     }
}

int                                /* a name with wildcards does not count   */
file_exists(
char *name)
{
     struct ffblk fb;

     if (!has_wildcards(name)) {
          return(fndfile(&fb,name,0));
     }
     return(0);
}

int
has_wildcards(
char *name)
{
     if (strchr(name,'*') != NULL || strchr(name,'?') != NULL) {
          return(1);
     }
     return(0);
}
