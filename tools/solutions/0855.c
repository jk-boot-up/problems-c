//// h
/* A row of seats 0 to n - 1. Release it with exam_room_free. */
typedef struct ExamRoom ExamRoom;

ExamRoom *exam_room_create(int n);
/* Takes the free seat farthest from all other students (the first one if several) and returns it. One seat must be free. */
int exam_room_seat(ExamRoom *room);
/* The student on seat p leaves. */
void exam_room_leave(ExamRoom *room, int p);
void exam_room_free(ExamRoom *room);
//// v1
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
//// v2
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
//// sub
Gaps in a sorted set => Gaps in a heap
so that the best seat is always the first entry. => so that the best seat is always on top.
A `TreeSet` sorts gaps by distance, then by position. `seat` splits the first gap; `leave` joins the two gaps around the seat, which are found through a sorted set of students. => A heap orders gaps by distance, then by position. `seat` splits the top gap; `leave` joins the two gaps around the seat, which are found through maps from each student to both neighbours. Gaps that do not exist any more stay in the heap and are skipped when they come to the top.
**O(log s)** — per call, `s` students in the room. => **O(log c)** — per call on average, after `c` calls; every gap leaves the heap only once.
**O(s)** — students and gaps. => **O(c)** — the neighbours, and all gaps that have not reached the top.
//// test
TEST(examples) {
    ExamRoom *room = exam_room_create(10);
    CHECK_INT(0, exam_room_seat(room));
    CHECK_INT(9, exam_room_seat(room));
    CHECK_INT(4, exam_room_seat(room));
    CHECK_INT(2, exam_room_seat(room));
    exam_room_leave(room, 4);
    CHECK_INT(5, exam_room_seat(room));
    exam_room_free(room);
    room = exam_room_create(4);
    CHECK_INT(0, exam_room_seat(room));
    CHECK_INT(3, exam_room_seat(room));
    CHECK_INT(1, exam_room_seat(room));
    CHECK_INT(2, exam_room_seat(room));
    exam_room_leave(room, 1);
    exam_room_leave(room, 3);
    CHECK_INT(1, exam_room_seat(room));
    exam_room_free(room);
}

TEST(matches_direct_search) {
    enum { N = 30 };
    ExamRoom *room = exam_room_create(N);
    bool taken[N] = {false};
    int students = 0;
    unsigned seed = 4;
    for (int step = 0; step < 3000; step++) {
        seed = seed * 1103515245u + 12345u;
        int p = (int)(seed / 65536 % N);
        if (taken[p]) {
            exam_room_leave(room, p);
            taken[p] = false;
            students--;
        } else if (students < N) {
            int best = -1, expected = -1;
            for (int s = 0; s < N; s++) {
                int distance = N;
                for (int t = 0; t < N; t++) {
                    if (taken[t]) distance = imin(distance, abs(s - t));
                }
                if (distance > best) {
                    best = distance;
                    expected = s;
                }
            }
            CHECK_INT(expected, exam_room_seat(room));
            taken[expected] = true;
            students++;
        }
    }
    exam_room_free(room);
}
