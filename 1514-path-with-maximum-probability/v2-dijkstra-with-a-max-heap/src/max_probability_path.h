#ifndef MAX_PROBABILITY_PATH_H
#define MAX_PROBABILITY_PATH_H

/*
 * Edge i joins the nodes edges[i][0] and edges[i][1] and is passed successfully with probability prob[i]. Returns the
 * largest probability of a way from start to end, or 0 if there is none.
 */
double max_probability(int n, int (*edges)[2], int count, const double *prob, int start, int end);

#endif
