#include "water_bottles.h"

int num_water_bottles(int num_bottles, int num_exchange) {
    int drunk = num_bottles, empty = num_bottles;
    while (empty >= num_exchange) {
        int full = empty / num_exchange;
        drunk += full;
        empty = empty % num_exchange + full;
    }
    return drunk;
}
