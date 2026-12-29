#ifndef UNIQUE_EMAILS_H
#define UNIQUE_EMAILS_H

/*
 * In front of the '@' of an address, dots and everything from the first '+' on are ignored. Returns how many of the n
 * addresses are different.
 */
int num_unique_emails(char *const *emails, int n);

#endif
