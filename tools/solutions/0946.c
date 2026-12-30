//// h
/*
 * Both arrays hold the same n different numbers. Returns whether a stack that receives them in the order pushed can give
 * them back in the order popped. The array pushed may be overwritten.
 */
bool validate_stack_sequences(int *pushed, const int *popped, int n);
//// v1
bool validate_stack_sequences(int *pushed, const int *popped, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, next = 0;
    for (int i = 0; i < n; i++) {
        stack[size++] = pushed[i];
        while (size > 0 && stack[size - 1] == popped[next]) {
            size--;
            next++;
        }
    }
    free(stack);
    return size == 0;
}
//// v2
bool validate_stack_sequences(int *pushed, const int *popped, int n) {
    int size = 0, next = 0; /* the first `size` numbers of pushed are the stack */
    for (int i = 0; i < n; i++) {
        pushed[size++] = pushed[i];
        while (size > 0 && pushed[size - 1] == popped[next]) {
            size--;
            next++;
        }
    }
    return size == 0;
}
//// test
TEST(examples) {
    CHECK(validate_stack_sequences((int[]){1, 2, 3, 4, 5}, (int[]){4, 5, 3, 2, 1}, 5));
    CHECK(!validate_stack_sequences((int[]){1, 2, 3, 4, 5}, (int[]){4, 3, 5, 1, 2}, 5));
    CHECK(validate_stack_sequences((int[]){1}, (int[]){1}, 1));
    CHECK(validate_stack_sequences((int[]){2, 1, 0}, (int[]){1, 2, 0}, 3));
}
