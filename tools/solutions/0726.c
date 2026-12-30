//// h
/*
 * Returns the elements of a chemical formula in alphabetical order, each followed by its number of atoms if there are more
 * than one. The caller frees the result.
 */
char *count_of_atoms(const char *formula);
//// v1
static int read_number(const char **at) {
    int n = 0;
    while (isdigit((unsigned char)**at)) n = 10 * n + *(*at)++ - '0';
    return imax(1, n);
}

/* Returns the counts of all units up to the end or the next closing bracket; *at moves there. */
static StrMap parse(const char **at) {
    StrMap count = {0};
    while (**at && **at != ')') {
        if (**at == '(') {
            ++*at;
            StrMap inner = parse(at);
            ++*at; /* the closing bracket */
            int times = read_number(at);
            for (MapEntry *e = NULL; (e = smap_next(&inner, e));) *smap_at(&count, e->str) += e->value * times;
            smap_free(&inner);
        } else {
            const char *from = (*at)++;
            while (islower((unsigned char)**at)) ++*at;
            char *name = copy_mem(from, (int)(*at - from));
            *smap_at(&count, name) += read_number(at);
            free(name);
        }
    }
    return count;
}

/* Writes all names in order with their counts. */
static char *write_counts(StrMap *count) {
    const char **names = xmalloc(((size_t)count->map.size + 1) * sizeof *names);
    int size = 0;
    for (MapEntry *e = NULL; (e = smap_next(count, e));) names[size++] = e->str;
    qsort(names, (size_t)size, sizeof *names, cmp_str);
    StrBuf out = {0};
    for (int i = 0; i < size; i++) {
        long long atoms = smap_get(count, names[i], 0);
        sb_str(&out, names[i]);
        if (atoms > 1) sb_int(&out, atoms);
    }
    free(names);
    return sb_take(&out);
}

char *count_of_atoms(const char *formula) {
    StrMap count = parse(&formula);
    char *result = write_counts(&count);
    smap_free(&count);
    return result;
}
//// v2
/* Writes all names in order with their counts. */
static char *write_counts(StrMap *count) {
    const char **names = xmalloc(((size_t)count->map.size + 1) * sizeof *names);
    int size = 0;
    for (MapEntry *e = NULL; (e = smap_next(count, e));) names[size++] = e->str;
    qsort(names, (size_t)size, sizeof *names, cmp_str);
    StrBuf out = {0};
    for (int i = 0; i < size; i++) {
        long long atoms = smap_get(count, names[i], 0);
        sb_str(&out, names[i]);
        if (atoms > 1) sb_int(&out, atoms);
    }
    free(names);
    return sb_take(&out);
}

char *count_of_atoms(const char *formula) {
    StrMap count = {0};
    Vec multipliers = {0};
    vec_push(&multipliers, 1);
    int number = 0, place = 1, end = (int)strlen(formula); /* number: read so far; end: where the current name ends */
    for (int i = end - 1; i >= 0; i--) {
        unsigned char c = (unsigned char)formula[i];
        if (islower(c)) continue;
        if (isdigit(c)) {
            number += (c - '0') * place;
            if (i > 0 && isdigit((unsigned char)formula[i - 1])) place *= 10;
            end = i;
            continue;
        }
        int times = imax(1, number) * vec_top(&multipliers);
        if (c == ')') {
            vec_push(&multipliers, times);
        } else if (c == '(') {
            vec_pop(&multipliers);
        } else {
            char *name = copy_mem(formula + i, end - i);
            *smap_at(&count, name) += times;
            free(name);
        }
        number = 0;
        place = 1;
        end = i;
    }
    char *result = write_counts(&count);
    vec_free(&multipliers);
    smap_free(&count);
    return result;
}
//// sub
A `TreeMap` keeps the names sorted. => At the end, the names are sorted.
one pass; map operations on the names. => one pass, then sorting the names.
//// test
TEST(examples) {
    CHECK_STR_FREE("H2O", count_of_atoms("H2O"));
    CHECK_STR_FREE("H2MgO2", count_of_atoms("Mg(OH)2"));
    CHECK_STR_FREE("K4N2O14S4", count_of_atoms("K4(ON(SO3)2)2"));
    CHECK_STR_FREE("Be32", count_of_atoms("Be32"));
    CHECK_STR_FREE("HO", count_of_atoms("(OH)"));
}
