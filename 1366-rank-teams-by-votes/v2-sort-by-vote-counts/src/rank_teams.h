#ifndef RANK_TEAMS_H
#define RANK_TEAMS_H

/*
 * Each vote lists all teams (letters A to Z), the best first. The team with the most first places leads; ties are decided by
 * the second places and so on, finally by the letter. Returns the ranking; the caller frees it.
 */
char *rank_teams(char *const *votes, int count);

#endif
