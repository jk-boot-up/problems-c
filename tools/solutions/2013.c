//// h
/* Points with coordinates from 0 to 1000. Release it with detect_squares_free. */
typedef struct DetectSquares DetectSquares;

DetectSquares *detect_squares_create(void);
/* Adds the point; equal points count separately. */
void detect_squares_add(DetectSquares *d, const int point[2]);
/* Returns in how many ways three added points form a square, with sides parallel to the axes, together with this point. */
int detect_squares_count(const DetectSquares *d, const int point[2]);
void detect_squares_free(DetectSquares *d);
//// v1
struct DetectSquares {
    Vec points; /* x and y of each point as 1001 * x + y */
    HashMap at; /* the same number -> how often */
};

DetectSquares *detect_squares_create(void) { return xcalloc(1, sizeof(DetectSquares)); }

void detect_squares_add(DetectSquares *d, const int point[2]) {
    int key = 1001 * point[0] + point[1];
    vec_push(&d->points, key);
    ++*map_at(&d->at, key);
}

int detect_squares_count(const DetectSquares *d, const int point[2]) {
    long long total = 0;
    for (int i = 0; i < d->points.len; i++) {
        int x = d->points.data[i] / 1001, y = d->points.data[i] % 1001;
        if (x == point[0] || abs(x - point[0]) != abs(y - point[1])) continue;
        total += map_get(&d->at, 1001 * x + point[1], 0) * map_get(&d->at, 1001 * point[0] + y, 0);
    }
    return (int)total;
}

void detect_squares_free(DetectSquares *d) {
    vec_free(&d->points);
    map_free(&d->at);
    free(d);
}
//// v2
enum { SIZE = 1001 };

struct DetectSquares {
    int at[SIZE][SIZE]; /* how often each point was added */
};

DetectSquares *detect_squares_create(void) { return xcalloc(1, sizeof(DetectSquares)); }

void detect_squares_add(DetectSquares *d, const int point[2]) { d->at[point[0]][point[1]]++; }

int detect_squares_count(const DetectSquares *d, const int point[2]) {
    int x = point[0], y = point[1], total = 0;
    for (int y2 = 0; y2 < SIZE; y2++) {
        int side = abs(y2 - y);
        if (side == 0 || d->at[x][y2] == 0) continue;
        if (x >= side) total += d->at[x][y2] * d->at[x - side][y] * d->at[x - side][y2];
        if (x + side < SIZE) total += d->at[x][y2] * d->at[x + side][y] * d->at[x + side][y2];
    }
    return total;
}

void detect_squares_free(DetectSquares *d) { free(d); }
//// test
#define P(x, y) (const int[]){x, y}

TEST(examples) {
    DetectSquares *d = detect_squares_create();
    CHECK_INT(0, detect_squares_count(d, P(0, 0)));
    detect_squares_add(d, P(3, 10));
    detect_squares_add(d, P(11, 2));
    detect_squares_add(d, P(3, 2));
    CHECK_INT(1, detect_squares_count(d, P(11, 10)));
    CHECK_INT(0, detect_squares_count(d, P(14, 8)));
    detect_squares_add(d, P(11, 2));
    CHECK_INT(2, detect_squares_count(d, P(11, 10)));
    detect_squares_add(d, P(19, 2));
    detect_squares_add(d, P(19, 10));
    CHECK_INT(4, detect_squares_count(d, P(11, 10)));
    detect_squares_free(d);
}
