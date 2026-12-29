#ifndef BEST_TEAM_H
#define BEST_TEAM_H

/*
 * A team must not contain a younger player with a higher score than an older one. Returns the largest total score of a team
 * chosen from the n players.
 */
int best_team_score(const int *scores, const int *ages, int n);

#endif
