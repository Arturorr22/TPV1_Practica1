#ifndef ENDSTATE_H
#define ENDSTATE_H

#include "gameState.h"

class Texture;

class EndState : public GameState {

    // Atributos públicos de EndState
    public: 

        // Constructor de la clase
        EndState(Game* game, Texture* returnToMenuButtonTexture,
            Texture* quitGameButtonTexture, Texture* digitsTexture,
            Texture* levelTexture, const int level, Texture* pointsTexture,
            int points);

    // Atributos protegidos de EndState

    // Atributos privados de EndState
    private: 

        // Texturas de los botones
        Texture* returnToMenuButtonTexture;
        Texture* quitGameButtonTexture;
        Texture* digitsTexture;
        Texture* levelTexture;
        Texture* pointsTexture;

        // Nivel y punto
        int level;
        int points;

};

#endif