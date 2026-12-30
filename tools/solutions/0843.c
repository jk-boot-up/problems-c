//// h
/* Returns in how many of the 6 places the word has the same letter as the secret word. */
typedef int (*Guess)(const char *word);

/* The secret word is one of the n words. Calls guess until it returns 6. */
void find_secret_word(char *const *words, int n, Guess guess);
//// v1
static int matches(const char *a, const char *b) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += a[i] == b[i];
    return count;
}

void find_secret_word(char *const *words, int n, Guess guess) {
    const char **left = xmalloc((size_t)n * sizeof *left); /* the words that fit all answers */
    for (int i = 0; i < n; i++) left[i] = words[i];
    while (n > 0) {
        const char *word = left[0];
        int answer = guess(word), kept = 0;
        if (answer == 6) break;
        for (int i = 0; i < n; i++) {
            if (matches(left[i], word) == answer) left[kept++] = left[i];
        }
        n = kept;
    }
    free(left);
}
//// v2
static int matches(const char *a, const char *b) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += a[i] == b[i];
    return count;
}

/* Returns the word after which the fewest words are left in the worst case. */
static const char *best_guess(const char **left, int n) {
    const char *best = NULL;
    int smallest = INT_MAX;
    for (int g = 0; g < n; g++) {
        int group[7] = {0}, worst = 0;
        for (int i = 0; i < n; i++) worst = imax(worst, ++group[matches(left[g], left[i])]);
        if (worst < smallest) {
            smallest = worst;
            best = left[g];
        }
    }
    return best;
}

void find_secret_word(char *const *words, int n, Guess guess) {
    const char **left = xmalloc((size_t)n * sizeof *left); /* the words that fit all answers */
    for (int i = 0; i < n; i++) left[i] = words[i];
    while (n > 0) {
        const char *word = best_guess(left, n);
        int answer = guess(word), kept = 0;
        if (answer == 6) break;
        for (int i = 0; i < n; i++) {
            if (matches(left[i], word) == answer) left[kept++] = left[i];
        }
        n = kept;
    }
    free(left);
}
//// test
static const char *secret;
static int calls;
static bool found;

static int guess(const char *word) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += word[i] == secret[i];
    calls++;
    if (count == 6) found = true;
    return count;
}

static void check(const char *word, char *const *words, int n) {
    secret = word;
    calls = 0;
    found = false;
    find_secret_word(words, n, guess);
    CHECK(found);
    CHECK(calls <= 10);
}

TEST(examples) {
    check("acckzz", STRS("acckzz", "ccbazz", "eiowzz", "abcczz"));
    check("hamada", STRS("hamada", "khaled"));
    check("eiowzz", STRS("acckzz", "ccbazz", "eiowzz", "abcczz"));
    check("zzzzzz", STRS("zzzzzz"));
}
