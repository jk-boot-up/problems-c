#ifndef EXAM_ROOM_H
#define EXAM_ROOM_H

/* A row of seats 0 to n - 1. Release it with exam_room_free. */
typedef struct ExamRoom ExamRoom;

ExamRoom *exam_room_create(int n);
/* Takes the free seat farthest from all other students (the first one if several) and returns it. One seat must be free. */
int exam_room_seat(ExamRoom *room);
/* The student on seat p leaves. */
void exam_room_leave(ExamRoom *room, int p);
void exam_room_free(ExamRoom *room);

#endif
