/***************************************************************************
 *   DATETIME.C                                                            *
 *                                                                         *
 *   Text of dates and times.  Both are packed as DOS does.  An even style *
 *   gives small letters and an odd one capitals, or the other way round;  *
 *   the other choices depend on its range.                                *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"
#include "DATETIME.H"

short monthday[]={                 /* days before each month, from [1]       */
     0,0,31,59,90,120,151,181,212,243,273,304,334,365
};

char monthtxt[10];
char yeartxt[5];

char *
time_text(                         /* the time of day                        */
short style)
{
     return(format_time(style,time_now()));
}

char *
date_text(                         /* the date                               */
short style)
{
     return(format_date(style,date_today()));
}

char *
weekday_text(                      /* the day of the week                    */
short style)
{
     return(format_weekday(style,date_today()));
}

char *
format_time(                       /* 0-9 with seconds, 10-19 without; 0, 1, */
short style,                       /*   10 and 11 are the 24-hour clock      */
unsigned short time)
{
     char *s;
     short hour,min,sec,pm;

     s=next_text();
     pm=0;
     if ((hour=(time>>11)&31) >= 12) {
          pm=1;
          if (style != 0 && style != 10) {
               if ((hour%=12) == 0) {
                    hour=12;
               }
          }
     }
     min=(time>>5)&63;
     sec=time&31;
     sprintf(s,style >= 10 ? "%02d:%02d" : "%02d:%02d:%02d",hour,min,sec);
     switch (style) {
     case 2:
     case 3:
     case 6:
     case 7:
     case 12:
     case 13:
     case 16:
     case 17:
          strcat(s," ");
          break;
     }
     switch (style) {
     case 0:
     case 1:
     case 10:
     case 11:
          break;
     default:
          strcat(s,pm ? "p" : "a");
          if (style%2) {
               strcat(s,"m");
          }
          break;
     }
     if ((style >= 2 && style <= 5) || (style >= 12 && style <= 15)) {
          capitals(s);
     }
     return(s);
}

char *monthname[]={
     "January","February","March","April","May","June","July","August",
     "September","October","November","December"
};

char *
format_date(
short style,
unsigned short date)
{
     short month,day,year;
     char *s,sep;

     s=next_text();
     if ((month=(date>>5)&15) <= 0) {
          month=1;
     }
     if ((day=date&31) <= 0) {
          day=1;
     }
     year=((date>>9)&127)+1980;
     sprintf(monthtxt,style > 19 ? "%s" : "%-3.3s",monthname[month-1]);
     sprintf(yeartxt,(style > 8 && style < 30) || style > 32 ? "%04d" : "%02d",
             (style > 8 && style < 30) || style > 32 ? year : year%100);
     if ((style > 2 && style < 6) || (style > 11 && style < 15) ||
         style == 18 || style == 20) {
          capitals(monthtxt);
     }
     switch (style%3) {
     case 0:
          sep=' ';
          break;
     case 1:
          sep='/';
          break;
     default:
          sep='-';
          break;
     }
     switch (style) {
     case 0:                       /* month, day, year                       */
     case 1:
     case 2:
     case 9:
     case 10:
     case 11:
          sprintf(s,"%02d%c%02d%c%s",month,sep,day,sep,yeartxt);
          break;
     case 18:                      /* January 31, 1998                       */
     case 19:
     case 20:
     case 21:
          sprintf(s,"%s %02d, %s",monthtxt,day,yeartxt);
          break;
     case 30:                      /* day, month, year                       */
     case 31:
     case 32:
     case 39:
     case 40:
     case 41:
          sprintf(s,"%02d%c%02d%c%s",day,sep,month,sep,yeartxt);
          break;
     default:                      /* 31-Jan-98                              */
          sprintf(s,"%02d%c%s%c%s",day,sep,monthtxt,sep,yeartxt);
          break;
     }
     return(s);
}

char *weekname[]={
     "Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"
};

