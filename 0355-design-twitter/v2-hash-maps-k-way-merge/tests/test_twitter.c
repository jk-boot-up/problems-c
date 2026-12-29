#include "twitter.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    Twitter *t = twitter_create();
    twitter_post_tweet(t, 1, 5);
    CHECK_VEC("[5]", twitter_get_news_feed(t, 1));
    twitter_follow(t, 1, 2);
    twitter_post_tweet(t, 2, 6);
    CHECK_VEC("[6,5]", twitter_get_news_feed(t, 1));
    twitter_unfollow(t, 1, 2);
    CHECK_VEC("[5]", twitter_get_news_feed(t, 1));
    twitter_free(t);
}

TEST(only_ten_newest) {
    Twitter *t = twitter_create();
    for (int i = 0; i < 12; i++) twitter_post_tweet(t, 1, i);
    CHECK_VEC("[11,10,9,8,7,6,5,4,3,2]", twitter_get_news_feed(t, 1));
    twitter_free(t);
}

int main(void) {
    RUN(example);
    RUN(only_ten_newest);
    return test_failures != 0;
}
