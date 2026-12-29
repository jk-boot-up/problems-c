#include "robot_return_to_origin.h"

#include <stdbool.h>

bool judge_circle(const char *moves) {
    int count[128] = {0};
    for (; *moves; moves++) count[(unsigned char)*moves]++;
    return count['U'] == count['D'] && count['L'] == count['R'];
}
