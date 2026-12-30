#include "subdomain_visits.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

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
