#ifndef ACTIVE_SECTION_TRADE_H
#define ACTIVE_SECTION_TRADE_H

/*
 * One trade turns a block of ones between two zeros into zeros, and then a block of zeros between two ones (the ends of s
 * count as ones) into ones. Returns the largest number of ones after at most one trade.
 */
int max_active_sections_after_trade(const char *s);

#endif
