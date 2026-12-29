#ifndef MEDIAN_FINDER_H
#define MEDIAN_FINDER_H

/* Collects numbers and knows their median. Release it with median_finder_free. */
typedef struct MedianFinder MedianFinder;

MedianFinder *median_finder_create(void);
void median_finder_add_num(MedianFinder *m, int num);
/* At least one number must have been added. */
double median_finder_find_median(const MedianFinder *m);
void median_finder_free(MedianFinder *m);

#endif
