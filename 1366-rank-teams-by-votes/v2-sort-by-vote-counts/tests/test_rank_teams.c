#include "rank_teams.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("ACB", rank_teams(STRS("ABC", "ACB", "ABC", "ACB", "ACB")));
    CHECK_STR_FREE("XWYZ", rank_teams(STRS("WXYZ", "XYZW")));
    CHECK_STR_FREE("ZMNAGUEDSJYLBOPHRQICWFXTVK", rank_teams(STRS("ZMNAGUEDSJYLBOPHRQICWFXTVK")));
    CHECK_STR_FREE("ABC", rank_teams(STRS("BCA", "CAB", "CBA", "ABC", "ACB", "BAC")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
