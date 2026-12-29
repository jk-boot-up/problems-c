#include "good_substrings_of_three.h"

int count_good_substrings(const char *s) {
    const int size = 3;
    int count[26] = {0}, different = 0, good = 0;
    for (int i = 0; s[i]; i++) {
        if (count[s[i] - 'a']++ == 0) different++;
        if (i >= size && --count[s[i - size] - 'a'] == 0) different--;
        good += different == size;
    }
    return good;
}
