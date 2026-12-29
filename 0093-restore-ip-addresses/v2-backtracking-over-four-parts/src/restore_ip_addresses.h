#ifndef RESTORE_IP_ADDRESSES_H
#define RESTORE_IP_ADDRESSES_H

#include "vec.h"

/* Returns all IP addresses that result from setting three points into the digits s. */
StrVec restore_ip_addresses(const char *s);

#endif
