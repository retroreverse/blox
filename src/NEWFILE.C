/***************************************************************************
 *   NEWFILE.C                                                             *
 *                                                                         *
 *   Replaces a module's data file with an empty one.                      *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
int                                /* copies GCVIRDAT\<name>.VIR over         */
new_data_file(                     /*   <name>.DAT; returns 1 if it worked   */
char *name,
char *modname)                     /*   for the audit trail                  */
#else
int                                /* copies <name>.VIR over <name>.DAT;     */
new_data_file(                     /*   returns 1 if it worked               */
char *name,
char *modname)                     /*   for the audit trail                  */
#endif
{
     FILE *in;
     FILE *out;
     long copied;
     long size;
#ifdef GCWINNT
     char *path;
     struct ffblk fb;
#else
#ifdef GCDOS
     char *path;
     struct ffblk fb;
#endif
#endif

     copied=0L;
#ifdef GCWINNT
     path=spr2("GCVIRDAT\\%s%s",name,".VIR");
     if ((in=fopen(path,"rb")) != NULL) {
          if (fndfile(&fb,path,0)) {
               size=fb.ff_fsize;
          }
          else {
               size=-1L;
          }
#else
#ifdef GCDOS
     path=spr2("%s%s",name,".VIR");
     if ((in=fopen(path,"rb")) != NULL) {
          if (fndfile(&fb,path,0)) {
               size=fb.ff_fsize;
          }
          else {
               size=-1L;
          }
#else
     if ((in=fopen(spr2("%s%s",name,".VIR"),"rb")) != NULL) {
          size=filelength(fileno(in));
#endif
#endif
          if (size != -1L) {
               if ((out=fopen(spr2("%s%s",name,".DAT"),"wb")) != NULL) {
                    while (!feof(in) && copied < size) {
                         fputc(fgetc(in),out);
                         copied++;
                    }
                    fclose(out);
                    if (size == copied) {
                         return(1);
                    }
                    else {
                         audit_line("File Maintenance",
                                    spr2("Error copying new %s file!",
                                         spr2("%s%s",name,".DAT")),modname);
                    }
               }
               else {
                    audit_line("File Maintenance",
                               spr2("Couldn't create new %s file!",
                                    spr2("%s%s",name,".DAT")),modname);
               }
          }
          else {
               audit_line("File Maintenance",
                          spr2("Couldn't read size of %s file!",
                               spr2("%s%s",name,".VIR")),modname);
          }
          fclose(in);
     }
     else {
          audit_line("File Maintenance",
                     spr2("%s file is missing!",
                          spr2("%s%s",name,".VIR")),modname);
     }
     return(0);
}
