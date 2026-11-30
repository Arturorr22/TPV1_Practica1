#include "pauseState.h"

#include "../rectangle.h"
#include "../game.h"
#include "../texture.h"
#include "../buttonsAndEvents/button.h"

// Implementación del constructor de PauseState
PauseState::PauseState(Game* game, Texture* continueGameButtonTexture,
    Texture* saveGameButtonTexture, PlayState* playState,
    Texture* loadGameButtonTexture, Texture* returnToMenuButtonTexture,
    Texture* quitGameButtonTexture)
    : GameState(game)
    , continueGameButtonTexture(continueGameButtonTexture)
    , saveGameButtonTexture(saveGameButtonTexture)
    , loadGameButtonTexture(loadGameButtonTexture)
    , returnToMenuButtonTexture(returnToMenuButtonTexture)
    , quitGameButtonTexture(quitGameButtonTexture)
{

    // Creamos el boton de continuar, con su callback, y lo añadimos al estado
    Rectangle continueGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(continueGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT / 4}, continueGameButtonTexture->getFrameWidth(), continueGameButtonTexture->getFrameHeight());            
    Button* continueGameButton = new Button(this, continueGameButtonRect, continueGameButtonTexture);
    continueGameButton->connect([game]() { game->continueGame(); });
    addObject(continueGameButton);
    addEventListener(continueGameButton);

    // Creamos el botón de guardar partida, con su callback, y lo añadimos al estado
    Rectangle saveGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(saveGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 7 / 20}, saveGameButtonTexture->getFrameWidth(), saveGameButtonTexture->getFrameHeight());            
    Button* saveGameButton = new Button(this, saveGameButtonRect, saveGameButtonTexture);
    saveGameButton->connect([game, playState]() { game->saveGame(playState); });
    addObject(saveGameButton);
    addEventListener(saveGameButton);

    // Creamos el botón de cargar partida, con su callback, y lo añadimos al estado
    Rectangle loadGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(loadGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 9 / 20}, loadGameButtonTexture->getFrameWidth(), loadGameButtonTexture->getFrameHeight());            
    Button* loadGameButton = new Button(this, loadGameButtonRect, loadGameButtonTexture);
    loadGameButton->connect([game]() { game->loadGame(); });
    addObject(loadGameButton);
    addEventListener(loadGameButton);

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