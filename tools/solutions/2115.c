//// h
/*
 * ingredients[i] lists what recipe i of n needs: supplies, of which there is no end, or other recipes. Returns the recipes
 * that can be made, in any order.
 */
StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count);
//// v1
StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count) {
    StrMap have = {0};
    StrVec made = {0};
    for (int i = 0; i < count; i++) smap_add(&have, supplies[i]);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; i < n; i++) {
            if (smap_has(&have, recipes[i])) continue;
            bool all = true;
            for (int k = 0; k < ingredients[i].len; k++) all &= smap_has(&have, ingredients[i].data[k]);
            if (!all) continue;
            smap_add(&have, recipes[i]);
            strvec_push(&made, copy_str(recipes[i]));
            changed = true;
        }
    }
    smap_free(&have);
    return made;
}
//// v2
StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count) {
    StrMap list_of = {0}; /* ingredient -> its list in used_by */
    Vec2 used_by = {0};
    int *missing = xmalloc((size_t)n * sizeof *missing);
    for (int i = 0; i < n; i++) {
        missing[i] = ingredients[i].len;
        for (int k = 0; k < ingredients[i].len; k++) {
            const char *name = ingredients[i].data[k];
            if (!smap_has(&list_of, name)) {
                smap_put(&list_of, name, used_by.len);
                vec2_push(&used_by, (Vec){0});
            }
            vec_push(&used_by.data[smap_get(&list_of, name, 0)], i);
        }
    }
    const char **ready = xmalloc((size_t)(count + n) * sizeof *ready);
    int tail = 0;
    for (int i = 0; i < count; i++) ready[tail++] = supplies[i];
    StrVec made = {0};
    for (int head = 0; head < tail; head++) {
        long long list = smap_get(&list_of, ready[head], -1);
        if (list < 0) continue; /* nobody needs it */
        for (int k = 0; k < used_by.data[list].len; k++) {
            int i = used_by.data[list].data[k];
            if (--missing[i] > 0) continue;
            strvec_push(&made, copy_str(recipes[i]));
            ready[tail++] = recipes[i];
        }
    }
    smap_free(&list_of);
    vec2_free(&used_by);
    free(missing);
    free(ready);
    return made;
}
//// test
#define NAMES(...) {.data = (char *[]){__VA_ARGS__}, .len = COUNT(char *, __VA_ARGS__)}

TEST(examples) {
    StrVec bread[] = {NAMES("yeast", "flour")};
    CHECK_STRVEC_ANY("[bread]", find_all_recipes((char *[]){"bread"}, bread, 1, STRS("yeast", "flour", "corn")));
    StrVec three[] = {NAMES("yeast", "flour"), NAMES("bread", "meat"), NAMES("sandwich", "meat", "bread")};
    CHECK_STRVEC_ANY("[bread,burger,sandwich]", find_all_recipes((char *[]){"bread", "sandwich", "burger"}, three, 3,
                                                                 STRS("yeast", "flour", "meat")));
    StrVec circle[] = {NAMES("b"), NAMES("a")}, half[] = {NAMES("c"), NAMES("a", "d")};
    CHECK_STRVEC_ANY("[]", find_all_recipes((char *[]){"a", "b"}, circle, 2, STRS("c")));
    CHECK_STRVEC_ANY("[a]", find_all_recipes((char *[]){"a", "b"}, half, 2, STRS("c")));
}
