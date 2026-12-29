#include "employee_importance.h"

int get_importance(const Employee *employees, int n, int id) {
    const Employee *e = employees;
    while (e->id != id) e++;
    int total = e->importance;
    for (int i = 0; i < e->count; i++) total += get_importance(employees, n, e->subordinates[i]);
    return total;
}
