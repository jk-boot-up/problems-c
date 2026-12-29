#ifndef CONTAIN_VIRUS_H
#define CONTAIN_VIRUS_H

/*
 * Infected cells (1) infect all healthy neighbours (0) every night. Each day, the region that threatens the most cells is
 * surrounded with walls, one per border to a healthy cell. Returns the number of walls until nothing changes any more.
 */
int contain_virus(int m, int n, int is_infected[m][n]);

#endif
