//// h
/* X starts at 0; each operation is "++X", "X++", "--X" or "X--". Returns the final value of X. */
int final_value_after_operations(char *const *operations, int n);
//// v1
int final_value_after_operations(char *const *operations, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(operations[i], "++X") == 0 || strcmp(operations[i], "X++") == 0) x++;
        else if (strcmp(operations[i], "--X") == 0 || strcmp(operations[i], "X--") == 0) x--;
    }
    return x;
}
//// v2
int final_value_after_operations(char *const *operations, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x += 44 - operations[i][1];
    return x;
}
//// sub
Handle the four operations with a switch. => Compare each operation with the four possible texts.
//// test
TEST(examples) {
    CHECK_INT(1, final_value_after_operations(STRS("--X", "X++", "X++")));
    CHECK_INT(3, final_value_after_operations(STRS("++X", "++X", "X++")));
    CHECK_INT(0, final_value_after_operations(STRS("X++", "++X", "--X", "X--")));
}
