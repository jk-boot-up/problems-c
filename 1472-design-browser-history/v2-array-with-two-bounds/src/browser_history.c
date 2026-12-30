#include "browser_history.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
