#ifndef MY_STACK_H
#define MY_STACK_H

#include <stdbool.h>

/* A stack of numbers. Release it with my_stack_free. */
typedef struct MyStack MyStack;

MyStack *my_stack_create(void);
void my_stack_push(MyStack *s, int x);
/* pop removes the newest number and top only returns it; the stack must not be empty. */
int my_stack_pop(MyStack *s);
int my_stack_top(const MyStack *s);
bool my_stack_empty(const MyStack *s);
void my_stack_free(MyStack *s);

#endif
