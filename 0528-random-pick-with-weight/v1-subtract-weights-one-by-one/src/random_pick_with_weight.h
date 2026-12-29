#ifndef RANDOM_PICK_WITH_WEIGHT_H
#define RANDOM_PICK_WITH_WEIGHT_H

/* Picks random indices; an index with twice the weight comes twice as often. Release it with weighted_picker_free. */
typedef struct WeightedPicker WeightedPicker;

/* Copies the n positive weights. */
WeightedPicker *weighted_picker_create(const int *weights, int n);
/* Returns a random index. Seed it with srand. */
int weighted_picker_pick(const WeightedPicker *picker);
void weighted_picker_free(WeightedPicker *picker);

#endif
