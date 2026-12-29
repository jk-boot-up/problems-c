#include "my_linked_list.h"
#include "test.h"

TEST(examples) {
    MyLinkedList *l = my_linked_list_create();
    my_linked_list_add_at_head(l, 1);
    my_linked_list_add_at_tail(l, 3);
    my_linked_list_add_at_index(l, 1, 2);
    CHECK_INT(2, my_linked_list_get(l, 1));
    my_linked_list_delete_at_index(l, 1);
    CHECK_INT(3, my_linked_list_get(l, 1));
    CHECK_INT(-1, my_linked_list_get(l, 2));
    my_linked_list_add_at_index(l, 5, 9);
    CHECK_INT(-1, my_linked_list_get(l, 5));
    my_linked_list_add_at_index(l, 2, 7);
    CHECK_INT(7, my_linked_list_get(l, 2));
    my_linked_list_delete_at_index(l, 0);
    CHECK_INT(3, my_linked_list_get(l, 0));
    my_linked_list_delete_at_index(l, 3);
    CHECK_INT(7, my_linked_list_get(l, 1));
    my_linked_list_free(l);
}

TEST(matches_array) {
    MyLinkedList *l = my_linked_list_create();
    int values[600], size = 0;
    unsigned seed = 9;
    for (int step = 0; step < 600; step++) {
        seed = seed * 1103515245u + 12345u;
        int index = (int)(seed / 65536 % (unsigned)(size + 1));
        if (step % 3 == 2) {
            my_linked_list_delete_at_index(l, index);
            if (index < size) memmove(values + index, values + index + 1, (size_t)(--size - index) * sizeof *values);
        } else {
            my_linked_list_add_at_index(l, index, step);
            memmove(values + index + 1, values + index, (size_t)(size++ - index) * sizeof *values);
            values[index] = step;
        }
    }
    for (int i = 0; i < size; i++) CHECK_INT(values[i], my_linked_list_get(l, i));
    CHECK_INT(-1, my_linked_list_get(l, size));
    my_linked_list_free(l);
}

int main(void) {
    RUN(examples);
    RUN(matches_array);
    return test_failures != 0;
}
