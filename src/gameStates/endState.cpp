#include "endState.h"

#include "../rectangle.h"
#include "../game.h"
#include "../texture.h"
#include "../buttonsAndEvents/button.h"

// Implementación del constructor de EndState
EndState::EndState(Game* game, Texture* returnToMenuButtonTexture,
    Texture* quitGameButtonTexture, Texture* digitsTexture, Texture* levelTexture, 
    const int level, Texture* pointsTexture, int points) 
    : GameState(game)
    , returnToMenuButtonTexture(returnToMenuButtonTexture)
    , quitGameButtonTexture(quitGameButtonTexture)
    , digitsTexture(digitsTexture)
    , levelTexture(levelTexture)
    , level(level)
    , pointsTexture(pointsTexture)
    , points(points)
{

    // Insertamos el texto de nivel
    Rectangle levelRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (pointsTexture->getFrameWidth()
        + POINTS_DIGIT_COUNT * digitsTexture->getFrameWidth()
        + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR) / Game::WINDOW_CENTER_DIVISOR,
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * LABEL_Y_FACTOR
        + quitGameButtonTexture->getFrameHeight())}, levelTexture->getFrameWidth(), 
        levelTexture->getFrameHeight());
    Label* levelText = new Label(this, levelRect, levelTexture);
    addObject(levelText);

    // Insertamos el número del nivel
    Rectangle levelNumberRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (pointsTexture->getFrameWidth()
        + POINTS_DIGIT_COUNT * digitsTexture->getFrameWidth()
        + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR) / Game::WINDOW_CENTER_DIVISOR
        + pointsTexture->getFrameWidth() + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR
        + PRECEDING_DIGIT_COUNT * digitsTexture->getFrameWidth(), Game::WINDOW_HEIGHT
        - (Game::WINDOW_HEIGHT * LABEL_Y_FACTOR + quitGameButtonTexture->getFrameHeight())
        + (levelTexture->getFrameHeight() - digitsTexture->getFrameHeight()) /
            Game::WINDOW_CENTER_DIVISOR},
        digitsTexture->getFrameWidth(), digitsTexture->getFrameHeight());
    Label* levelNumberText = new Label(this, levelNumberRect, digitsTexture,
        FIRST_DIGIT_ROW, level);
    addObject(levelNumberText);

    // Insertamos el texto de la puntuación
    Rectangle pointsRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (pointsTexture->getFrameWidth()
        + POINTS_DIGIT_COUNT * digitsTexture->getFrameWidth()
        + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR) / Game::WINDOW_CENTER_DIVISOR,
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * LABEL_Y_FACTOR
        + quitGameButtonTexture->getFrameHeight()) + levelTexture->getFrameHeight()
        + Game::WINDOW_HEIGHT / POINTS_Y_GAP_DIVISOR}, pointsTexture->getFrameWidth(),
        pointsTexture->getFrameHeight());
    Label* pointsText = new Label(this, pointsRect, pointsTexture);
    addObject(pointsText);

    // Insertamos el valor de la puntuación
    Rectangle pointsNumberRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (pointsTexture->getFrameWidth()
        + POINTS_DIGIT_COUNT * digitsTexture->getFrameWidth()
        + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR) / Game::WINDOW_CENTER_DIVISOR
        + pointsTexture->getFrameWidth() + Game::WINDOW_WIDTH / HORIZONTAL_GAP_DIVISOR
        + PRECEDING_DIGIT_COUNT * digitsTexture->getFrameWidth(),
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * LABEL_Y_FACTOR
        + quitGameButtonTexture->getFrameHeight()) + levelTexture->getFrameHeight()
        + Game::WINDOW_HEIGHT / POINTS_Y_GAP_DIVISOR + (pointsTexture->getFrameHeight()
        - digitsTexture->getFrameHeight()) / Game::WINDOW_CENTER_DIVISOR},
        digitsTexture->getFrameWidth(),
        digitsTexture->getFrameHeight());
    Label* aux;
    if (points == ZERO_POINTS) {
        aux = new Label(this, pointsNumberRect, digitsTexture, FIRST_DIGIT_ROW, ZERO_POINTS);
        addObject(aux);
    }
    else {
        while (points != ZERO_POINTS) {
            aux = new Label(this, pointsNumberRect, digitsTexture, FIRST_DIGIT_ROW,
                points % DECIMAL_BASE);
            addObject(aux);
            pointsNumberRect.move({(float)(-digitsTexture->getFrameWidth()), Game::WINDOW_ORIGIN});
            points /= DECIMAL_BASE;
        }
    }

    // Creamos el botón de volver al menú, con su callback, y lo añadimos al estado
    Rectangle returnToMenuButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(returnToMenuButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * RETURN_BUTTON_Y_FACTOR}, returnToMenuButtonTexture->getFrameWidth(),
        returnToMenuButtonTexture->getFrameHeight());
    Button* returnToMenuButton = new Button(this, returnToMenuButtonRect, returnToMenuButtonTexture);
    returnToMenuButton->connect([game]() { game->returnToMenu(); });
    addObject(returnToMenuButton);
    addEventListener(returnToMenuButton);

    // Creamos el botón de salir del juego, con su callback, y lo añadimos al estado
    Rectangle quitGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(quitGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * QUIT_BUTTON_Y_FACTOR}, quitGameButtonTexture->getFrameWidth(),
        quitGameButtonTexture->getFrameHeight());
    Button* quitGameButton = new Button(this, quitGameButtonRect, quitGameButtonTexture);
    quitGameButton->connect([game]() { game->quitGame(); });
    addObject(quitGameButton);
    addEventListener(quitGameButton);
}