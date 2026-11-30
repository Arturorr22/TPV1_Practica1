#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <list>
#include <SDL3/SDL.h>

class GameObject;
class EventHandler;
class Game;

class GameState {

    // Atributos públicos de GameState
    public:

        // Destructor de gameState
        virtual ~GameState();

        // Métodos de la clase GameState
        virtual void render() const;
        virtual void update(const float delta);
        virtual void handleEvent(const SDL_Event& event); 
        Game* getGame() const;

    // Atributos protegidos de GameState
    protected:

        // Constructor de GameState
        GameState(Game* game);

        // Métodos addObject y addEventListener
        void addObject(GameObject* gameObject);
        void addEventListener(EventHandler* eventHandler);

        // Método protegido para eliminar los recursos
        virtual void freeResources();

        // Método para quitar un elemento de la lista de gameObjects
        void removeObject(GameObject* gameObject);

        // Puntero a Game
        Game* game;

    // Atributos privados de GameState
    private:

        // Lista de punteros a GameObject
        std::list<GameObject*> gameObjects;

        // Lista de punteros a EventHandler
        std::list<EventHandler*> eventHandlers;

};

#endif