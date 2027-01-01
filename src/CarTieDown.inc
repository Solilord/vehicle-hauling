// Four straps hold a car on a body without the game's load slot. Each is a
// native distance constraint with a maximum length only. It takes tension,
// so the car keeps its own physics, suspension and doors but cannot slide.
// Build 1.0.2.1: _CONSTRAIN_ENTITY_TO_ENTITY reads one script struct whose
// first field points to its type, which has to state a size of 0x40.
namespace tieDown {
struct alignas(16) Request {
    uint64_t pad{};
    const void *type{}; // The native takes the address of this field.
    Entity truck{};
    V onTruck{}, onCar{}; // In each vehicle's own space.
    int truckBone = -1, carBone = -1;
    float strength = 10000.f; // The game's own value for this constraint.
    float length = -1.f;      // Negative: the distance at the time of the call.
};
static_assert(offsetof(Request, type) == 8 && offsetof(Request, truck) == 0x10 && offsetof(Request, onTruck) == 0x20 &&
              offsetof(Request, onCar) == 0x30 && offsetof(Request, truckBone) == 0x40 &&
              offsetof(Request, length) == 0x4c);

#ifdef MULE_TEST
static bool supported() { return fake::strapsReady; }
static bool holds(uint32_t id) { return fake::strapHeld(id); }
#else
static unsigned char *supportedImage() {
    size_t size{};
    auto image = static_cast<unsigned char *>(getGameImage(&size));
    // The type check and the constraint manager used by the native.
    return image && size > 0xa95dee8 && getGameVersion() == 1794606036u &&
                   !memcmp(image + 0x3c35d00, "\x66\x83\x78\x70\x40", 5) &&
                   !memcmp(image + 0x3c35eae, "\xb9\xa0\x0b\x02\0", 5)
               ? image
               : nullptr;
}
static bool supported() { return supportedImage(); }
// The game drops a constraint together with either body. Its slot is then
// empty or carries a new revision.
static bool holds(uint32_t id) {
    auto image = supportedImage();
    unsigned char *world{}, *table{}, *strap{};
    uint16_t revision{};
    uint32_t active{};
    if (id < 65536 || !image || !PoseView::read(image + 0xa95dee0, world) || !world ||
        !PoseView::read(world + 0x20bb0, table) || !table)
        return false;
    auto entry = table + 16 * (id & 65535);
    return PoseView::read(entry + 8, revision) && revision == id >> 16 && PoseView::read(entry, strap) && strap &&
           PoseView::read(strap + 0x10, active) && active == id;
}
#endif
static bool holds(const TrackMount &m) {
    for (uint32_t id : m.strap)
        if (!holds(id))
            return false;
    return true;
}
// The constraints are invisible. Draw the game's own carrier straps over them.
// Build 1.0.2.1: _ROPE_CREATE reads optional values, each after a byte that
// states whether it is set, and a list of attachments.
namespace webbing {
constexpr size_t EndSize = 0xe0, ListHeader = 0x28;
struct Request {
    alignas(16) unsigned char values[0xf0]{};
    // The attachments start at 0x28 and hold vectors, so the list itself lies
    // eight bytes past a 16 byte boundary.
    alignas(16) unsigned char storage[8 + ListHeader + 2 * EndSize]{};
    unsigned char *list() { return storage + 8; }
};
template <class T> static void put(unsigned char *at, size_t offset, T value) { memcpy(at + offset, &value, sizeof value); }

static void describe(Request &r, Entity truck, V onTruck, Entity car, V onCar) {
    auto *v = r.values;
    // The same values as the sliding bed's straps (0x19a22c0).
    put(v, 0x00, uint8_t(1)), put(v, 0x04, 0x86dc224cu);  // Rope type.
    put<const void *>(v, 0x08, r.list());
    put(v, 0xa0, uint8_t(1)), put(v, 0xa4, .001f);        // Slack.
    put(v, 0xc4, uint8_t(1)), put(v, 0xc8, 0);            // No points in between.
    for (size_t flag : {0xd4, 0xd6, 0xd8})                // Set, but off.
        put(v, flag, uint8_t(1));
    auto *list = r.list();
    put(list, 0x08, 2);
    put(list, 0x10, int(EndSize));
    for (int i = 0; i < 2; ++i) {
        auto *end = list + ListHeader + i * EndSize;
        put(end, 0x10, uint8_t(1));
        put(end, 0x1c, uint8_t(2));                       // Tied to an end of the rope.
        put(end, 0x20, uint16_t(i ? 0 : 1));
        put(end, 0x80, i ? car : truck);
        put(end, 0xa0, uint8_t(1));                       // Position in the vehicle's space.
        V at = i ? onCar : onTruck;
        at._w = 0;
        put(end, 0xb0, at);
        put(end, 0xd0, uint8_t(1));
    }
}
#ifdef MULE_TEST
static bool supported() { return fake::strapsReady; }
#else
static bool supported() {
    size_t size{};
    auto image = static_cast<unsigned char *>(getGameImage(&size));
    return image && size > 0x44802c4 && getGameVersion() == 1794606036u &&
           !memcmp(image + 0x44801f0, "\x55\x41\x57\x41\x56\x41\x55\x41\x54\x56\x57\x53\x48\x81\xec\x38\x02\0\0", 19) &&
           !memcmp(image + 0x4480968, "\x48\x8d\x44\x08\x28", 5);
}
#endif
// Cars have a strap bone at each corner for the carrier.
static bool carPoint(const PoseView &rig, Entity car, int i, V &out) {
#ifdef MULE_TEST
    (void)rig, (void)car, (void)i, (void)out;
    return false;
#else
    static constexpr uint32_t bones[4] = {0x8924db8au, 0xe7f1360du, 0xb79f3882u, 0x0d6280efu};
    const int slot = rig.slot(GET_ENTITY_BONE_INDEX_BY_NAME(car, bones[i]));
    Pose at{};
    if (slot < 0 || !PoseView::read(rig.modelPose(slot), at) ||
        !(fabsf(at.p.x) < 2.f && fabsf(at.p.y) < 5.f && fabsf(at.p.z) < 2.f))
        return false;
    out = at.p;
    return true;
#endif
}
} // namespace webbing
static void undress(TrackMount &m) {
    for (Entity &rope : m.webbing) {
        if (rope.valid()) {
            alignas(16) Entity handle = rope;
            game::invoke<void>(vise::natives::PHYSICS::_ROPE_DELETE, &handle);
        }
        rope = {};
    }
}
static bool dressed(const TrackMount &m) { return m.webbing[3].valid(); }
static bool dress(TrackMount &m, Entity truck, Entity car, uint64_t key, float floor) {
    undress(m);
    if (!webbing::supported())
        return false;
    alignas(16) V lo{}, hi{};
    bounds(key, lo, hi);
    PoseView rig{};
    const bool bound = rig.bind(car);
    V ends[4]{};
    bool own = bound;
    for (int i = 0; i < 4 && own; ++i)
        own = webbing::carPoint(rig, car, i, ends[i]);
    if (!own)
        for (int i = 0; i < 4; ++i)
            ends[i] = {(lo.x + hi.x) * .5f + (i & 1 ? .32f : -.32f) * (hi.x - lo.x),
                       (lo.y + hi.y) * .5f + (i & 2 ? .40f : -.40f) * (hi.y - lo.y), lo.z + (hi.z - lo.z) * .22f};
    const V middle = relative(truck, car);
    for (int i = 0; i < 4; ++i) {
        // Down to the floor, outward and a little past the car.
        V at = GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(truck, point(car, ends[i].y, ends[i].x, ends[i].z));
        const float side = at.x < middle.x ? -1.f : 1.f, end = at.y < middle.y ? -1.f : 1.f;
        at.x = fmaxf(-1.10f, fminf(1.10f, at.x + side * .35f));
        at.y += end * .45f;
        at.z = floor + .03f;
        webbing::Request request{};
        webbing::describe(request, truck, at, car, ends[i]);
        m.webbing[i] = game::invoke<Entity>(vise::natives::PHYSICS::_ROPE_CREATE,
                                            static_cast<const void *>(request.values));
        if (!m.webbing[i].valid()) {
            undress(m);
            return false;
        }
    }
    logLine(own ? "Straps: visible straps on the car's own points." : "Straps: visible straps on estimated points.");
    return true;
}
// The rope type may still have to load, so try again for a while.
static void keepDressed(float dt, Cargo &load) {
    auto &m = load.mount;
    if (m.releasing || dressed(m) || m.dressTries >= 10 || (m.dressDelay -= dt) > 0)
        return;
    m.dressDelay = 1.f;
    if (!dress(m, load.truck, load.car, load.model, load.bed) && ++m.dressTries == 10)
        logLine("Straps: no visible straps, the car is still held.");
}
static void cut(TrackMount &m) {
    undress(m);
    for (uint32_t &id : m.strap) {
        if (id)
            game::invoke<void>(vise::natives::PHYSICS::_REMOVE_CONSTRAINT, int(id));
        id = 0;
    }
}
static bool tighten(TrackMount &m, Entity truck, Entity car, uint64_t key) {
    cut(m);
    alignas(16) V lo{}, hi{};
    bounds(key, lo, hi);
    const float width = hi.x - lo.x, length = hi.y - lo.y, height = hi.z - lo.z;
    if (!supported() || !(width > .5f && width < 4.f && length > 1.f && length < 12.f && height > .3f && height < 5.f))
        return false;
    alignas(16) static unsigned char type[0x80]{};
    type[0x70] = 0x40;
    for (int i = 0; i < 4; ++i) {
        const float side = i & 1 ? 1.f : -1.f, end = i & 2 ? 1.f : -1.f;
        Request request{};
        request.type = type;
        request.truck = truck;
        request.onCar = {(lo.x + hi.x) * .5f + side * width * .40f, (lo.y + hi.y) * .5f + end * length * .40f,
                         lo.z + height * .30f};
        // Each corner is pulled down and outward, so together they stop the
        // car in every direction but down into its springs.
        const V world = point(car, request.onCar.y + end * .70f, request.onCar.x + side * .60f, request.onCar.z - .45f);
        request.onTruck = GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(truck, world);
        request.onTruck._w = 0;
        m.strap[i] = game::invoke<uint32_t>(vise::natives::PHYSICS::_CONSTRAIN_ENTITY_TO_ENTITY, car,
                                            static_cast<const void *>(&request.type));
        if (!holds(m.strap[i])) {
            cut(m);
            return false;
        }
    }
    return true;
}
static bool tied(const Cargo &load) { return load.mount.strapped && holds(load.mount); }
static bool tied(Entity truck, Entity car) {
    const auto *state = findVehicle(truck);
    return state && state->cargo.car == car && tied(state->cargo);
}

// Returns false where the straps cannot be made. The rigid mount is used then.
static bool start(Ramp &ramp, Cargo &load, Entity car, bool reverse) {
    TrackMount mount{};
    mount.active = mount.strapped = true;
    mount.reverse = reverse;
    mount.home = mount.offset = relative(ramp.truck, car);
    const uint64_t key = model(car);
    if (!tighten(mount, ramp.truck, car, key)) {
        logLine("Straps: unavailable, using the rigid mount.");
        return false;
    }
    load = {ramp.truck, car, key, ramp.bed, .12f, 1.5f, true, ramp.key, {}, mount};
    PHYSICS::ACTIVATE_PHYSICS(car);
    logLine("Straps: car tied down. Use D-pad right in the loaded vehicle to release.");
    return true;
}
static void monitor(float dt, Ramp &ramp, Cargo &load) {
    auto &m = load.mount;
    load.wait -= dt;
    m.repairDelay = fmaxf(0.f, m.repairDelay - dt);
    if (load.wait > 0 && !m.releasing)
        return;
    load.wait = .12f;
    const bool valid = same(load.truck, load.truckKey) && same(load.car, load.model);
    if (valid && !m.releasing) {
        const float play = DeckContact::separation(m.home, relative(load.truck, load.car));
        if (play > m.play + .05f) {
            m.play = play;
            char line[96];
            snprintf(line, sizeof line, "Straps: play %.2f m, truck speed %.1f.", play, GET_ENTITY_SPEED(load.truck));
            logLine(line);
        }
        if (holds(m))
            return keepDressed(.12f, load);
        if (play < .60f) { // Still in place: put the lost strap back.
            if (m.repairDelay > 0)
                return;
            m.repairDelay = .75f;
            const bool again = tighten(m, load.truck, load.car, load.model);
            logLine(again ? "Straps: lost, tied down again." : "Straps: lost, retrying.");
            return;
        }
    }
    cut(m);
    ramp.blocked = load.car;
    ramp.approaching = {};
    ramp.still = 0;
    logLine(m.releasing ? "Straps: released." : "Straps: car lost.");
    load = {};
}
} // namespace tieDown
