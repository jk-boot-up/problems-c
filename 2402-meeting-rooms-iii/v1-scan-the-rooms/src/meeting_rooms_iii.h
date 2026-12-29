#ifndef MEETING_ROOMS_III_H
#define MEETING_ROOMS_III_H

/*
 * Each of the m meetings {start, end}, with different starts, takes the free room with the lowest number. If there is none,
 * it waits for the first room and keeps its duration; earlier meetings go first. Returns the room with the most meetings, of
 * several the lowest number.
 */
int most_booked(int n, int (*meetings)[2], int m);

#endif
