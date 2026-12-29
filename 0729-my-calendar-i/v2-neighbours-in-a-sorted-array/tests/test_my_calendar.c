#include "my_calendar.h"
#include "test.h"

TEST(example) {
    MyCalendar *c = my_calendar_create();
    CHECK(my_calendar_book(c, 10, 20));
    CHECK(!my_calendar_book(c, 15, 25));
    CHECK(my_calendar_book(c, 20, 30));
    CHECK(!my_calendar_book(c, 5, 40));
    CHECK(!my_calendar_book(c, 22, 25));
    CHECK(my_calendar_book(c, 5, 10));
    my_calendar_free(c);
}

TEST(matches_time_table) {
    MyCalendar *c = my_calendar_create();
    bool busy[300] = {false};
    unsigned seed = 6;
    for (int i = 0; i < 500; i++) {
        seed = seed * 1103515245u + 12345u;
        int start = (int)(seed / 65536 % 290), end = start + 1 + (int)(seed / 16777216 % 8);
        bool open = true;
        for (int t = start; t < end; t++) open &= !busy[t];
        CHECK_INT(open, my_calendar_book(c, start, end));
        for (int t = start; t < end; t++) busy[t] = true && (open || busy[t]);
    }
    my_calendar_free(c);
}

int main(void) {
    RUN(example);
    RUN(matches_time_table);
    return test_failures != 0;
}
