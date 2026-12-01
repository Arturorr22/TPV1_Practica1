#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include "gameState.h"

#include "../rectangle.h"

class Texture;

class MainMenuState : public GameState {

    // Atributos públicos de MainMenuState
    public:

        // Constructor y destructor de MainMenuState
        MainMenuState(Game* game, Texture* backgroundTexture, Texture* newGameTexture,
            Texture* loadGameButtonTexture, Texture* quitGameButtonTexture);

        // Método render de MainMenuState (Sobreescritura)
        void render() const override;

    // Atributos protegidos de MainMenuState

    // Atributos privados de MainMenuState
    private:

        static constexpr float NEW_GAME_BUTTON_Y_DIVISOR = 2.5f;
        static constexpr float LOAD_GAME_BUTTON_Y_FACTOR = 8.0f / 15.0f;
        static constexpr float QUIT_GAME_BUTTON_Y_FACTOR = 2.0f / 3.0f;

        // Fondo del menú
        Texture* backgroundTexture;
        Rectangle backgroundRect;

        // Texturas de los botones de nueva partida, cargar partida y salir
        Texture* newGameButtonTexture;
        Texture* loadGameButtonTexture;
        Texture* quitGameButtonTexture;

};

#endif