#include "shifting_letters.h"

#include "util.h"

char *shifting_letters(const char *s, int (*shifts)[3], int count) {
    char *text = copy_str(s);
    for (int q = 0; q < count; q++) {
        for (int i = shifts[q][0]; i <= shifts[q][1]; i++) {
            if (shifts[q][2] == 1) text[i] = text[i] == 'z' ? 'a' : (char)(text[i] + 1);
            else text[i] = text[i] == 'a' ? 'z' : (char)(text[i] - 1);
        }
    }
    return text;
}
