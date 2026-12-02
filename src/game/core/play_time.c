#include "game/data.h"
#include "game/core.h"
#include "sdk/time.h"
#include "sdk/libcdvd.h"

static s32 PlayTime_DiffNow(void);

sceCdCLOCK play_time_clock_now;
sceCdCLOCK play_time_total;
int play_time_paused;
sceCdCLOCK play_time_base;
sceCdCLOCK play_time_clock_start;

static s32 PlayTime_Update(void) {
    s32 r;
    sceCdCLOCK t;

    r = PlayTime_DiffNow();
    t = play_time_base;
    r += t.second + (t.minute + (t.hour + t.day * 99) * 60) * 60;
    play_time_total.second = r % 60;
    play_time_total.minute = (r / 60) % 60;
    play_time_total.hour = (r / 3600) % 99;
    play_time_total.day = r / 356400;
    return 1;
}

static inline s32 yday(sceCdCLOCK c) {
    struct tm t;

    t.tm_sec = c.second;
    t.tm_min = c.minute;
    t.tm_hour = c.hour;
    t.tm_mday = c.day - 1;
    t.tm_mon = c.month - 1;
    t.tm_year = c.year + 100;
    mktime(&t);
    return t.tm_yday;
}

static s32 PlayTime_Diff(sceCdCLOCK a, sceCdCLOCK b) {
    s32 d1 = yday(a);
    s32 d2 = yday(b);

    if (a.year != b.year) {
        s32 k;

        if (a.year % 4) {
            k = (b.year - a.year) * 365;
        } else {
            k = (b.year - a.year) * 366;
        }
        d2 += k;
    }
    return (b.second - a.second) +
           ((b.minute - a.minute) + ((b.hour - a.hour) + (d2 - d1) * 24) * 60) * 60;
}

static s32 PlayTime_DiffNow(void) {
    return PlayTime_Diff(play_time_clock_start, play_time_clock_now);
}

void PlayTime_CopyClock(sceCdCLOCK *out) {
    *out = play_time_total;
}

void PlayTime_Resume(void) {
    if (play_time_paused) {
        play_time_base = play_time_total;
        play_time_clock_start = play_time_clock_now;
        play_time_paused = 0;
    }
}

void PlayTime_Pause(void) {
    play_time_paused = 1;
}

#define BCD(x) (((x) & 0xF) + ((x) >> 4) * 10)

s32 PlayTime_Tick(void) {
    if (play_time_paused != 0) {
        return 0;
    }
    sceCdReadClock(&play_time_clock_now);
    play_time_clock_now.second = BCD(play_time_clock_now.second);
    play_time_clock_now.minute = BCD(play_time_clock_now.minute);
    play_time_clock_now.hour = BCD(play_time_clock_now.hour);
    play_time_clock_now.day = BCD(play_time_clock_now.day);
    play_time_clock_now.month = BCD(play_time_clock_now.month);
    play_time_clock_now.year = BCD(play_time_clock_now.year);
    PlayTime_Update();
    return 1;
}

void PlayTime_Load(sceCdCLOCK *t) {
    play_time_paused = 0;
    play_time_base.second = t->second;
    play_time_base.minute = t->minute;
    play_time_base.hour = t->hour;
    play_time_base.day = t->day;
    play_time_base.month = t->month;
    play_time_base.year = t->year;
    sceCdReadClock(&play_time_clock_start);
    play_time_clock_start.second = BCD(play_time_clock_start.second);
    play_time_clock_start.minute = BCD(play_time_clock_start.minute);
    play_time_clock_start.hour = BCD(play_time_clock_start.hour);
    play_time_clock_start.day = BCD(play_time_clock_start.day);
    play_time_clock_start.month = BCD(play_time_clock_start.month);
    play_time_clock_start.year = BCD(play_time_clock_start.year);
}

void PlayTime_Reset(void) {
    play_time_paused = 0;
    play_time_base.second = 0;
    play_time_base.minute = 0;
    play_time_base.hour = 0;
    play_time_base.day = 0;
    play_time_base.month = 0;
    play_time_base.year = 0;
    sceCdReadClock(&play_time_clock_start);
    play_time_clock_start.second = BCD(play_time_clock_start.second);
    play_time_clock_start.minute = BCD(play_time_clock_start.minute);
    play_time_clock_start.hour = BCD(play_time_clock_start.hour);
    play_time_clock_start.day = BCD(play_time_clock_start.day);
    play_time_clock_start.month = BCD(play_time_clock_start.month);
    play_time_clock_start.year = BCD(play_time_clock_start.year);
}
