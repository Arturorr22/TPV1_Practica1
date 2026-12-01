#include "infoBar.h"
#include "game.h"
#include "texture.h"

// Implementación del método constructor de la clase InfoBar
InfoBar::InfoBar(GameState* gameState, Texture* arrowTexture, Texture* digitsTexture, const int arrows, 
    const int playerPoints) 
    : GameObject(gameState)
    , arrowTexture(arrowTexture)
    , digitsTexture(digitsTexture)
    , arrows(arrows)
    , playerPoints(playerPoints)
{}

// Implementación del método render de la clase InfoBar
void InfoBar::render() const {
    if (arrowTexture != nullptr) {
        
        // Creamos un rectángulo arrowsRect que se usará para representar todas las flechas
        // de la InfoBar
        Rectangle arrowsRect({ORIGIN, ORIGIN},
            Game::WINDOW_WIDTH / SIZE_DIVISOR, Game::WINDOW_HEIGHT / SIZE_DIVISOR);
        for (int i = 0; i < arrows; ++i) {
            arrowTexture->render(arrowsRect.to_sdl());
            arrowsRect.move(Vector2D((float)(Game::WINDOW_WIDTH / SIZE_DIVISOR),
                ORIGIN));
        }

        // Creamos un rectángulo digitsRect que se usará para representar la puntuación
        // del jugador
        Rectangle digitsRect({Game::WINDOW_WIDTH - Game::WINDOW_WIDTH / SIZE_DIVISOR,
            ORIGIN},
            Game::WINDOW_WIDTH / SIZE_DIVISOR, Game::WINDOW_HEIGHT / SIZE_DIVISOR);

        // En base a la textura de los dígitos y los puntos del jugador, representamos
        // la puntuación
        if (playerPoints == NO_POINTS) {
            digitsTexture->renderFrame(digitsRect.to_sdl(), DIGIT_ROW, ZERO_DIGIT);
        }
        else {
            int aux = playerPoints;
            while (aux != NO_POINTS) {
                int digit = aux % DECIMAL_BASE;
                digitsTexture->renderFrame(digitsRect.to_sdl(), DIGIT_ROW, digit);
                digitsRect.move(Vector2D(-(float)(Game::WINDOW_WIDTH / SIZE_DIVISOR),
                    ORIGIN));
                aux /= DECIMAL_BASE;
            }
        }
    }
}

// Implementación del método update de InfoBar
bool InfoBar::update(const float) {
    return true;
}

// Implementación de los métodos updateArrows y updatePlayerPoints
void InfoBar::updateArrows(const int newArrowsValue) {
    arrows = newArrowsValue;
}
void InfoBar::updatePlayerPoints(const int newPlayerPointsValue) {
    playerPoints = newPlayerPointsValue;
}
