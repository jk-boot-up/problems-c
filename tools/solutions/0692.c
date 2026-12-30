//// h
/* Returns the k most frequent words, the most frequent first; equally frequent words are in alphabetical order. */
StrVec top_k_frequent(char *const *words, int n, int k);
//// v1
static int by_count(const void *a, const void *b) {
    const MapEntry *p = *(MapEntry *const *)a, *q = *(MapEntry *const *)b;
    if (p->value != q->value) return p->value > q->value ? -1 : 1;
    return strcmp(p->str, q->str);
}

StrVec top_k_frequent(char *const *words, int n, int k) {
    StrMap count = {0};
    for (int i = 0; i < n; i++) ++*smap_at(&count, words[i]);
    MapEntry **unique = xmalloc((size_t)count.map.size * sizeof *unique);
    int size = 0;
    for (MapEntry *e = smap_next(&count, NULL); e; e = smap_next(&count, e)) unique[size++] = e;
    qsort(unique, (size_t)size, sizeof *unique, by_count);
    StrVec out = {0};
    for (int i = 0; i < k; i++) strvec_push(&out, copy_str(unique[i]->str));
    free(unique);
    smap_free(&count);
    return out;
}
//// v2
/* Returns whether a leaves the heap before b: it is less frequent or later in the alphabet. */
static bool weaker(const MapEntry *a, const MapEntry *b) {
    return a->value != b->value ? a->value < b->value : strcmp(a->str, b->str) > 0;
}

static void push(MapEntry **heap, int size, MapEntry *e) {
    int i = size;
    for (; i > 0 && weaker(e, heap[(i - 1) / 2]); i = (i - 1) / 2) heap[i] = heap[(i - 1) / 2];
    heap[i] = e;
}

/* Removes and returns the weakest of the size entries. */
static MapEntry *pop(MapEntry **heap, int size) {
    MapEntry *top = heap[0], *last = heap[--size];
    int i = 0;
    for (int child = 1; child < size; child = 2 * i + 1) {
        if (child + 1 < size && weaker(heap[child + 1], heap[child])) child++;
        if (!weaker(heap[child], last)) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

StrVec top_k_frequent(char *const *words, int n, int k) {
    StrMap count = {0};
    for (int i = 0; i < n; i++) ++*smap_at(&count, words[i]);
    MapEntry **heap = xmalloc((size_t)(k + 1) * sizeof *heap);
    int size = 0;
    for (MapEntry *e = smap_next(&count, NULL); e; e = smap_next(&count, e)) {
        push(heap, size++, e);
        if (size > k) pop(heap, size--);
    }
    MapEntry **best = xmalloc((size_t)k * sizeof *best);
    for (int i = size - 1; i >= 0; i--) best[i] = pop(heap, i + 1); /* the weakest word goes to the end */
    StrVec out = {0};
    for (int i = 0; i < size; i++) strvec_push(&out, copy_str(best[i]->str));
    free(best);
    free(heap);
    smap_free(&count);
    return out;
}
//// sub
The comparator puts higher counts first => The comparison function puts higher counts first
//// test
TEST(examples) {
    CHECK_STRVEC("[i,love]", top_k_frequent(STRS("i", "love", "leetcode", "i", "love", "coding"), 2));
    CHECK_STRVEC("[the,is,sunny,day]", top_k_frequent(STRS("the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"), 4));
}
