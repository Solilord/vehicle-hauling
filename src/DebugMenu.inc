namespace debugMenu {
using Handle = uint64_t;
using Action = void(VISE_CALL *)(void *);
using Toggle = void(VISE_CALL *)(void *, int32_t);
using Pick = void(VISE_CALL *)(void *, int32_t);
using Slot = void(VISE_CALL *)();
struct Api {
    uint32_t size;
    uint16_t major, minor;
    vise_status_t(VISE_CALL *submenu)(const char *, const char *, const char *, Handle *);
    vise_status_t(VISE_CALL *remove)(Handle);
    vise_status_t(VISE_CALL *action)(const char *, const char *, const char *, Action, void *, Handle *);
    vise_status_t(VISE_CALL *toggle)(const char *, const char *, const char *, int32_t, Toggle, void *, Handle *);
    Slot unregisterItem, setToggle;
    int32_t(VISE_CALL *open)();
    Slot number, decimal;
    vise_status_t(VISE_CALL *list)(const char *, const char *, const char *, const char *const *, uint32_t, int32_t,
                                   Pick, void *, Handle *);
    Slot header, setNumber, setDecimal, setIndex;
    vise_status_t(VISE_CALL *info)(const char *, const char *, const char *, Handle *);
    vise_status_t(VISE_CALL *update)(Handle, const char *);
};
static_assert(offsetof(Api, info) == 120 && sizeof(Api) == 136);
using GetApi = const Api *(VISE_CALL *)();
struct Module {
    HMODULE handle{};
    const Api *api{};
    Module() {
        if (!GetModuleHandleExW(0, L"vise-menu.asi", &handle))
            return;
        auto get = reinterpret_cast<GetApi>((void *)GetProcAddress(handle, "vise_menu_get_ext_v1"));
        if (get)
            api = get();
    }
    ~Module() {
        if (handle)
            FreeLibrary(handle);
    }
};


static Handle page{};
static const Api *owner{};
static uiText::Locale menuLanguage{};
static void VISE_CALL toggleMaster(void *, int32_t on) {
    settings::master = on != 0;
    settings::dirty = true;
}
static void VISE_CALL toggleBoxRamp(void *, int32_t on) {
    settings::boxRamp = on != 0;
    settings::dirty = true;
}
static void VISE_CALL pickPlate(void *, int32_t index) {
    settings::setRampLook(index);
    settings::dirty = true;
}
static void detach() {
    Module m;
    if (page && m.api && owner == m.api)
        m.api->remove(page);
    page = 0;
    owner = nullptr;
}
static std::atomic<bool> reportRequested{};
static void VISE_CALL report(void *) { reportRequested = true; }
static void tick() {
    if (reportRequested.exchange(false) && settings::master)
        logLine(rampStatus(driven(), true));
    static uint64_t next{};
    const uint64_t now = GetTickCount64();
    if (now < next)
        return;
    next = now + 1000;
    Module m;
    const auto *api = m.api;
    if (api == owner && page) {
        if (menuLanguage == uiText::current())
            return;
        detach();
    }
    owner = nullptr;
    page = 0;
    if (!api || api->size < sizeof(Api) || api->major != 1 ||
        !api->submenu || !api->toggle || !api->remove || !api->action)
        return;
    constexpr const char *id = "vehicle_hauling";
    if (api->submenu(id, "Vehicle Hauling", uiText::get(uiText::Id::Settings), &page) != VISE_OK) {
        page = 0;
        return;
    }
    owner = api;
    menuLanguage = uiText::current();
    static constexpr const char *plates[] = {"1", "2", "3"};
    Handle toggle{};
    if (api->toggle(id, uiText::get(uiText::Id::Master), uiText::get(uiText::Id::MasterHelp), settings::master,
                    toggleMaster, nullptr, &toggle) != VISE_OK ||
        api->toggle(id, uiText::get(uiText::Id::BoxRamp), uiText::get(uiText::Id::BoxRampHelp), settings::boxRamp,
                    toggleBoxRamp, nullptr, &toggle) != VISE_OK ||
        (api->list && api->list(id, uiText::get(uiText::Id::RampPlate), uiText::get(uiText::Id::RampPlateHelp), plates,
                                settings::RampLooks, settings::rampLook, pickPlate, nullptr, &toggle) != VISE_OK) ||
        api->action(id, uiText::get(uiText::Id::Log), uiText::get(uiText::Id::LogHelp), report,
                    nullptr, &toggle) != VISE_OK)
        detach();
}
} // namespace debugMenu
