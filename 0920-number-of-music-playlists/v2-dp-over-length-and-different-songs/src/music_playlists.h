#ifndef MUSIC_PLAYLISTS_H
#define MUSIC_PLAYLISTS_H

/*
 * A playlist has goal songs, contains each of n songs at least once, and repeats a song only after k others. Returns the
 * number of such playlists, modulo 1,000,000,007.
 */
int num_music_playlists(int n, int goal, int k);

#endif
