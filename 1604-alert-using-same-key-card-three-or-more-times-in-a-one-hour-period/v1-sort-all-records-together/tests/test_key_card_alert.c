#include "key_card_alert.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    char *names1[] = {"daniel", "daniel", "daniel", "luis", "luis", "luis", "luis"};
    char *times1[] = {"10:00", "10:40", "11:00", "09:00", "11:00", "13:00", "15:00"};
    CHECK_STRVEC("[daniel]", alert_names(names1, times1, 7));
    char *names2[] = {"alice", "alice", "alice", "bob", "bob", "bob", "bob"};
    char *times2[] = {"12:01", "12:00", "18:00", "21:00", "21:20", "21:30", "23:00"};
    CHECK_STRVEC("[bob]", alert_names(names2, times2, 7));
    char *names3[] = {"john", "john", "john"}, *times3[] = {"23:58", "23:59", "00:01"};
    CHECK_STRVEC("[]", alert_names(names3, times3, 3));
    char *names4[] = {"b", "b", "b", "a", "a", "a"}, *times4[] = {"01:00", "01:10", "01:20", "05:00", "05:01", "06:00"};
    CHECK_STRVEC("[a,b]", alert_names(names4, times4, 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
