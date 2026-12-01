#ifndef PAUSESTATE_H
#define PAUSESTATE_H

#include "gameState.h"

class Texture;
class PlayState;

class PauseState : public GameState {

    // Atributos públicos de PauseState
    public:

        // Constructor del estado de pausa
        PauseState(Game* game, Texture* continueGameButtonTexture,
            Texture* saveGameButtonTexture, PlayState* playState, 
            Texture* loadGameButtonTexture, Texture* returnToMenuButtonTexture,
            Texture* quitGameButtonTexture);

    // Atributos protegidos de PauseState

    // Atributos privados de PauseState
    private:

        static constexpr float CONTINUE_BUTTON_Y_FACTOR = 1.0f / 4.0f;
        static constexpr float SAVE_BUTTON_Y_FACTOR = 7.0f / 20.0f;
        static constexpr float LOAD_BUTTON_Y_FACTOR = 9.0f / 20.0f;
        static constexpr float RETURN_BUTTON_Y_FACTOR = 11.0f / 20.0f;
        static constexpr float QUIT_BUTTON_Y_FACTOR = 13.0f / 20.0f;

        // Texturas de los botones
        Texture* continueGameButtonTexture;
        Texture* saveGameButtonTexture;
        Texture* loadGameButtonTexture;
        Texture* returnToMenuButtonTexture;
        Texture* quitGameButtonTexture;

        // Referencia al estado de juego
        PlayState* playState;

};

#endif