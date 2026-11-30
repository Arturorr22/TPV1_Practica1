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
    Rectangle levelRect({Game::WINDOW_WIDTH / 2.0f - (pointsTexture->getFrameWidth() 
        + 3 * digitsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f) / 2.0f,
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * 13.0f / 20.0f
        + quitGameButtonTexture->getFrameHeight())}, levelTexture->getFrameWidth(), 
        levelTexture->getFrameHeight());
    Label* levelText = new Label(this, levelRect, levelTexture);
    addObject(levelText);

    // Insertamos el número del nivel
    Rectangle levelNumberRect({Game::WINDOW_WIDTH / 2.0f - (pointsTexture->getFrameWidth() 
        + 3 * digitsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f) / 2.0f
        + pointsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f 
        + 2 * digitsTexture->getFrameWidth(), Game::WINDOW_HEIGHT
        - (Game::WINDOW_HEIGHT * 13.0f / 20.0f + quitGameButtonTexture->getFrameHeight())
        + (levelTexture->getFrameHeight() - digitsTexture->getFrameHeight()) / 2.0f},
        digitsTexture->getFrameWidth(), digitsTexture->getFrameHeight());
    Label* levelNumberText = new Label(this, levelNumberRect, digitsTexture, 0, level);
    addObject(levelNumberText);

    // Insertamos el texto de la puntuación
    Rectangle pointsRect({Game::WINDOW_WIDTH / 2.0f - (pointsTexture->getFrameWidth() 
        + 3 * digitsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f) / 2.0f,
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * 13.0f / 20.0f 
        + quitGameButtonTexture->getFrameHeight()) + levelTexture->getFrameHeight()
        + Game::WINDOW_HEIGHT / 30.0f}, pointsTexture->getFrameWidth(), pointsTexture->getFrameHeight());
    Label* pointsText = new Label(this, pointsRect, pointsTexture);
    addObject(pointsText);

    // Insertamos el valor de la puntuación
    Rectangle pointsNumberRect({Game::WINDOW_WIDTH / 2.0f - (pointsTexture->getFrameWidth() 
        + 3 * digitsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f) / 2.0f
        + pointsTexture->getFrameWidth() + Game::WINDOW_WIDTH / 40.0f + 2 * digitsTexture->getFrameWidth(),
        Game::WINDOW_HEIGHT - (Game::WINDOW_HEIGHT * 13.0f / 20.0f 
        + quitGameButtonTexture->getFrameHeight()) + levelTexture->getFrameHeight()
        + Game::WINDOW_HEIGHT / 30.0f + (pointsTexture->getFrameHeight() 
        - digitsTexture->getFrameHeight()) / 2.0f}, digitsTexture->getFrameWidth(), 
        digitsTexture->getFrameHeight());
    Label* aux;
    if (points == 0) {
        aux = new Label(this, pointsNumberRect, digitsTexture, 0, 0);
        addObject(aux);
    }
    else {
        while (points != 0) {
            aux = new Label(this, pointsNumberRect, digitsTexture, 0, points % 10);
            addObject(aux);
            pointsNumberRect.move({(float)(-digitsTexture->getFrameWidth()), 0.0f});
            points /= 10;
        }
    }

    // Creamos el botón de volver al menú, con su callback, y lo añadimos al estado
    Rectangle returnToMenuButtonRect({Game::WINDOW_WIDTH / 2 - (float)(returnToMenuButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 11 / 20}, returnToMenuButtonTexture->getFrameWidth(), returnToMenuButtonTexture->getFrameHeight());            
    Button* returnToMenuButton = new Button(this, returnToMenuButtonRect, returnToMenuButtonTexture);
    returnToMenuButton->connect([game]() { game->returnToMenu(); });
    addObject(returnToMenuButton);
    addEventListener(returnToMenuButton);

    // Creamos el botón de salir del juego, con su callback, y lo añadimos al estado
    Rectangle quitGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(quitGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 13 / 20}, quitGameButtonTexture->getFrameWidth(), quitGameButtonTexture->getFrameHeight());
    Button* quitGameButton = new Button(this, quitGameButtonRect, quitGameButtonTexture);
    quitGameButton->connect([game]() { game->quitGame(); });
    addObject(quitGameButton);
    addEventListener(quitGameButton);
}