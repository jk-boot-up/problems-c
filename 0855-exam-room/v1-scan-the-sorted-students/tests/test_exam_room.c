#include "exam_room.h"
#include "util.h"
#include "test.h"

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

int main(void) {
    RUN(examples);
    RUN(matches_direct_search);
    return test_failures != 0;
}
