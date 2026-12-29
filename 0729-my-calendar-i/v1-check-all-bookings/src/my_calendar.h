#ifndef MY_CALENDAR_H
#define MY_CALENDAR_H

#include <stdbool.h>

/* A calendar without double bookings. Release it with my_calendar_free. */
typedef struct MyCalendar MyCalendar;

MyCalendar *my_calendar_create(void);
/* Books the time from start up to, but without, end; returns false and books nothing if another event overlaps. */
bool my_calendar_book(MyCalendar *c, int start, int end);
void my_calendar_free(MyCalendar *c);

#endif
