#ifndef STUDENTS_UNABLE_TO_EAT_H
#define STUDENTS_UNABLE_TO_EAT_H

/*
 * students[i] is the sandwich (0 or 1) student i wants; sandwiches lists the pile from top to bottom, n of each. The first
 * student takes the top sandwich or goes to the end of the queue. Returns how many cannot eat.
 */
int count_students(const int *students, const int *sandwiches, int n);

#endif
