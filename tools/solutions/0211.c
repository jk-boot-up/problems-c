//// h
/* A set of lowercase words; in a search, '.' stands for any letter. Release it with word_dictionary_free. */
typedef struct WordDictionary WordDictionary;

WordDictionary *word_dictionary_create(void);
void word_dictionary_add_word(WordDictionary *d, const char *word);
bool word_dictionary_search(const WordDictionary *d, const char *word);
void word_dictionary_free(WordDictionary *d);
//// v1
#define MAX_LENGTH 25

struct WordDictionary {
    StrVec by_length[MAX_LENGTH + 1];
};

WordDictionary *word_dictionary_create(void) { return xcalloc(1, sizeof(WordDictionary)); }

void word_dictionary_add_word(WordDictionary *d, const char *word) {
    strvec_push(&d->by_length[strlen(word)], copy_str(word));
}

static bool matches(const char *pattern, const char *word) {
    for (; *word; pattern++, word++) {
        if (*pattern != '.' && *pattern != *word) return false;
    }
    return true;
}

bool word_dictionary_search(const WordDictionary *d, const char *word) {
    size_t length = strlen(word);
    if (length > MAX_LENGTH) return false;
    const StrVec *words = &d->by_length[length];
    for (int i = 0; i < words->len; i++) {
        if (matches(word, words->data[i])) return true;
    }
    return false;
}

void word_dictionary_free(WordDictionary *d) {
    for (int i = 0; i <= MAX_LENGTH; i++) strvec_free(&d->by_length[i]);
    free(d);
}
//// v2
struct WordDictionary { /* a node of the trie; the root is the dictionary itself */
    WordDictionary *children[26];
    bool end;
};

WordDictionary *word_dictionary_create(void) { return xcalloc(1, sizeof(WordDictionary)); }

void word_dictionary_add_word(WordDictionary *d, const char *word) {
    for (; *word; word++) {
        WordDictionary **child = &d->children[*word - 'a'];
        if (!*child) *child = word_dictionary_create();
        d = *child;
    }
    d->end = true;
}

bool word_dictionary_search(const WordDictionary *d, const char *word) {
    if (!d) return false;
    if (*word == '\0') return d->end;
    if (*word != '.') return word_dictionary_search(d->children[*word - 'a'], word + 1);
    for (int i = 0; i < 26; i++) {
        if (word_dictionary_search(d->children[i], word + 1)) return true;
    }
    return false;
}

void word_dictionary_free(WordDictionary *d) {
    if (!d) return;
    for (int i = 0; i < 26; i++) word_dictionary_free(d->children[i]);
    free(d);
}
//// test
TEST(example) {
    WordDictionary *d = word_dictionary_create();
    word_dictionary_add_word(d, "bad");
    word_dictionary_add_word(d, "dad");
    word_dictionary_add_word(d, "mad");
    CHECK(!word_dictionary_search(d, "pad"));
    CHECK(word_dictionary_search(d, "bad"));
    CHECK(word_dictionary_search(d, ".ad"));
    CHECK(word_dictionary_search(d, "b.."));
    CHECK(!word_dictionary_search(d, "b."));
    CHECK(!word_dictionary_search(d, "...."));
    word_dictionary_free(d);
}
