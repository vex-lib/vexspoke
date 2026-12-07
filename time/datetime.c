/**
 * time/datetime.c, UTC date/time breakdown (Legacy: time/DateTime.java port).
 *
 * setEpochMillis carries the legacy math verbatim: floor-division chains for
 * the h/m/s/ms fields, then Hinnant's era-based civil-from-days conversion.
 * All integer, all branches, zero allocation.
 */

#include "vex.h"
#include "time/datetime.h"

#include <time.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: DateTime
 * ============================================================================
 * UTC date/time breakdown (Legacy: time/DateTime.java): setEpochMillis
 * carries the legacy math verbatim, floor-division chains for the
 * h/m/s/ms fields, then Hinnant's era-based civil-from-days conversion for
 * the calendar fields, all integer, all branches, zero allocation. The
 * DateTime struct is caller-owned; DateTime_set snapshots CLOCK_REALTIME.
 * Lives at R2 as a leaf time behavior.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Datetime (time/datetime.c)
 * ============================================================================
 * UTC date/time breakdown (Legacy: time/DateTime.java).
 *
 * STRUCT FIELDS (Mirroring time/datetime.h):
 * ----------------------------------------------------------------------------
 *   DateTime {
 *     i64 epochMillis; // epoch millis anchor
 *     i32 year; // calendar component
 *     i32 month; // 1-12
 *     i32 day; // 1-31
 *     i32 hour; // 0-23
 *     i32 minute; // 0-59
 *     i32 second; // 0-59
 *     i32 millisecond; // 0-999
 *     i32 dayOfWeek; // 1=Monday .. 7=Sunday
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - DateTime_epochMillis(dt)
 *   - DateTime_year(dt)
 *   - DateTime_month(dt)
 *   - DateTime_day(dt)
 *   - DateTime_hour(dt)
 *   - DateTime_minute(dt)
 *   - DateTime_second(dt)
 *   - DateTime_millisecond(dt)
 *   - DateTime_dayOfWeek(dt)
 *
 * Setters:
 *   - DateTime_set(dt)
 *   - setEpochMillis(dt, epochMillis)
 * ============================================================================
 */



;;GETTER
static inline i32 DateTime_dayRaw(readonly DateTime *s)
{
    return (*s).day;
}
;;SETTER
static inline fn DateTime_setDay(DateTime *s, i32 v)
{
    (*s).day = v;
}
;;GETTER
static inline i32 DateTime_dayOfWeekRaw(readonly DateTime *s)
{
    return (*s).dayOfWeek;
}
;;SETTER
static inline fn DateTime_setDayOfWeek(DateTime *s, i32 v)
{
    (*s).dayOfWeek = v;
}
;;GETTER
static inline i64 DateTime_epochMillisRaw(readonly DateTime *s)
{
    return (*s).epochMillis;
}
;;SETTER
static inline fn DateTime_setEpochMillis(DateTime *s, i64 v)
{
    (*s).epochMillis = v;
}
;;GETTER
static inline i32 DateTime_hourRaw(readonly DateTime *s)
{
    return (*s).hour;
}
;;SETTER
static inline fn DateTime_setHour(DateTime *s, i32 v)
{
    (*s).hour = v;
}
;;GETTER
static inline i32 DateTime_millisecondRaw(readonly DateTime *s)
{
    return (*s).millisecond;
}
;;SETTER
static inline fn DateTime_setMillisecond(DateTime *s, i32 v)
{
    (*s).millisecond = v;
}
;;GETTER
static inline i32 DateTime_minuteRaw(readonly DateTime *s)
{
    return (*s).minute;
}
;;SETTER
static inline fn DateTime_setMinute(DateTime *s, i32 v)
{
    (*s).minute = v;
}
;;GETTER
static inline i32 DateTime_monthRaw(readonly DateTime *s)
{
    return (*s).month;
}
;;SETTER
static inline fn DateTime_setMonth(DateTime *s, i32 v)
{
    (*s).month = v;
}
;;GETTER
static inline i32 DateTime_secondRaw(readonly DateTime *s)
{
    return (*s).second;
}
;;SETTER
static inline fn DateTime_setSecond(DateTime *s, i32 v)
{
    (*s).second = v;
}
;;GETTER
static inline i32 DateTime_yearRaw(readonly DateTime *s)
{
    return (*s).year;
}
;;SETTER
static inline fn DateTime_setYear(DateTime *s, i32 v)
{
    (*s).year = v;
}

/** Stores epoch milliseconds and derives the corresponding UTC calendar fields. */
fn setEpochMillis(DateTime *dt, i64 epochMillis) {
    DateTime_setEpochMillis(dt, epochMillis);

    i64 totalSeconds = epochMillis / 1000;
    i32 millisecond = (i32)(epochMillis % 1000);
    if (millisecond < 0) {
        millisecond += 1000;
        totalSeconds--;
    }

    i64 totalMinutes = totalSeconds / 60;
    i32 second = (i32)(totalSeconds % 60);
    if (second < 0) {
        second += 60;
        totalMinutes--;
    }

    i64 totalHours = totalMinutes / 60;
    i32 minute = (i32)(totalMinutes % 60);
    if (minute < 0) {
        minute += 60;
        totalHours--;
    }

    i64 totalDays = totalHours / 24;
    i32 hour = (i32)(totalHours % 24);
    if (hour < 0) {
        hour += 24;
        totalDays--;
    }

    i32 dayOfWeek = (i32)((totalDays + 3) % 7);
    if (dayOfWeek < 0)
        dayOfWeek += 7;
    dayOfWeek += 1;

    i64 z = totalDays + 719468;
    i64 era = (z >= 0 ? z : z - 146096) / 146097;
    i32 doe = (i32)(z - era * 146097);
    i32 yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    i32 y = yoe + (i32)(era * 400);
    i32 doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    i32 mp = (5 * doy + 2) / 153;
    i32 day = doy - (153 * mp + 2) / 5 + 1;
    i32 month = mp + (mp < 10 ? 3 : -9);
    i32 year = y + (month <= 2 ? 1 : 0);

    DateTime_setYear(dt, year);
    DateTime_setMonth(dt, month);
    DateTime_setDay(dt, day);
    DateTime_setHour(dt, hour);
    DateTime_setMinute(dt, minute);
    DateTime_setSecond(dt, second);
    DateTime_setMillisecond(dt, millisecond);
    DateTime_setDayOfWeek(dt, dayOfWeek);
}

/** Captures the current realtime clock and decomposes it into UTC fields. */
fn DateTime_set(DateTime *dt) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    setEpochMillis(dt, (i64)ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

/** Returns the stored Unix epoch timestamp in milliseconds. */
i64 DateTime_epochMillis(readonly DateTime *dt) {
    return DateTime_epochMillisRaw(dt);
}

/** Returns the UTC calendar year. */
i32 DateTime_year(readonly DateTime *dt) {
    return DateTime_yearRaw(dt);
}

/** Returns the UTC month number from 1 through 12. */
i32 DateTime_month(readonly DateTime *dt) {
    return DateTime_monthRaw(dt);
}

/** Returns the UTC day of the month. */
i32 DateTime_day(readonly DateTime *dt) {
    return DateTime_dayRaw(dt);
}

/** Returns the UTC hour from 0 through 23. */
i32 DateTime_hour(readonly DateTime *dt) {
    return DateTime_hourRaw(dt);
}

/** Returns the UTC minute from 0 through 59. */
i32 DateTime_minute(readonly DateTime *dt) {
    return DateTime_minuteRaw(dt);
}

/** Returns the UTC second from 0 through 59. */
i32 DateTime_second(readonly DateTime *dt) {
    return DateTime_secondRaw(dt);
}

/** Returns the millisecond component from 0 through 999. */
i32 DateTime_millisecond(readonly DateTime *dt) {
    return DateTime_millisecondRaw(dt);
}

/** Returns the ISO weekday number from 1 (Monday) through 7 (Sunday). */
i32 DateTime_dayOfWeek(readonly DateTime *dt) {
    return DateTime_dayOfWeekRaw(dt);
}
