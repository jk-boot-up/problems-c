#ifndef AUTHENTICATION_MANAGER_H
#define AUTHENTICATION_MANAGER_H

/*
 * Tokens that expire a fixed time after they were created or renewed last. The times of all calls rise strictly. Release it
 * with authentication_manager_free.
 */
typedef struct AuthenticationManager AuthenticationManager;

AuthenticationManager *authentication_manager_create(int time_to_live);
/* Creates a token; the id is copied. */
void authentication_manager_generate(AuthenticationManager *m, const char *token_id, int current_time);
/* Renews the token if it exists and has not expired. */
void authentication_manager_renew(AuthenticationManager *m, const char *token_id, int current_time);
/* Returns the number of tokens that have not expired. */
int authentication_manager_count(AuthenticationManager *m, int current_time);
void authentication_manager_free(AuthenticationManager *m);

#endif
