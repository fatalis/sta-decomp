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
    s32 seconds;
    sceCdCLOCK base;

    seconds = PlayTime_DiffNow();
    base = play_time_base;
    seconds += base.second + (base.minute + (base.hour + base.day * 99) * 60) * 60;
    play_time_total.second = seconds % 60;
    play_time_total.minute = (seconds / 60) % 60;
    play_time_total.hour = (seconds / 3600) % 99;
    play_time_total.day = seconds / 356400;
    return 1;
}

static inline s32 PlayTime_YearDayInline(sceCdCLOCK clock) {
    struct tm date;

    date.tm_sec = clock.second;
    date.tm_min = clock.minute;
    date.tm_hour = clock.hour;
    date.tm_mday = clock.day - 1;
    date.tm_mon = clock.month - 1;
    date.tm_year = clock.year + 100;
    mktime(&date);
    return date.tm_yday;
}

static s32 PlayTime_Diff(sceCdCLOCK from, sceCdCLOCK to) {
    s32 day_from = PlayTime_YearDayInline(from);
    s32 day_to = PlayTime_YearDayInline(to);

    if (from.year != to.year) {
        s32 days;

        if (from.year % 4) {
            days = (to.year - from.year) * 365;
        } else {
            days = (to.year - from.year) * 366;
        }
        day_to += days;
    }
    return (to.second - from.second) +
           ((to.minute - from.minute) + ((to.hour - from.hour) + (day_to - day_from) * 24) * 60) *
                   60;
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

void PlayTime_Load(sceCdCLOCK *total) {
    play_time_paused = 0;
    play_time_base.second = total->second;
    play_time_base.minute = total->minute;
    play_time_base.hour = total->hour;
    play_time_base.day = total->day;
    play_time_base.month = total->month;
    play_time_base.year = total->year;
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
