#ifndef TWITTER_H
#define TWITTER_H

#include "vec.h"

/* Users post tweets and follow each other. Release it with twitter_free. */
typedef struct Twitter Twitter;

Twitter *twitter_create(void);
void twitter_post_tweet(Twitter *t, int user_id, int tweet_id);
/* Returns the ten newest tweets of the user and of everyone the user follows, newest first. The caller frees them. */
Vec twitter_get_news_feed(Twitter *t, int user_id);
void twitter_follow(Twitter *t, int follower_id, int followee_id);
void twitter_unfollow(Twitter *t, int follower_id, int followee_id);
void twitter_free(Twitter *t);

#endif
