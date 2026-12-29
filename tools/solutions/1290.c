//// h
/* The values of the list, all 0 or 1, are the digits of a binary number (at most 30). Returns the number. */
int get_decimal_value(const ListNode *head);
//// v1
int get_decimal_value(const ListNode *head) {
    StrBuf bits = {0};
    for (; head; head = head->next) sb_char(&bits, (char)('0' + head->val));
    char *text = sb_take(&bits);
    int value = (int)strtol(text, NULL, 2);
    free(text);
    return value;
}
//// v2
int get_decimal_value(const ListNode *head) {
    int value = 0;
    for (; head; head = head->next) value = value << 1 | head->val;
    return value;
}
//// sub
then parse it in base 2. => then parse it in base 2 with `strtol`.
//// test
static int value_and_free(ListNode *head) {
    int value = get_decimal_value(head);
    list_free(head);
    return value;
}

TEST(examples) {
    CHECK_INT(5, value_and_free(LIST(1, 0, 1)));
    CHECK_INT(0, value_and_free(LIST(0)));
    CHECK_INT(18880, value_and_free(LIST(1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0)));
}
