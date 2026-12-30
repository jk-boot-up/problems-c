//// h
/* Users post tweets and follow each other. Release it with twitter_free. */
typedef struct Twitter Twitter;

Twitter *twitter_create(void);
void twitter_post_tweet(Twitter *t, int user_id, int tweet_id);
/* Returns the ten newest tweets of the user and of everyone the user follows, newest first. The caller frees them. */
Vec twitter_get_news_feed(Twitter *t, int user_id);
void twitter_follow(Twitter *t, int follower_id, int followee_id);
void twitter_unfollow(Twitter *t, int follower_id, int followee_id);
void twitter_free(Twitter *t);
//// v1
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
//// v2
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
//// sub
**Own hash maps.** `HashMap` (tweets stored with a global timestamp) and `HashMap`. => **Own hash map.** It leads from a user id to the tweets of the user (stored with a global timestamp) and the set of followed users.
//// test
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
