//// h
/* The pages of one browser tab. All returned addresses belong to the history and are valid until the next visit. */
typedef struct BrowserHistory BrowserHistory;

BrowserHistory *browser_history_create(const char *homepage);
/* Opens url and forgets all pages ahead. */
void browser_history_visit(BrowserHistory *h, const char *url);
/* Move by up to steps pages and return the page that is open then. */
const char *browser_history_back(BrowserHistory *h, int steps);
const char *browser_history_forward(BrowserHistory *h, int steps);
void browser_history_free(BrowserHistory *h);
//// v1
struct BrowserHistory {
    StrVec behind, ahead;
    char *current;
};

/* Moves the current page to one stack and takes the new one from the other. */
static const char *move(BrowserHistory *h, StrVec *from, StrVec *to, int steps) {
    for (; steps > 0 && from->len > 0; steps--) {
        strvec_push(to, h->current);
        h->current = from->data[--from->len];
    }
    return h->current;
}

BrowserHistory *browser_history_create(const char *homepage) {
    BrowserHistory *h = xcalloc(1, sizeof *h);
    h->current = copy_str(homepage);
    return h;
}

void browser_history_visit(BrowserHistory *h, const char *url) {
    strvec_push(&h->behind, h->current);
    h->current = copy_str(url);
    while (h->ahead.len > 0) free(h->ahead.data[--h->ahead.len]);
}

const char *browser_history_back(BrowserHistory *h, int steps) { return move(h, &h->behind, &h->ahead, steps); }

const char *browser_history_forward(BrowserHistory *h, int steps) { return move(h, &h->ahead, &h->behind, steps); }

void browser_history_free(BrowserHistory *h) {
    strvec_free(&h->behind);
    strvec_free(&h->ahead);
    free(h->current);
    free(h);
}
//// v2
struct BrowserHistory {
    StrVec pages;
    int at, last;
};

BrowserHistory *browser_history_create(const char *homepage) {
    BrowserHistory *h = xcalloc(1, sizeof *h);
    strvec_push(&h->pages, copy_str(homepage));
    return h;
}

void browser_history_visit(BrowserHistory *h, const char *url) {
    h->last = ++h->at;
    if (h->at == h->pages.len) {
        strvec_push(&h->pages, copy_str(url));
    } else {
        free(h->pages.data[h->at]);
        h->pages.data[h->at] = copy_str(url);
    }
}

const char *browser_history_back(BrowserHistory *h, int steps) {
    h->at = imax(0, h->at - steps);
    return h->pages.data[h->at];
}

const char *browser_history_forward(BrowserHistory *h, int steps) {
    h->at = imin(h->last, h->at + steps);
    return h->pages.data[h->at];
}

void browser_history_free(BrowserHistory *h) {
    strvec_free(&h->pages);
    free(h);
}
//// test
TEST(example) {
    BrowserHistory *h = browser_history_create("leetcode.com");
    browser_history_visit(h, "google.com");
    browser_history_visit(h, "facebook.com");
    browser_history_visit(h, "youtube.com");
    CHECK_STR("facebook.com", browser_history_back(h, 1));
    CHECK_STR("google.com", browser_history_back(h, 1));
    CHECK_STR("facebook.com", browser_history_forward(h, 1));
    browser_history_visit(h, "linkedin.com");
    CHECK_STR("linkedin.com", browser_history_forward(h, 2));
    CHECK_STR("google.com", browser_history_back(h, 2));
    CHECK_STR("leetcode.com", browser_history_back(h, 7));
    browser_history_free(h);
}
