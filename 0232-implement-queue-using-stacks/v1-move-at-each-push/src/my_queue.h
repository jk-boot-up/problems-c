#ifndef MY_QUEUE_H
#define MY_QUEUE_H

#include <stdbool.h>

/* A queue of numbers. Release it with my_queue_free. */
typedef struct MyQueue MyQueue;

MyQueue *my_queue_create(void);
void my_queue_push(MyQueue *q, int x);
/* pop removes the oldest number and peek only returns it; the queue must not be empty. */
int my_queue_pop(MyQueue *q);
int my_queue_peek(MyQueue *q);
bool my_queue_empty(const MyQueue *q);
void my_queue_free(MyQueue *q);

#endif
