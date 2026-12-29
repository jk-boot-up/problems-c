#include "string_game_character.h"

char kth_character(int k) { return (char)('a' + __builtin_popcount((unsigned)k - 1) % 26); }
