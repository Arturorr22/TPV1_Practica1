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

        static constexpr float POINTS_DIGIT_COUNT = 3.0f;
        static constexpr int PRECEDING_DIGIT_COUNT = 2;
        static constexpr float HORIZONTAL_GAP_DIVISOR = 40.0f;
        static constexpr float LABEL_Y_FACTOR = 13.0f / 20.0f;
        static constexpr float POINTS_Y_GAP_DIVISOR = 30.0f;
        static constexpr float RETURN_BUTTON_Y_FACTOR = 11.0f / 20.0f;
        static constexpr float QUIT_BUTTON_Y_FACTOR = 13.0f / 20.0f;
        static constexpr int FIRST_DIGIT_ROW = 0;
        static constexpr int ZERO_POINTS = 0;
        static constexpr int DECIMAL_BASE = 10;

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