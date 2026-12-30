#include "exam_room.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"

struct ExamRoom {
    int n;
    Heap gaps;          /* the gap with the largest distance on top; also gaps that do not exist any more */
    HashMap next, prev; /* the neighbour of each student; -1 and n are the borders */
};

static void add_gap(ExamRoom *room, int left, int right) {
    int n = room->n, distance = (right - left) / 2;
    if (left == -1) distance = right;
    else if (right == n) distance = n - 1 - left;
    map_put(&room->next, left, right);
    map_put(&room->prev, right, left);
    heap_push(&room->gaps, -distance, left, right);
}

ExamRoom *exam_room_create(int n) {
    ExamRoom *room = xcalloc(1, sizeof *room);
    room->n = n;
    add_gap(room, -1, n);
    return room;
}

int exam_room_seat(ExamRoom *room) {
    HeapItem gap;
    do gap = heap_pop(&room->gaps);
    while (map_get(&room->next, gap.key2, -1) != gap.value); /* an old gap */
    int left = (int)gap.key2, right = (int)gap.value;
    int seat = left == -1 ? 0 : right == room->n ? right - 1 : left + (right - left) / 2;
    add_gap(room, left, seat);
    add_gap(room, seat, right);
    return seat;
}

void exam_room_leave(ExamRoom *room, int p) {
    int left = (int)map_get(&room->prev, p, 0), right = (int)map_get(&room->next, p, 0);
    map_remove(&room->prev, p);
    map_remove(&room->next, p);
    add_gap(room, left, right);
}

void exam_room_free(ExamRoom *room) {
    heap_free(&room->gaps);
    map_free(&room->next);
    map_free(&room->prev);
    free(room);
}
