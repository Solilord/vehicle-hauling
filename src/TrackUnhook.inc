// The game offers the unhook action anew on every update while a car stands in
// a carrier's load slot (0x874850) and drops one that is granted only once.
// Make the same offer for a car on a bed without such a slot.
namespace unhookOffer {
struct State {
    bool ready{}, completed{};
};
#ifndef MULE_TEST
static State renew(Entity car) {
    using MakeTarget = void *(*)(void *, const void *);
    using Offer = unsigned char *(*)(void *, uint32_t, const void *);
    using Ready = bool (*)(const void *, bool, bool, int);
    static constexpr unsigned char offerSig[] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57,
                                                 0x55, 0x53, 0x48, 0x83, 0xec, 0x30, 0x48, 0x8d,
                                                 0xb1, 0x88, 0x01, 0x04, 0x00};
    static constexpr unsigned char targetSig[] = {0x56, 0x48, 0x83, 0xec, 0x20, 0xc5, 0xf8, 0x57,
                                                  0xc0, 0x45, 0x31, 0xc0, 0x48, 0x89, 0xce};
    static constexpr unsigned char readySig[] = {0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xec, 0x28,
                                                 0x44, 0x89, 0xcb, 0x44, 0x89, 0xc6, 0x89, 0xd5};
    size_t size{};
    auto image = static_cast<unsigned char *>(getGameImage(&size));
    if (!image || size < 0xa9b3e20 || getGameVersion() != 1794606036u ||
        memcmp(image + 0x417e80, offerSig, sizeof offerSig) ||
        memcmp(image + 0x5224aa0, targetSig, sizeof targetSig) ||
        memcmp(image + 0x5071430, readySig, sizeof readySig))
        return {};
    unsigned char *manager{};
    PoseView rig{};
    if (!PoseView::read(image + 0xa9b3e18, manager) || !manager || !rig.bind(car) || !rig.vehicle)
        return {};
    alignas(16) unsigned char target[0x80]{};
    reinterpret_cast<MakeTarget>(image + 0x5224aa0)(target, rig.vehicle);
    auto *action = reinterpret_cast<Offer>(image + 0x417e80)(manager, 0x17493a6fu, target);
    uint32_t flags{};
    if (!action || !PoseView::read(action + 0x88, flags))
        return {};
    return {reinterpret_cast<Ready>(image + 0x5071430)(action, true, true, 0), (flags >> 20 & 1) != 0};
}
#endif
} // namespace unhookOffer

// Where the game does not take the offer, draw the hint at the bottom right
// through the VISE overlay for as long as the car can be released.
namespace unhookHint {
// The script thread renews the time, so a stalled script or a closed seat
// takes the hint down by itself.
static std::atomic<uint64_t> shownAt{};
constexpr uint64_t StaleMs = 300;

// Overlay render thread: no game natives here.
static void VISE_CALL draw(void *, const vise_draw_api_v1 *d) {
    const uint64_t at = shownAt.load(std::memory_order_relaxed);
    if (!at || GetTickCount64() - at > StaleMs || !d ||
        d->size < offsetof(vise_draw_api_v1, measure_text_px) + sizeof d->measure_text_px || d->viewport_height < 1)
        return;
    const float s = d->viewport_height / 1080.f, size = 22 * s;
    const auto text = game::view(uiText::get(uiText::Id::Unhook));
    float w{}, h{};
    d->measure_text_px(d->ctx, text, size, VISE_TEXT_WEIGHT_SEMIBOLD, &w, &h);
    const float icon = 30 * s, pad = 12 * s, height = 50 * s;
    const float width = pad + icon + pad + w + pad;
    const float x = d->viewport_width - 48 * s - width, y = d->viewport_height - 150 * s;
    d->draw_rect(d->ctx, x, y, width, height, 0, 0, 0, .62f, 6 * s);
    // A D-pad with its right arm lit.
    const float arm = icon / 3, left = x + pad, top = y + (height - icon) * .5f;
    d->draw_rect(d->ctx, left + arm, top, arm, icon, .5f, .5f, .5f, 1, 2 * s);
    d->draw_rect(d->ctx, left, top + arm, icon, arm, .5f, .5f, .5f, 1, 2 * s);
    d->draw_rect(d->ctx, left + 2 * arm, top + arm, arm, arm, 1, 1, 1, 1, 2 * s);
    d->draw_text_px(d->ctx, left + icon + pad, y + (height - h) * .5f, text, size, VISE_TEXT_WEIGHT_SEMIBOLD,
                    1, 1, 1, 1, VISE_TEXT_ALIGN_LEFT);
}
} // namespace unhookHint

