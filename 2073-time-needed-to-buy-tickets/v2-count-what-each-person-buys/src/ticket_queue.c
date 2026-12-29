#include "ticket_queue.h"

#include "util.h"

int time_required_to_buy(const int *tickets, int n, int k) {
    int time = 0;
    for (int i = 0; i < n; i++) time += imin(tickets[i], i <= k ? tickets[k] : tickets[k] - 1);
    return time;
}
