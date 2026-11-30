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