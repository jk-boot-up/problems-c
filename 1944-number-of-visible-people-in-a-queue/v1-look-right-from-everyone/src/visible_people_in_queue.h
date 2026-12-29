#ifndef VISIBLE_PEOPLE_IN_QUEUE_H
#define VISIBLE_PEOPLE_IN_QUEUE_H

/*
 * All heights are different. Person i sees a person further right if everybody between them is shorter than both. Writes the
 * number of people each person sees to out.
 */
void can_see_persons_count(const int *heights, int n, int *out);

#endif
