#include "busiest_servers.h"
#include "util.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[1]", busiest_servers(3, (int[]){1, 2, 3, 4, 5}, INTS(5, 2, 3, 3, 3)));
    CHECK_VEC("[0]", busiest_servers(3, (int[]){1, 2, 3, 4}, INTS(1, 2, 1, 2)));
    CHECK_VEC("[0,1,2]", busiest_servers(3, (int[]){1, 2, 3}, INTS(10, 12, 11)));
    CHECK_VEC("[1]", busiest_servers(3, (int[]){1, 2, 3, 4, 8, 9, 10}, INTS(5, 2, 10, 3, 1, 2, 2)));
}

TEST(matches_scan) {
    enum { SERVERS = 7, REQUESTS = 800 };
    int arrival[REQUESTS], load[REQUESTS], free_at[SERVERS] = {0}, handled[SERVERS] = {0}, most = 0, time = 0;
    unsigned seed = 5;
    for (int i = 0; i < REQUESTS; i++) {
        seed = seed * 1103515245u + 12345u;
        arrival[i] = time += 1 + (int)(seed / 65536 % 3);
        seed = seed * 1103515245u + 12345u;
        load[i] = 1 + (int)(seed / 65536 % 24);
        for (int step = 0; step < SERVERS; step++) {
            int s = (i + step) % SERVERS;
            if (free_at[s] > time) continue;
            free_at[s] = time + load[i];
            most = imax(most, ++handled[s]);
            break;
        }
    }
    Vec busiest = busiest_servers(SERVERS, arrival, load, REQUESTS);
    int next = 0;
    for (int s = 0; s < SERVERS; s++) {
        if (handled[s] == most) CHECK_INT(s, next < busiest.len ? busiest.data[next++] : -1);
    }
    CHECK_INT(next, busiest.len);
    vec_free(&busiest);
}

int main(void) {
    RUN(examples);
    RUN(matches_scan);
    return test_failures != 0;
}
