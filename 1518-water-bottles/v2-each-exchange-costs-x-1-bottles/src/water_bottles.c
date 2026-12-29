#include "water_bottles.h"

int num_water_bottles(int num_bottles, int num_exchange) {
    return num_bottles + (num_bottles - 1) / (num_exchange - 1);
}
