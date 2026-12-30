#include "twitter.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"
#include "vec.h"

typedef struct {
    Vec tweets, times; /* oldest first */
    HashMap follows;   /* a set of user ids */
} User;

struct Twitter {
    HashMap users; /* id -> pointer to the User */
    int clock;
};

Twitter *twitter_create(void) { return xcalloc(1, sizeof(Twitter)); }

static User *user_of(Twitter *t, int id) {
    User *user = (User *)(intptr_t)map_get(&t->users, id, 0);
    if (!user) {
        user = xcalloc(1, sizeof *user);
        map_put(&t->users, id, (long long)(intptr_t)user);
    }
    return user;
}

void twitter_post_tweet(Twitter *t, int user_id, int tweet_id) {
    User *user = user_of(t, user_id);
    vec_push(&user->tweets, tweet_id);
    vec_push(&user->times, t->clock++);
}

/* Puts tweet i of a user into the heap, if there is one; negated times keep the newest on top. */
static void offer(Heap *heap, Twitter *t, int id, int i) {
    if (i >= 0) heap_push(heap, -user_of(t, id)->times.data[i], id, i);
}

Vec twitter_get_news_feed(Twitter *t, int user_id) {
    Heap heap = {0};
    const HashMap *follows = &user_of(t, user_id)->follows;
    offer(&heap, t, user_id, user_of(t, user_id)->tweets.len - 1);
    for (MapEntry *e = map_next(follows, NULL); e; e = map_next(follows, e)) {
        int id = (int)e->key;
        if (id != user_id) offer(&heap, t, id, user_of(t, id)->tweets.len - 1);
    }
    Vec feed = {0};
    while (feed.len < 10 && heap.len > 0) {
        HeapItem top = heap_pop(&heap);
        int id = (int)top.key2, i = (int)top.value;
        vec_push(&feed, user_of(t, id)->tweets.data[i]);
        offer(&heap, t, id, i - 1);
    }
    heap_free(&heap);
    return feed;
}

void twitter_follow(Twitter *t, int follower_id, int followee_id) {
    map_add(&user_of(t, follower_id)->follows, followee_id);
}

void twitter_unfollow(Twitter *t, int follower_id, int followee_id) {
    map_remove(&user_of(t, follower_id)->follows, followee_id);
}

void twitter_free(Twitter *t) {
    for (MapEntry *e = map_next(&t->users, NULL); e; e = map_next(&t->users, e)) {
        User *user = (User *)(intptr_t)e->value;
        vec_free(&user->tweets);
        vec_free(&user->times);
        map_free(&user->follows);
        free(user);
    }
    map_free(&t->users);
    free(t);
}
