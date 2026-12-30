#include "twitter.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

struct Twitter {
    Vec users, tweets; /* who posted, and what; oldest first */
    HashMap followed;  /* a set of pairs (follower, followee) */
};

static long long pair(int follower_id, int followee_id) {
    return (long long)follower_id << 32 | followee_id;
}

Twitter *twitter_create(void) { return xcalloc(1, sizeof(Twitter)); }

void twitter_post_tweet(Twitter *t, int user_id, int tweet_id) {
    vec_push(&t->users, user_id);
    vec_push(&t->tweets, tweet_id);
}

Vec twitter_get_news_feed(Twitter *t, int user_id) {
    Vec feed = {0};
    for (int i = t->users.len - 1; i >= 0 && feed.len < 10; i--) {
        int user = t->users.data[i];
        if (user == user_id || map_has(&t->followed, pair(user_id, user))) vec_push(&feed, t->tweets.data[i]);
    }
    return feed;
}

void twitter_follow(Twitter *t, int follower_id, int followee_id) {
    map_add(&t->followed, pair(follower_id, followee_id));
}

void twitter_unfollow(Twitter *t, int follower_id, int followee_id) {
    map_remove(&t->followed, pair(follower_id, followee_id));
}

void twitter_free(Twitter *t) {
    vec_free(&t->users);
    vec_free(&t->tweets);
    map_free(&t->followed);
    free(t);
}
