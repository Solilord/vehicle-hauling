// Geometry and travel of the steel ramp plate. Every look is one flat plate.
// Offsets run from the object's origin to the middle of its top rear edge.
constexpr uint64_t SteelAlt = 0x9eb6565d74fbde58ull; // prop_am_steel_sheet_02b
struct Plate {
    uint64_t model = Steel;
    float scale = 1.f, top = 3.353f, x = -.0625f, z = .045f, length = 6.698f, half = 1.3695f;
};
constexpr Plate steelSheet(float k) {
    return {Steel, k, 3.353f * k, -.0625f * k, .045f * k, 6.698f * k, 1.3695f * k};
}
// The full sheet is 2.74 m wide and stands out on both sides of the truck.
constexpr float TruckWidthScale = .9f;
enum PlateLook { FullSheet, NarrowSheet, OtherSheet, PlateLooks };
static_assert(PlateLooks == settings::RampLooks);
static Plate choosePlate(int look) {
    if (look == NarrowSheet)
        return steelSheet(TruckWidthScale);
    if (look == OtherSheet) {
        alignas(16) V lo{}, hi{};
        bounds(SteelAlt, lo, hi);
        const float width = hi.x - lo.x, size = hi.y - lo.y, height = hi.z - lo.z;
        char line[128];
        snprintf(line, sizeof line, "Ramp: other sheet measures %.3f x %.3f x %.3f m.", width, size, height);
        logLine(line);
        // Too short is too steep, too narrow drops a wheel, too thick is a step.
        if (width > 1.9f && width < 3.f && size > 4.5f && size < 9.f && height > 0.f && height < .30f)
            return {SteelAlt, 1.f, hi.y, (lo.x + hi.x) * .5f, hi.z, size, width * .5f};
        logLine("Ramp: other sheet unsuitable, using the full sheet.");
    }
    return steelSheet(1.f);
}
// Point on the running surface, measured down the ramp from the hinge.
static V platePoint(Entity plate, const Plate &look, float down, float x = 0) {
    return point(plate, look.top - down, look.x + x, look.z);
}
// The plate slides out from under the deck, comes up to the edge, then tips.
constexpr float CarrierRampSeconds = 4.8f;
struct PlateTravel {
    float inset, drop, tilt; // Metres forward of the hinge, metres below it, share of the final angle.
};
static float plateEase(float a) {
    a = fminf(1, fmaxf(0, a));
    return a * a * (3 - 2 * a);
}
static PlateTravel plateTravel(float progress, float size) {
    return {(size - .25f) * (1 - plateEase(progress / .58f)), .16f * (1 - plateEase((progress - .58f) / .10f)),
            plateEase((progress - .66f) / .34f)};
}
static float truckLevel(float rise, float run) {
    return run > .001f && isfinite(rise) ? fmaxf(-.28f, fminf(.28f, atan2f(rise, run))) : 0.f;
}
