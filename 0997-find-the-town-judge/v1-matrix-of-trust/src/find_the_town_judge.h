#ifndef FIND_THE_TOWN_JUDGE_H
#define FIND_THE_TOWN_JUDGE_H

/* Each pair {a, b} means that a trusts b. Returns the person from 1 to n who trusts nobody and whom all trust, or -1. */
int find_judge(int n, int (*trust)[2], int count);

#endif
