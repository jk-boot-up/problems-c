#ifndef TICKET_QUEUE_H
#define TICKET_QUEUE_H

/*
 * Person i in a queue wants tickets[i] tickets, buys one per second and then goes to the end again. Returns after how many
 * seconds person k has all tickets.
 */
int time_required_to_buy(const int *tickets, int n, int k);

#endif
