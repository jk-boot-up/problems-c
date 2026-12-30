//// h
/*
 * Each of the n entries is a count and a domain, like "9001 discuss.leetcode.com"; a visit also counts for all parents of
 * the domain. Returns an entry for each domain and parent, in any order. The caller frees the result.
 */
StrVec subdomain_visits(char *const *cpdomains, int n);
//// v1
typedef struct Node Node;
struct Node {
    const char *domain; /* the rest of an entry from this name on */
    int length;         /* of the name, up to the next dot or the end */
    int visits;
    Node *child, *next; /* first child, next child of the same parent */
};

/* Returns the child with this name, which is created if necessary. */
static Node *child_of(Node *parent, const char *domain, int length) {
    for (Node *c = parent->child; c; c = c->next) {
        if (c->length == length && strncmp(c->domain, domain, (size_t)length) == 0) return c;
    }
    Node *added = xcalloc(1, sizeof *added);
    *added = (Node){.domain = domain, .length = length, .next = parent->child};
    parent->child = added;
    return added;
}

/* Adds the entries of all domains below the node and frees the nodes. */
static void collect(Node *node, StrVec *out) {
    for (Node *c = node->child, *next; c; c = next) {
        next = c->next;
        StrBuf entry = {0};
        sb_int(&entry, c->visits);
        sb_char(&entry, ' ');
        sb_str(&entry, c->domain);
        strvec_push(out, sb_take(&entry));
        collect(c, out);
        free(c);
    }
}

StrVec subdomain_visits(char *const *cpdomains, int n) {
    Node root = {0};
    for (int i = 0; i < n; i++) {
        const char *domain = strchr(cpdomains[i], ' ') + 1, *end = domain + strlen(domain);
        Node *node = &root;
        while (end > domain) { /* the last name before end */
            const char *begin = end;
            while (begin > domain && begin[-1] != '.') begin--;
            node = child_of(node, begin, (int)(end - begin));
            node->visits += atoi(cpdomains[i]);
            end = begin > domain ? begin - 1 : begin;
        }
    }
    StrVec out = {0};
    collect(&root, &out);
    return out;
}
//// v2
StrVec subdomain_visits(char *const *cpdomains, int n) {
    StrMap visits = {0};
    for (int i = 0; i < n; i++) {
        const char *cut = strchr(cpdomains[i], ' ');
        for (; cut; cut = strchr(cut + 1, '.')) *smap_at(&visits, cut + 1) += atoi(cpdomains[i]);
    }
    StrVec out = {0};
    for (MapEntry *e = NULL; (e = smap_next(&visits, e));) {
        StrBuf entry = {0};
        sb_int(&entry, e->value);
        sb_char(&entry, ' ');
        sb_str(&entry, e->str);
        strvec_push(&out, sb_take(&entry));
    }
    smap_free(&visits);
    return out;
}
//// sub
* Time: **O(L)** — each part once. => * Time: **O(L · b)** — each part once; `b` is the largest number of children of a node, which are searched one after another.
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[9001 com,9001 discuss.leetcode.com,9001 leetcode.com]", subdomain_visits(STRS("9001 discuss.leetcode.com")));
    CHECK_STRVEC_ANY("[1 intel.mail.com,5 org,5 wiki.org,50 yahoo.com,900 google.mail.com,901 mail.com,951 com]",
                     subdomain_visits(STRS("900 google.mail.com", "50 yahoo.com", "1 intel.mail.com", "5 wiki.org")));
}