char *
format_weekday(                    /* 1, 2 or 3 letters, or the whole name   */
short style,
unsigned short date)
{
     char *s;

     s=next_text();
     sprintf(s,"%s",weekname[day_of_week(date)]);
     if (style%2) {
          capitals(s);
     }
     if (style == 0) {
          s[1]='\0';
     }
     else if (style < 3) {
          s[2]='\0';
     }
     else if (style < 5) {
          s[3]='\0';
     }
     return(s);
}

short
day_of_week(                       /* 0 = Sunday                             */
unsigned short date)
{
     short day;

     day=day_number(date)%7+2;
     if (day > 6) {
          day-=7;
     }
     return(day);
}

unsigned short
date_today(void)
{
     return(today());
}

unsigned short
time_now(void)
{
     return(now());
}

short                              /* returns -1 if it is no date            */
parse_date(                        /* "1/31/98", or "1/31" of this year      */
char *s)
{
     short month,day,year;

     switch (sscanf(s,"%hd/%hd/%hd",&month,&day,&year)) {
     case 2:
          year=(((date_today()>>9)&127)+1980)%100;
     case 3:
          return((((year < 80 ? 2000 : 1900)+year-1980)<<9)+(month<<5)+day);
     default:
          return(-1);
     }
}

short                              /* returns -1 if it is no time            */
parse_time(                        /* "18:30:00", or "18:30"                 */
char *s)
{
     short hour,min,sec;

     switch (sscanf(s,"%hd:%hd:%hd",&hour,&min,&sec)) {
     case 3:
          return((hour<<11)+(min<<5)+(sec>>1));
     case 2:
          return((hour<<11)+(min<<5));
     default:
          return(-1);
     }
}

short
day_number(                        /* days since January 1, 1980             */
unsigned short date)
{
     short year,month,years,days;

     year=((date>>9)&127)+1980;
     years=year-1980;
     month=(date>>5)&15;
     days=years*365+(years+3)/4;
     days+=monthday[month];
     if (is_leap_year(year)) {
          if (month > 2) {
               days++;
          }
     }
     days+=date&31;
     return(days-1);
}

short
date_of_day(                       /* the reverse of day_number()            */
short days)
{
     short year,month,size;

     year=1980;
     while (days >= (size=is_leap_year(year)+365)) {
          days-=size;
          year++;
     }
     for (month=1 ; month <= 12 ; month++) {
          if (days < days_in_month(month,year)) {
               break;
          }
          days-=days_in_month(month,year);
     }
     return(((year-1980)<<9)+(month<<5)+days+1);
}

short
is_date(                           /* is this the text of a proper date?     */
char *s)
{
     short date,month,year,day;

     if ((date=parse_date(s)) != -1) {
          month=(date>>5)&15;
          day=date&31;
          year=((date>>9)&127)+1980;
          if (month >= 1 && month <= 12 && day >= 1 &&
              day <= days_in_month(month,year)) {
               return(1);
          }
     }
     return(0);
}

unsigned long
date_and_time(void)                /* packed, the date in the upper half     */
{
     return(((unsigned long)date_today()<<16)+time_now());
}

long
seconds_since(void)                /* seconds since January 1, 1980          */
{
     unsigned short date;
     unsigned short check;
     unsigned short time;

     do {
          date=date_today();
          time=time_now();
          check=date_today();
     } while (check != date);          /* midnight passed in between: again  */
     return(day_number(date)*86400L+((time>>11)&31)*3600L+
            ((time>>5)&63)*60L+(time&31));
}

short
days_in_month(
short month,
short year)
{
     short days;

     days=monthday[month+1]-monthday[month];
     if (is_leap_year(year) && month == 2) {
          days++;
     }
     return(days);
}

int
is_leap_year(                      /* by the Gregorian calendar              */
short year)
{
     if ((year&3) == 0 && (year%100 != 0 || year%400 == 0)) {
          return(1);
     }
     return(0);
}

void
capitals(
char *s)
{
     while (*s) {
          *s=toupper(*s);
          s++;
     }
}

char textbuf[10][20];              /* the results of the last ten calls      */
short textnum=0;                   /* the text buffer in use                 */

char *
next_text(void)                    /* the buffer that was used longest ago   */
{
     textnum=(textnum+1)%10;
     return(textbuf[textnum]);
}
