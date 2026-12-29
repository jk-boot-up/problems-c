#include "dota2_senate.h"
#include "test.h"

TEST(predicts) {
    CHECK_STR("Radiant", predict_party_victory("RD"));
    CHECK_STR("Dire", predict_party_victory("RDD"));
    CHECK_STR("Dire", predict_party_victory("DDRRR"));
    CHECK_STR("Radiant", predict_party_victory("RRDDD"));
}

int main(void) {
    RUN(predicts);
    return test_failures != 0;
}