// Read the button directly, and no other control: the general context action
// also fires when the driver gets out.
struct UnhookPrompt {
    static constexpr Hash control = 0x5d1bfa76u;
    float held{};
    bool armed{}, shown{}, offered{};
    float missing = .5f; // Since the game last showed its own prompt.

    void hide() {
        unhookHint::shownAt = 0;
        *this = {};
    }
    bool poll(float dt, unhookOffer::State game = {}) {
        missing = game.ready ? 0 : missing + dt;
        if (game.ready && !offered) {
            offered = true;
            logLine("Tracks: the game offers its own unhook prompt.");
        }
        const bool own = missing >= 1.f;
        unhookHint::shownAt = own ? GetTickCount64() : 0;
        if (own && !shown) {
            shown = true;
            logLine("Tracks: unhook hint shown.");
        }
        // The input can be masked in an ordinary car. Holding it still works.
        const bool pressed = PAD::IS_CONTROL_JUST_PRESSED(0, control);
        const bool down =
            game::invoke<float>(vise::natives::PAD::GET_CONTROL_UNBOUND_NORMAL, 0, control) > .5f;
        if (!armed) { // Ignore a button held since before the hint.
            armed = !pressed && !down && !game.completed;
            return false;
        }
        held = down ? held + dt : 0;
        if (game.completed) {
            logLine("Tracks: unhook by the game's prompt.");
            return true;
        }
        if (!pressed && held < HoldMs * .001f)
            return false;
        logLine(pressed ? "Tracks: unhook by control." : "Tracks: unhook by hold.");
        return true;
    }
};

#ifndef MULE_TEST
// 1.0.2.1 carrier update (0x874850) selects this verb for the driver
// of the slot occupant. Its playeractions entry supplies INTERACT_VEH_UNHOOK,
// the controller glyph and the input. No HUD control registration or pad mask.
struct TrackUnhook {
    static constexpr Hash verb = 0x17493a6fu;
    static constexpr Hash control = UnhookPrompt::control;
    NativePrompt action{};
    UnhookPrompt fixed{};
    Entity car{};
    bool armed{};

    void clear() {
        if (car.valid()) {
            action.hide();
            fixed.hide();
            car = {};
            armed = false;
        }
    }
    void update(Entity driver, float dt) {
        namespace player = vise::natives::PLAYER;
        const Entity truck = trackReleaseTruck(driver);
        if (!truck.valid() || DLC::GET_IS_LOADING_SCREEN_ACTIVE() || STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS() ||
            CAM::IS_SCREEN_FADED_OUT() || MISC::GET_FRAME_TIME() <= 0.f)
            return clear();
        if (car != driver || action.truck != truck) {
            clear();
            car = driver;
            action.truck = truck;
        }
        if (!transporter(truck)) {
            if (fixed.poll(dt, unhookOffer::renew(driver))) {
                clear();
                trackControl();
            }
            return;
        }

        bool completed = false;
        if (action.valid()) {
            if (!action.ready && game::invoke<bool>(player::_IS_INTERACTION_READY, action.id, false)) {
                action.ready = true;
                logLine("Tracks: carrier unhook interaction ready.");
            }
            completed = game::invoke<bool>(player::_GET_HAS_INTERACTION_BEEN_COMPLETED, action.id);
        } else if ((action.retry -= dt) <= 0) {
            // Zero offset targets the occupied vehicle itself. The second
            // flag uses the same action manager path as the carrier.
            const int id = game::invoke<int>(RegisterAction, verb, V{}, car, V{}, false, true, 0, false);
            action.id = id > 0 ? id : 0;
            action.ready = false;
            action.retry = 1.f;
            if (action.valid()) {
                game::invoke<void>(GrantAction, id);
                logLine("Tracks: requested carrier unhook on driver's vehicle.");
            } else {
                logLine("Tracks: carrier unhook interaction unavailable.");
            }
        }

        // Read only the game's vehicle-unhook control. Ignore a held button
        // across seat changes, focus changes and the initial lock.
        const bool down = PAD::IS_CONTROL_PRESSED(0, control);
        const bool pressed = PAD::IS_CONTROL_JUST_PRESSED(0, control);
        if (!armed) {
            armed = !down && !pressed && !completed;
            return;
        }
        if (completed || pressed) {
            clear();
            trackControl();
        }
    }
} trackUnhook;
#endif
