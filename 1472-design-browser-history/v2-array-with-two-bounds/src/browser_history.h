#ifndef BROWSER_HISTORY_H
#define BROWSER_HISTORY_H

/* The pages of one browser tab. All returned addresses belong to the history and are valid until the next visit. */
typedef struct BrowserHistory BrowserHistory;

BrowserHistory *browser_history_create(const char *homepage);
/* Opens url and forgets all pages ahead. */
void browser_history_visit(BrowserHistory *h, const char *url);
/* Move by up to steps pages and return the page that is open then. */
const char *browser_history_back(BrowserHistory *h, int steps);
const char *browser_history_forward(BrowserHistory *h, int steps);
void browser_history_free(BrowserHistory *h);

#endif
