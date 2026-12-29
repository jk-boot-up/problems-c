#ifndef KEY_CARD_ALERT_H
#define KEY_CARD_ALERT_H

#include "vec.h"

/*
 * Person key_name[i] used the key card at the time key_time[i] ("HH:MM", all on one day). Returns the names of all who used
 * it at least three times within an hour, in alphabetical order.
 */
StrVec alert_names(char *const *key_name, char *const *key_time, int n);

#endif
