//// h
/* A car park with places for big (1), medium (2) and small (3) cars. Release it with parking_system_free. */
typedef struct ParkingSystem ParkingSystem;

ParkingSystem *parking_system_create(int big, int medium, int small);
/* Parks a car if there is a place of its type; returns whether there was one. */
bool parking_system_add_car(ParkingSystem *p, int car_type);
void parking_system_free(ParkingSystem *p);
//// v1
struct ParkingSystem {
    int capacity[4];
    Vec parked; /* the type of each car */
};

ParkingSystem *parking_system_create(int big, int medium, int small) {
    ParkingSystem *p = xmalloc(sizeof *p);
    *p = (ParkingSystem){.capacity = {0, big, medium, small}};
    return p;
}

bool parking_system_add_car(ParkingSystem *p, int car_type) {
    int same = 0;
    for (int i = 0; i < p->parked.len; i++) same += p->parked.data[i] == car_type;
    if (same == p->capacity[car_type]) return false;
    vec_push(&p->parked, car_type);
    return true;
}

void parking_system_free(ParkingSystem *p) {
    vec_free(&p->parked);
    free(p);
}
//// v2
struct ParkingSystem {
    int places[4]; /* free places per type */
};

ParkingSystem *parking_system_create(int big, int medium, int small) {
    ParkingSystem *p = xmalloc(sizeof *p);
    *p = (ParkingSystem){{0, big, medium, small}};
    return p;
}

bool parking_system_add_car(ParkingSystem *p, int car_type) {
    if (p->places[car_type] == 0) return false;
    p->places[car_type]--;
    return true;
}

void parking_system_free(ParkingSystem *p) { free(p); }
//// test
TEST(example) {
    ParkingSystem *p = parking_system_create(1, 1, 0);
    CHECK(parking_system_add_car(p, 1));
    CHECK(parking_system_add_car(p, 2));
    CHECK(!parking_system_add_car(p, 3));
    CHECK(!parking_system_add_car(p, 1));
    parking_system_free(p);
}
