//// h
/*
 * Person key_name[i] used the key card at the time key_time[i] ("HH:MM", all on one day). Returns the names of all who used
 * it at least three times within an hour, in alphabetical order.
 */
StrVec alert_names(char *const *key_name, char *const *key_time, int n);
//// v1
typedef struct {
    const char *name, *time;
} Use;

static int by_name_and_time(const void *a, const void *b) {
    const Use *x = a, *y = b;
    int order = strcmp(x->name, y->name);
    return order != 0 ? order : strcmp(x->time, y->time);
}

static int minute(const char *time) { return 60 * atoi(time) + atoi(time + 3); }

StrVec alert_names(char *const *key_name, char *const *key_time, int n) {
    Use *uses = xmalloc((size_t)n * sizeof *uses);
    for (int i = 0; i < n; i++) uses[i] = (Use){key_name[i], key_time[i]};
    qsort(uses, (size_t)n, sizeof *uses, by_name_and_time);
    StrVec out = {0};
    for (int i = 2; i < n; i++) {
        const char *name = uses[i].name;
        if (strcmp(name, uses[i - 2].name) != 0 || minute(uses[i].time) - minute(uses[i - 2].time) > 60) continue;
        if (out.len == 0 || strcmp(out.data[out.len - 1], name) != 0) strvec_push(&out, copy_str(name));
    }
    free(uses);
    return out;
}
//// v2
static bool three_within_an_hour(Vec *times) {
    sort_ints(times->data, times->len);
    for (int i = 2; i < times->len; i++) {
        if (times->data[i] - times->data[i - 2] <= 60) return true;
    }
    return false;
}

StrVec alert_names(char *const *key_name, char *const *key_time, int n) {
    StrMap people = {0};                          /* name -> index in times */
    Vec *times = xcalloc((size_t)n, sizeof *times); /* minutes since midnight */
    for (int i = 0; i < n; i++) {
        int next = people.map.size, person = (int)smap_get(&people, key_name[i], next);
        if (person == next) smap_put(&people, key_name[i], person);
        vec_push(&times[person], 60 * atoi(key_time[i]) + atoi(key_time[i] + 3));
    }
    StrVec out = {0};
    for (MapEntry *e = NULL; (e = smap_next(&people, e));) {
        if (three_within_an_hour(&times[e->value])) strvec_push(&out, copy_str(e->str));
        vec_free(&times[e->value]);
    }
    if (out.len > 0) qsort(out.data, (size_t)out.len, sizeof *out.data, cmp_str);
    smap_free(&people);
    free(times);
    return out;
}
//// sub
Text like "name time" sorts by name first and then by time. => Order the records by name first and then by time.
A `TreeMap` delivers the names in order. => At the end, the names found are sorted.
//// test
TEST(examples) {
    char *names1[] = {"daniel", "daniel", "daniel", "luis", "luis", "luis", "luis"};
    char *times1[] = {"10:00", "10:40", "11:00", "09:00", "11:00", "13:00", "15:00"};
    CHECK_STRVEC("[daniel]", alert_names(names1, times1, 7));
    char *names2[] = {"alice", "alice", "alice", "bob", "bob", "bob", "bob"};
    char *times2[] = {"12:01", "12:00", "18:00", "21:00", "21:20", "21:30", "23:00"};
    CHECK_STRVEC("[bob]", alert_names(names2, times2, 7));
    char *names3[] = {"john", "john", "john"}, *times3[] = {"23:58", "23:59", "00:01"};
    CHECK_STRVEC("[]", alert_names(names3, times3, 3));
    char *names4[] = {"b", "b", "b", "a", "a", "a"}, *times4[] = {"01:00", "01:10", "01:20", "05:00", "05:01", "06:00"};
    CHECK_STRVEC("[a,b]", alert_names(names4, times4, 6));
}
