#ifndef DOTA2_SENATE_H
#define DOTA2_SENATE_H

/*
 * Senators of the parties R and D act in turn, round after round, and each bans one of the other party. Returns the party
 * that remains, "Radiant" or "Dire".
 */
const char *predict_party_victory(const char *senate);

#endif
