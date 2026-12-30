#include "browser_history.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
