#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include "reshade.hpp"

extern "C" __declspec(dllexport) const char *NAME = "Miuna ReShade Control";
extern "C" __declspec(dllexport) const char *DESCRIPTION = "Global ReShade switch for MiunaKKHelper.";

namespace {
constexpr int unavailable = -1;
constexpr int idle = -1;
std::atomic<int> current_state{unavailable};
std::atomic<int> requested_state{idle};
std::atomic<reshade::api::effect_runtime *> last_runtime{nullptr};

void on_present(reshade::api::effect_runtime *runtime)
{
    last_runtime.store(runtime);
    const int enabled = requested_state.exchange(idle);
    if (enabled != idle)
    {
        runtime->set_effects_state(enabled != 0);
        if (runtime->get_effects_state() == (enabled != 0))
            reshade::set_config_value(runtime, "MiunaGlobalToggle", "EffectsEnabled", enabled != 0);
    }

    current_state.store(runtime->get_effects_state() ? 1 : 0);
}

void on_destroy(reshade::api::effect_runtime *runtime)
{
    auto expected = runtime;
    if (last_runtime.compare_exchange_strong(expected, nullptr))
        current_state.store(unavailable);
}
}

extern "C" __declspec(dllexport) int MiunaGetReShadeState()
{
    return current_state.load();
}

extern "C" __declspec(dllexport) int MiunaRequestReShadeState(int enabled)
{
    if ((enabled != 0 && enabled != 1) || current_state.load() == unavailable)
        return 0;
    requested_state.store(enabled);
    return 1;
}

BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        if (!reshade::register_addon(module)) return FALSE;
        reshade::register_event<reshade::addon_event::reshade_present>(on_present);
        reshade::register_event<reshade::addon_event::destroy_effect_runtime>(on_destroy);
    }
    else if (reason == DLL_PROCESS_DETACH)
    {
        reshade::unregister_event<reshade::addon_event::destroy_effect_runtime>(on_destroy);
        reshade::unregister_event<reshade::addon_event::reshade_present>(on_present);
        reshade::unregister_addon(module);
    }
    return TRUE;
}
