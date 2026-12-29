#include "arranging_coins.h"

int arrange_coins(int n) {
    int row = 0;
    while (n > row) n -= ++row;
    return row;
}
