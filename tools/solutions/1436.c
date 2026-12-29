//// h
/*
 * The n paths {from, to} form a line without a loop. Returns the city at the end, from which no path begins; the string
 * still belongs to the paths.
 */
const char *dest_city(char *(*paths)[2], int n);
//// v1
const char *dest_city(char *(*paths)[2], int n) {
    const char *city = paths[0][1];
    for (int i = 0; i < n; i++) {
        if (strcmp(paths[i][0], city) != 0) continue;
        city = paths[i][1];
        i = -1; /* search again from the beginning */
    }
    return city;
}
//// v2
const char *dest_city(char *(*paths)[2], int n) {
    StrMap starts = {0};
    const char *last = NULL;
    for (int i = 0; i < n; i++) smap_add(&starts, paths[i][0]);
    for (int i = 0; i < n && !last; i++) {
        if (!smap_has(&starts, paths[i][1])) last = paths[i][1];
    }
    smap_free(&starts);
    return last;
}
//// test
TEST(examples) {
    char *a[][2] = {{"London", "New York"}, {"New York", "Lima"}, {"Lima", "Sao Paulo"}};
    char *b[][2] = {{"B", "C"}, {"D", "B"}, {"C", "A"}}, *c[][2] = {{"A", "Z"}};
    CHECK_STR("Sao Paulo", dest_city(a, 3));
    CHECK_STR("A", dest_city(b, 3));
    CHECK_STR("Z", dest_city(c, 1));
}
