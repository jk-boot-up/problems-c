#ifndef IPO_H
#define IPO_H

/* Starting with capital w, returns the most capital after at most k projects; project i needs capital[i], earns profits[i]. */
int find_maximized_capital(int k, int w, const int *profits, const int *capital, int n);

#endif
