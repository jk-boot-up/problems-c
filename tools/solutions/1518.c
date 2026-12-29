//// h
/* num_exchange (>= 2) empty bottles can be exchanged for a full one. Returns how many of them you can drink in total. */
int num_water_bottles(int num_bottles, int num_exchange);
//// v1
int num_water_bottles(int num_bottles, int num_exchange) {
    int drunk = num_bottles, empty = num_bottles;
    while (empty >= num_exchange) {
        int full = empty / num_exchange;
        drunk += full;
        empty = empty % num_exchange + full;
    }
    return drunk;
}
//// v2
int num_water_bottles(int num_bottles, int num_exchange) {
    return num_bottles + (num_bottles - 1) / (num_exchange - 1);
}
//// test
TEST(examples) {
    CHECK_INT(13, num_water_bottles(9, 3));
    CHECK_INT(19, num_water_bottles(15, 4));
    CHECK_INT(1, num_water_bottles(1, 2));
    CHECK_INT(3, num_water_bottles(2, 2));
}
