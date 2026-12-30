//// h
/*
 * Each of the count logs is "id:start:time" or "id:end:time" (the end of this unit of time). Writes to time[i], for the n
 * functions, how long function i ran without the functions it called.
 */
void exclusive_time(int n, char *const *logs, int count, int *time);
//// v1
typedef struct {
    int id, start;
} Call;

void exclusive_time(int n, char *const *logs, int count, int *time) {
    Call *calls = xmalloc((size_t)count * sizeof *calls);
    int size = 0;
    memset(time, 0, (size_t)n * sizeof *time);
    for (int i = 0; i < count; i++) {
        int id, t;
        char event[6];
        sscanf(logs[i], "%d:%5[a-z]:%d", &id, event, &t);
        if (strcmp(event, "start") == 0) {
            calls[size++] = (Call){id, t};
            continue;
        }
        int duration = t - calls[--size].start + 1;
        time[id] += duration;
        if (size > 0) time[calls[size - 1].id] -= duration;
    }
    free(calls);
}
//// v2
void exclusive_time(int n, char *const *logs, int count, int *time) {
    int *stack = xmalloc((size_t)count * sizeof *stack), size = 0, from = 0;
    memset(time, 0, (size_t)n * sizeof *time);
    for (int i = 0; i < count; i++) {
        int id, t;
        char event[6];
        sscanf(logs[i], "%d:%5[a-z]:%d", &id, event, &t);
        if (strcmp(event, "start") == 0) {
            if (size > 0) time[stack[size - 1]] += t - from;
            stack[size++] = id;
            from = t;
        } else {
            time[stack[--size]] += t - from + 1;
            from = t + 1;
        }
    }
    free(stack);
}
//// test
TEST(examples) {
    int time[2];
    exclusive_time(2, STRS("0:start:0", "1:start:2", "1:end:5", "0:end:6"), time);
    CHECK_ARR(time, 2, 3, 4);
    exclusive_time(1, STRS("0:start:0", "0:start:2", "0:end:5", "0:start:6", "0:end:6", "0:end:7"), time);
    CHECK_ARR(time, 1, 8);
    exclusive_time(2, STRS("0:start:0", "0:start:2", "0:end:5", "1:start:6", "1:end:6", "0:end:7"), time);
    CHECK_ARR(time, 2, 7, 1);
}
