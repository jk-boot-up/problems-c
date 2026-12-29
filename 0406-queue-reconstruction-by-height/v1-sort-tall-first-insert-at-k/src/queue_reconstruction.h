#ifndef QUEUE_RECONSTRUCTION_H
#define QUEUE_RECONSTRUCTION_H

/*
 * Each person is {height, k}: k people of at least this height stand in front. Writes the people to queue in the only order
 * that fits; it has room for n of them.
 */
void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]);

#endif
