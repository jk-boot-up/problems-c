#ifndef CRITICAL_CONNECTIONS_H
#define CRITICAL_CONNECTIONS_H

#include "vec.h"

/* The connections join all servers 0 to n - 1. Returns those without which some servers could not reach each other. */
Vec2 critical_connections(int n, int (*connections)[2], int count);

#endif
