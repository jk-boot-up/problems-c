#ifndef STRONG_PASSWORD_H
#define STRONG_PASSWORD_H

/*
 * A strong password has 6 to 20 characters, a small letter, a capital letter, a digit, and no three equal characters in a
 * row. Returns the fewest characters to insert, delete or replace.
 */
int strong_password_checker(const char *password);

#endif
