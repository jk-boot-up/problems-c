#ifndef TIME_MAP_H
#define TIME_MAP_H

/* A map that keeps every value a key has had. Release it with time_map_free. */
typedef struct TimeMap TimeMap;

TimeMap *time_map_create(void);
/* The timestamps of a key must rise from call to call. */
void time_map_set(TimeMap *m, const char *key, const char *value, int timestamp);
/* Returns the value the key had at that time, or "". The text belongs to the map. */
const char *time_map_get(const TimeMap *m, const char *key, int timestamp);
void time_map_free(TimeMap *m);

#endif
