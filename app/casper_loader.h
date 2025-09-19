
#ifndef CASPER_LOADER_H
#define CASPER_LOADER_H

#include <SDL.h>
#include <dlfcn.h>

namespace casper {
    // Function pointer types matching casper.h
    typedef void (*InitFunc)(SDL_Window* window, void* gl_context);
    typedef void (*UpdateFunc)();
    typedef bool (*EventFunc)(SDL_Event* event);
    typedef void (*DestroyFunc)();

    // Dynamic loading functions
    bool LoadCasper();
    void UnloadCasper();
    
    // Wrapper functions (similar to mygui::Invoke...)
    void InvokeInit(SDL_Window* window, void* gl_context);
    void InvokeUpdate();
    bool InvokeEvent(SDL_Event* event);
    void InvokeDestroy();
    
    // Check if Casper is loaded and available
    bool IsLoaded();
}

#endif // CASPER_LOADER_H
