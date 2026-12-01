#ifndef INFOBAR_H
#define INFOBAR_H

#include "gameObject.h"
#include "rectangle.h"

class Texture;

class InfoBar : public GameObject {
    public:

        // Método constructor de la clase InfoBar
        InfoBar(GameState* gameState, Texture* arrowTexture, Texture* digitsTexture, const int arrows, 
            const int playerPoints);

        // Método render de la clase InfoBar
        void render() const override;

        // Método update de la clase InfoBar
        bool update(const float delta) override;

        // Métodos que actualizan el valor de arrows y playerPoints
        void updateArrows(const int newArrowsValue);
        void updatePlayerPoints(const int newPlayerPointsValue);

    private:

        // Constantes para la representación de los datos
        static constexpr int SIZE_DIVISOR = 20;
        static constexpr int DIGIT_ROW = 0;
        static constexpr int ZERO_DIGIT = 0;
        static constexpr int NO_POINTS = 0;
        static constexpr int DECIMAL_BASE = 10;
        static constexpr float ORIGIN = 0.0f;

        // Punteros a la textura de la flecha y de los dígitos
        Texture* arrowTexture;
        Texture* digitsTexture;

        // Variables que almacenan el número de flechas y puntos del jugador
        int arrows;
        int playerPoints;
};


#endif