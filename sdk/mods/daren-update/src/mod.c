#include "bearite_api.h"
#include "bearite_il2cpp.h"
#include <math.h>

static const BeariteApi* g_api = 0;
static const char* g_mod_id = 0;
static int g_ach_unlocked = 0;
static float g_time = 0.0f;

static void (*orig_set_fov)(void* self, float value, const void* method);

static void hook_set_fov(void* self, float value, const void* method) {
    float new_fov = value;
    g_time += 0.05f;

    if (g_api && g_mod_id) {
        int dangerous = g_api->get_bool(g_mod_id, "dangerous_event", 0);
        int glitch = g_api->get_bool(g_mod_id, "glitch_event", 0);
        int daren = g_api->get_bool(g_mod_id, "daren_mode", 0);
        int unlock_req = g_api->get_bool(g_mod_id, "unlock_saved", 0);

        /* Выдача достижения "Спас его" */
        if (unlock_req && !g_ach_unlocked) {
            g_ach_unlocked = 1;
            if (g_api->unlock_achievement) {
                g_api->unlock_achievement(g_mod_id, "saved_him");
            }
            g_api->log(g_mod_id, "Achievement unlocked: Saved Him!");
        }

        /* Ивент 1: Dangerous (эффект узкого обзора от первого лица) */
        if (dangerous) {
            new_fov = value * 0.55f;
        }

        /* Ивент 3: Millennium Glitch (2000) - резкие скачки камеры */
        if (glitch) {
            new_fov += sinf(g_time * 12.0f) * 18.0f;
        }

        /* Режим проклятия Daren в Хабе - тревожное дыхание камеры */
        if (daren) {
            new_fov += sinf(g_time * 2.5f) * 5.0f;
        }
    }

    if (new_fov < 15.0f) new_fov = 15.0f;
    if (new_fov > 140.0f) new_fov = 140.0f;

    orig_set_fov(self, new_fov, method);
}

__attribute__((visibility("default")))
void bearite_mod_init(const BeariteApi* api, const char* mod_id) {
    g_api = api;
    g_mod_id = mod_id;

    api->log(mod_id, "Daren & Backrooms Events mod loaded! (561 -> 1112 -> 2000)");

    if (!bearite_il2cpp_init(api)) {
        api->log(mod_id, "Failed to init IL2CPP");
        return;
    }

    bearite_hook_method(api, mod_id, "UnityEngine", "Camera", "set_fieldOfView", 1,
                        (void*)hook_set_fov, (void**)&orig_set_fov);
}
