/* DATETIME.H: more routines of DATETIME.C, besides those in SFALIB.H */
#ifndef DATETIME_H
#define DATETIME_H

extern char *format_time(short style,unsigned short time);
extern char *format_date(short style,unsigned short date);
extern char *format_weekday(short style,unsigned short date);
extern short day_of_week(unsigned short date);
extern unsigned short date_today(void);
extern unsigned short time_now(void);
extern short parse_date(char *s);
extern short parse_time(char *s);
extern short day_number(unsigned short date);
extern short date_of_day(short days);
extern short is_date(char *s);
extern unsigned long date_and_time(void);
extern long seconds_since(void);
extern short days_in_month(short month,short year);
extern int is_leap_year(short year);
extern void capitals(char *s);
extern char *next_text(void);

#endif
