#include "exam_room.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

struct ExamRoom {
    int n;
    Vec students; /* the taken seats in ascending order */
};

ExamRoom *exam_room_create(int n) {
    ExamRoom *room = xcalloc(1, sizeof *room);
    room->n = n;
    return room;
}

int exam_room_seat(ExamRoom *room) {
    Vec *students = &room->students;
    int seat = 0, at = 0;
    if (students->len > 0) {
        int best = students->data[0], last = students->data[students->len - 1];
        for (int i = 1; i < students->len; i++) {
            int distance = (students->data[i] - students->data[i - 1]) / 2;
            if (distance <= best) continue;
            best = distance;
            seat = students->data[i - 1] + distance;
            at = i;
        }
        if (room->n - 1 - last > best) {
            seat = room->n - 1;
            at = students->len;
        }
    }
    vec_push(students, seat); /* makes room */
    memmove(students->data + at + 1, students->data + at, (size_t)(students->len - 1 - at) * sizeof(int));
    students->data[at] = seat;
    return seat;
}

void exam_room_leave(ExamRoom *room, int p) {
    Vec *students = &room->students;
    int at = 0;
    while (students->data[at] != p) at++;
    memmove(students->data + at, students->data + at + 1, (size_t)(--students->len - at) * sizeof(int));
}

void exam_room_free(ExamRoom *room) {
    vec_free(&room->students);
    free(room);
}
