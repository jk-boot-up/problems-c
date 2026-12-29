#include "music_playlists.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, num_music_playlists(3, 3, 1));
    CHECK_INT(6, num_music_playlists(2, 3, 0));
    CHECK_INT(2, num_music_playlists(2, 3, 1));
    CHECK_INT(36, num_music_playlists(3, 4, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
