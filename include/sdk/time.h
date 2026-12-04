#ifndef TIME_H
#define TIME_H

typedef long time_t;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

/* PORTING: the game links the SDK's mktime and its struct tm. A host libc's mktime takes a larger
   struct tm and writes past the game's: give the game the SDK's version under another name. */
time_t mktime(struct tm *tim_p);
#endif
