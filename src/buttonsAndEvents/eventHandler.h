#ifndef EVENTHANDLER_H
#define EVENTHANDLER_H

#include <SDL3/SDL_events.h>

class EventHandler {

    // Atributos públicos de EventHandler
    public:

        // Método virtual puro handleEvent
        virtual void handleEvent(const SDL_Event& event) = 0;

    // Atributos protegidos de EventHandler

    // Atributos privados de EventHandler

};

#endif