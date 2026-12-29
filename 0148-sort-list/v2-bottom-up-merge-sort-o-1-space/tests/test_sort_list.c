#include "sort_list.h"
#include "list_node.h"
#include "util.h"
#include "test.h"

TEST(four) {
    CHECK_LIST("[1,2,3,4]", sort_list(LIST(4, 2, 1, 3)));
}

TEST(with_negatives) {
    CHECK_LIST("[-1,0,3,4,5]", sort_list(LIST(-1, 5, 3, 4, 0)));
}

TEST(empty) {
    CHECK(sort_list(NULL) == NULL);
}

TEST(random) {
    int values[1000];
    srand(7);
    for (int i = 0; i < 1000; i++) values[i] = rand() % 200 - 100;
    ListNode *head = sort_list(list_from(values, 1000)), *n = head;
    sort_ints(values, 1000);
    CHECK_INT(1000, list_length(head));
    for (int i = 0; i < 1000 && n; i++, n = n->next) CHECK_INT(values[i], n->val);
    list_free(head);
}

int main(void) {
    RUN(four);
    RUN(with_negatives);
    RUN(empty);
    RUN(random);
    return test_failures != 0;
}
