//// h
/* Cars drive to target and never pass each other. Returns in how many groups the n cars arrive. */
int car_fleet(int target, const int *position, const int *speed, int n);
//// v1
int car_fleet(int target, const int *position, const int *speed, int n) {
    int fleets = 0;
    for (int i = 0; i < n; i++) {
        bool leads = true;
        for (int j = 0; j < n && leads; j++) {
            bool ahead = position[j] > position[i];
            bool slower = (long long)(target - position[j]) * speed[i] >= (long long)(target - position[i]) * speed[j];
            if (ahead && slower) leads = false;
        }
        if (leads) fleets++;
    }
    return fleets;
}
//// v2
typedef struct {
    int position;
    int speed;
} Car;

int car_fleet(int target, const int *position, const int *speed, int n) {
    Car *cars = xmalloc((size_t)n * sizeof *cars);
    for (int i = 0; i < n; i++) cars[i] = (Car){position[i], speed[i]};
    qsort(cars, (size_t)n, sizeof *cars, cmp_first);
    int fleets = 0;
    double slowest = 0;
    for (int i = n - 1; i >= 0; i--) { /* from the car next to the target */
        double time = (double)(target - cars[i].position) / cars[i].speed;
        if (time > slowest) {
            fleets++;
            slowest = time;
        }
    }
    free(cars);
    return fleets;
}
//// test
TEST(examples) {
    CHECK_INT(3, car_fleet(12, (int[]){10, 8, 0, 5, 3}, (int[]){2, 4, 1, 1, 3}, 5));
    CHECK_INT(1, car_fleet(10, (int[]){3}, (int[]){3}, 1));
    CHECK_INT(1, car_fleet(100, (int[]){0, 2, 4}, (int[]){4, 2, 1}, 3));
}
