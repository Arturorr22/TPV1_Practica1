#include "gameState.h"

#include "../gameObject.h"
#include "../buttonsAndEvents/eventHandler.h"

// Implementación del constructor de GameState
GameState::GameState(Game* game) 
    : game(game) 
{
}

// Implementación del destructor de GameState
GameState::~GameState() {
    freeResources();
}

// Implementación del método render de GameState
void GameState::render() const {

    // Recorremos todos los GameObjects y los renderizamos
    for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) {
        (*it)->render();
    }
}

// Implementación del método update de GameState
void GameState::update(const float delta) {

    // Recorremos todos los GameObjects y los actualizamos, eliminando aquellos cuyo update devuelva false
    auto it = gameObjects.begin();
    while (it != gameObjects.end()) {
        if (!((*it)->update(delta))) {
            it = gameObjects.erase(it);
        }
        else ++it;
    }
}

// Implementación del método handleEvent de GameState
void GameState::handleEvent(const SDL_Event& event) {

    // Recorremos todos los EventHandlers transfiriendoles el evento captado
    for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
        (*it)->handleEvent(event);
    }
}

// Implementación del método getGame de GameState
Game* GameState::getGame() const {
    return game;
}

// Implementación del método addObject de GameState
void GameState::addObject(GameObject* gameObject) {
    gameObjects.push_back(gameObject);
}

// Implementación del método addEventListener de GameState
void GameState::addEventListener(EventHandler* eventHandler) {
    eventHandlers.push_back(eventHandler);
}

// Implementación del método freeResources
void GameState::freeResources() {
    
    // Destruimos todos los GameObjects creados
    auto it1 = gameObjects.begin();
    while (it1 != gameObjects.end()) {
        delete (*it1);
        it1 = gameObjects.erase(it1);
    }

    // Destruimos los eventHandlers creados
    auto it2 = eventHandlers.begin();
    while (it2 != eventHandlers.end()) {
        it2 = eventHandlers.erase(it2);
    }
}

// Implementación del método removeObject
void GameState::removeObject(GameObject* gameObject) {

    bool erased = false;
    auto it = gameObjects.begin();
    while (it != gameObjects.end() && !erased) {
        if ((*it) == gameObject) {
            it = gameObjects.erase(it);
            erased = true; 
        }
        else ++it;
    }
}