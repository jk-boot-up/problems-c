//// h
/* Replaces every "." of a valid IPv4 address by "[.]". The caller frees the result. */
char *defang_ip_addr(const char *address);
//// v1
char *defang_ip_addr(const char *address) {
    int a, b, c, d;
    char out[24]; /* longest result: 255[.]255[.]255[.]255 */
    sscanf(address, "%d.%d.%d.%d", &a, &b, &c, &d);
    snprintf(out, sizeof out, "%d[.]%d[.]%d[.]%d", a, b, c, d);
    return copy_str(out);
}
//// v2
char *defang_ip_addr(const char *address) {
    StrBuf out = {0};
    for (; *address; address++) {
        if (*address == '.') sb_str(&out, "[.]");
        else sb_char(&out, *address);
    }
    return sb_take(&out);
}
//// sub
Library replace => Read and print with the library
Let String.replace do the work. => Let sscanf take the address apart and snprintf put it together again.
**One call.** `replace` works with plain text; `replaceAll` would treat the dot as a regular expression. => **Two calls.** `sscanf` reads the four numbers, and `snprintf` writes them with a bracketed dot between them. This needs a valid address, as the task promises.
to a builder => to the result
//// test
TEST(examples) {
    CHECK_STR_FREE("1[.]1[.]1[.]1", defang_ip_addr("1.1.1.1"));
    CHECK_STR_FREE("255[.]100[.]50[.]0", defang_ip_addr("255.100.50.0"));
}
