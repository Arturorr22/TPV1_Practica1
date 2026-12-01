#include "mainMenuState.h"

#include "../texture.h"
#include "../buttonsAndEvents/button.h"
#include "../game.h"
#include "../fileDialog.h"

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
    backgroundRect = Rectangle({Game::WINDOW_ORIGIN, Game::WINDOW_ORIGIN},
        backgroundTexture->getFrameWidth(),
        backgroundTexture->getFrameHeight());

    // Creamos el boton de nueva partida, con su callback, y lo añadimos al estado
    Rectangle newGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(newGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT / NEW_GAME_BUTTON_Y_DIVISOR}, newGameButtonTexture->getFrameWidth(),
        newGameButtonTexture->getFrameHeight());
    Button* newGameButton = new Button(this, newGameButtonRect, newGameButtonTexture);
    newGameButton->connect([game]() { game->newGame(); });
    addObject(newGameButton);
    addEventListener(newGameButton);
    
    // Creamos el fileDialog tanto para cargar
    std::string basePath = SDL_GetBasePath();
    FileDialog* fileDialog = new FileDialog(this, basePath + "savedGames/");
    fileDialog->addFilter("Partidas guardadas", "txt");
    addObject(fileDialog);

    // Creamos el botón de cargar partida, con su callback, y lo añadimos al estado
    Rectangle loadGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(loadGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * LOAD_GAME_BUTTON_Y_FACTOR}, loadGameButtonTexture->getFrameWidth(),
        loadGameButtonTexture->getFrameHeight());
    Button* loadGameButton = new Button(this, loadGameButtonRect, loadGameButtonTexture);
    loadGameButton->connect([fileDialog, game]() {
        fileDialog->openFile([game](const std::string& fileName) {
            game->loadGame(fileName);
        });
    });
    addObject(loadGameButton);
    addEventListener(loadGameButton);

    // Creamos el botón de salir del juego, con su callback, y lo añadimos al estado
    Rectangle quitGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(quitGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * QUIT_GAME_BUTTON_Y_FACTOR}, quitGameButtonTexture->getFrameWidth(),
        quitGameButtonTexture->getFrameHeight());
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