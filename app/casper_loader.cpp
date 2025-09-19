#include "casper_loader.h"
#include <iostream>
#include <cstdlib>

namespace casper {
    static void* g_casper_handle = nullptr;
    static InitFunc g_init_func = nullptr;
    static UpdateFunc g_update_func = nullptr;
    static EventFunc g_event_func = nullptr;
    static DestroyFunc g_destroy_func = nullptr;
    static bool g_loaded = false;

    bool LoadCasper() {
        if (g_loaded) {
            return true;
        }

        // Try to load from the project's build directory first
        const char* possible_paths[] = {
            "./libcasper.so",
            "../libcasper.so",
            "../../cmake-build-debug/libcasper.so",
            "../../../cmake-build-debug/libcasper.so",
            "libcasper.so",
            nullptr
        };

        for (int i = 0; possible_paths[i] != nullptr; i++) {
            g_casper_handle = dlopen(possible_paths[i], RTLD_LAZY);
            if (g_casper_handle) {
                std::cout << "Casper: Loaded library from " << possible_paths[i] << std::endl;
                break;
            }
        }

        if (!g_casper_handle) {
            std::cerr << "Casper: Failed to load libcasper.so: " << dlerror() << std::endl;
            return false;
        }

        // Load function pointers
        g_init_func = (InitFunc)dlsym(g_casper_handle, "CASPER_Init");
        g_update_func = (UpdateFunc)dlsym(g_casper_handle, "CASPER_Update");
        g_event_func = (EventFunc)dlsym(g_casper_handle, "CASPER_Event");
        g_destroy_func = (DestroyFunc)dlsym(g_casper_handle, "CASPER_Destroy");

        if (!g_init_func || !g_update_func || !g_event_func || !g_destroy_func) {
            std::cerr << "Casper: Failed to load required functions from libcasper.so" << std::endl;
            UnloadCasper();
            return false;
        }

        g_loaded = true;
        std::cout << "Casper: Dynamic overlay library loaded successfully" << std::endl;
        return true;
    }

    void UnloadCasper() {
        if (g_casper_handle) {
            dlclose(g_casper_handle);
            g_casper_handle = nullptr;
        }
        
        g_init_func = nullptr;
        g_update_func = nullptr;
        g_event_func = nullptr;
        g_destroy_func = nullptr;
        g_loaded = false;
    }

    void InvokeInit(SDL_Window* window, void* gl_context) {
        if (g_loaded && g_init_func) {
            g_init_func(window, gl_context);
        }
    }

    void InvokeUpdate() {
        if (g_loaded && g_update_func) {
            g_update_func();
        }
    }

    bool InvokeEvent(SDL_Event* event) {
        if (g_loaded && g_event_func) {
            return g_event_func(event);
        }
        return true; // Pass through if not loaded
    }

    void InvokeDestroy() {
        if (g_loaded && g_destroy_func) {
            g_destroy_func();
        }
    }

    bool IsLoaded() {
        return g_loaded;
    }
}
