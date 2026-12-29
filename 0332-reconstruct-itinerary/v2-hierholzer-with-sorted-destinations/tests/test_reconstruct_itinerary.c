#include "reconstruct_itinerary.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    char *one[][2] = {{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}};
    CHECK_STRVEC("[JFK,MUC,LHR,SFO,SJC]", find_itinerary(one, 4));
    char *two[][2] = {{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}};
    CHECK_STRVEC("[JFK,ATL,JFK,SFO,ATL,SFO]", find_itinerary(two, 5));
}

TEST(dead_end_first) {
    char *tickets[][2] = {{"JFK", "KUL"}, {"JFK", "NRT"}, {"NRT", "JFK"}};
    CHECK_STRVEC("[JFK,NRT,JFK,KUL]", find_itinerary(tickets, 3));
}

int main(void) {
    RUN(examples);
    RUN(dead_end_first);
    return test_failures != 0;
}
