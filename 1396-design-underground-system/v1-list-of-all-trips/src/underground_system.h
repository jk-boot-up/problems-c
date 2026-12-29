#ifndef UNDERGROUND_SYSTEM_H
#define UNDERGROUND_SYSTEM_H

/* Stores the trips of customers between stations. Release it with underground_system_free. */
typedef struct UndergroundSystem UndergroundSystem;

UndergroundSystem *underground_system_create(void);
void underground_system_check_in(UndergroundSystem *u, int id, const char *station, int t);
void underground_system_check_out(UndergroundSystem *u, int id, const char *station, int t);
/* Returns the average time of all finished trips from start to end; there is at least one. */
double underground_system_average_time(const UndergroundSystem *u, const char *start, const char *end);
void underground_system_free(UndergroundSystem *u);

#endif
