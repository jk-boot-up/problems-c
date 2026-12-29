#ifndef TAXI_EARNINGS_H
#define TAXI_EARNINGS_H

/*
 * A taxi drives from point 1 to point n. Each of the count rides {start, end, tip} earns end - start + tip; only one
 * passenger at a time. Returns the most money that can be earned.
 */
long long max_taxi_earnings(int n, int (*rides)[3], int count);

#endif
