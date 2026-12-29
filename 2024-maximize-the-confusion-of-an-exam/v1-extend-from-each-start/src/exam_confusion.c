#include "exam_confusion.h"

#include "util.h"

int max_consecutive_answers(const char *answer_key, int k) {
    int best = 0;
    for (const char *from = answer_key; *from; from++) {
        int trues = 0, falses = 0;
        for (const char *c = from; *c; c++) {
            if (*c == 'T') trues++; else falses++;
            if (imin(trues, falses) > k) break;
            best = imax(best, trues + falses);
        }
    }
    return best;
}
