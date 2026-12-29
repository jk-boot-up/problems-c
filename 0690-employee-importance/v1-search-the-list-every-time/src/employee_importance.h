#ifndef EMPLOYEE_IMPORTANCE_H
#define EMPLOYEE_IMPORTANCE_H

typedef struct {
    int id, importance;
    const int *subordinates; /* ids of the count direct subordinates */
    int count;
} Employee;

/* Returns the importance of the employee with this id and of everybody below, directly or not, in the list of n people. */
int get_importance(const Employee *employees, int n, int id);

#endif
