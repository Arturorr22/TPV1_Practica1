#include "mainMenuState.h"

#include "../texture.h"
#include "../buttonsAndEvents/button.h"
#include "../game.h"

// Implementación del constructor de MainMenuState
MainMenuState::MainMenuState(Game* game, Texture* backgroundTexture, Texture* newGameButtonTexture, 
    Texture* loadGameButtonTexture, Texture* quitGameButtonTexture) 
    : GameState(game)
    , backgroundTexture(backgroundTexture)
    , newGameButtonTexture(newGameButtonTexture)
    , loadGameButtonTexture(loadGameButtonTexture)
    , quitGameButtonTexture(quitGameButtonTexture)
{

    // Creamos el rectángulo para el fondo
    // De esta forma evitamos crearlo en cada render
    backgroundRect = Rectangle({0, 0}, backgroundTexture->getFrameWidth(),
        backgroundTexture->getFrameHeight());

    // Creamos el boton de nueva partida, con su callback, y lo añadimos al estado
    Rectangle newGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(newGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT / 2.5}, newGameButtonTexture->getFrameWidth(), newGameButtonTexture->getFrameHeight());            
    Button* newGameButton = new Button(this, newGameButtonRect, newGameButtonTexture);
    newGameButton->connect([game]() { game->newGame(); });
    addObject(newGameButton);
    addEventListener(newGameButton);
    
    // Creamos el botón de cargar partida, con su callback, y lo añadimos al estado
    Rectangle loadGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(loadGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 8 / 15}, loadGameButtonTexture->getFrameWidth(), loadGameButtonTexture->getFrameHeight());
    Button* loadGameButton = new Button(this, loadGameButtonRect, loadGameButtonTexture);
    loadGameButton->connect([game]() { game->loadGame(); });
    addObject(loadGameButton);
    addEventListener(loadGameButton);

    // Creamos el botón de salir del juego, con su callback, y lo añadimos al estado
    Rectangle quitGameButtonRect({Game::WINDOW_WIDTH / 2 - (float)(quitGameButtonTexture->getFrameWidth() / 2), 
        Game::WINDOW_HEIGHT * 2 / 3}, quitGameButtonTexture->getFrameWidth(), quitGameButtonTexture->getFrameHeight());
    Button* quitGameButton = new Button(this, quitGameButtonRect, quitGameButtonTexture);
    quitGameButton->connect([game]() { game->quitGame(); });
    addObject(quitGameButton);
    addEventListener(quitGameButton);
    
}

// Implementación del método render de MainMenuState
void MainMenuState::render() const {

    // Renderizamos el fondo para que ocupe toda la pantalla
    backgroundTexture->renderRect(backgroundRect.to_sdl());

    // Llamamos al render padre para que llame al render de todos los objetos del menú
    GameState::render();

}