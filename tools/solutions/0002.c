//// h
/* Adds two numbers whose digits are stored in reverse order. Returns a new list, which the caller frees. */
ListNode *add_two_numbers(const ListNode *l1, const ListNode *l2);
//// v1
/* C has no big integers, so a number is a string of digits, the most significant one first. */
static char *number(const ListNode *list) {
    int n = list_length(list);
    char *digits = xmalloc((size_t)n + 1);
    digits[n] = '\0';
    for (; list; list = list->next) digits[--n] = (char)('0' + list->val);
    return digits;
}

/* Adds two such numbers as on paper; the result has one digit more than the longer one, possibly a leading 0. */
static char *add(const char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (k > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 10);
        carry /= 10;
    }
    return sum;
}

ListNode *add_two_numbers(const ListNode *l1, const ListNode *l2) {
    char *a = number(l1), *b = number(l2), *sum = add(a, b);
    const char *digit = sum;
    if (digit[0] == '0' && digit[1] != '\0') digit++; /* no leading zero */
    ListNode *head = NULL;
    for (; *digit; digit++) head = list_node(*digit - '0', head);
    free(a);
    free(b);
    free(sum);
    return head;
}
//// v2
ListNode *add_two_numbers(const ListNode *l1, const ListNode *l2) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    int carry = 0;
    while (l1 || l2 || carry) {
        int sum = carry;
        if (l1) { sum += l1->val; l1 = l1->next; }
        if (l2) { sum += l2->val; l2 = l2->next; }
        tail->next = list_node(sum % 10, NULL);
        tail = tail->next;
        carry = sum / 10;
    }
    return dummy.next;
}
//// sub
**Library arithmetic.** => **Big-number arithmetic.**
so `BigInteger` is needed. => so the numbers are kept as strings and added by a small big-number routine.
//// test
static ListNode *add_and_free(ListNode *a, ListNode *b) {
    ListNode *sum = add_two_numbers(a, b);
    list_free(a);
    list_free(b);
    return sum;
}

TEST(example1) {
    CHECK_LIST("[7,0,8]", add_and_free(LIST(2, 4, 3), LIST(5, 6, 4)));
}

TEST(zeros) {
    CHECK_LIST("[0]", add_and_free(LIST(0), LIST(0)));
}

TEST(carry_out) {
    CHECK_LIST("[8,9,0,0,1]", add_and_free(LIST(9, 9, 9, 9), LIST(9, 9)));
}
