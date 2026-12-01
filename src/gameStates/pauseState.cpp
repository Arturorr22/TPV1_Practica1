#include "pauseState.h"

#include "../rectangle.h"
#include "../game.h"
#include "../texture.h"
#include "../buttonsAndEvents/button.h"
#include "../fileDialog.h"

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
    Rectangle continueGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(continueGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * CONTINUE_BUTTON_Y_FACTOR}, continueGameButtonTexture->getFrameWidth(),
        continueGameButtonTexture->getFrameHeight());
    Button* continueGameButton = new Button(this, continueGameButtonRect, continueGameButtonTexture);
    continueGameButton->connect([game]() { game->continueGame(); });
    addObject(continueGameButton);
    addEventListener(continueGameButton);

    // Creamos el fileDialog tanto para guardar como para cargar
    std::string basePath = SDL_GetBasePath();
    FileDialog* fileDialog = new FileDialog(this, basePath + "savedGames/");
    fileDialog->addFilter("Partidas guardadas", "txt");
    addObject(fileDialog);

    // Creamos el botón de guardar partida, con su callback, y lo añadimos al estado
    Rectangle saveGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(saveGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * SAVE_BUTTON_Y_FACTOR}, saveGameButtonTexture->getFrameWidth(),
        saveGameButtonTexture->getFrameHeight());
    Button* saveGameButton = new Button(this, saveGameButtonRect, saveGameButtonTexture);
    saveGameButton->connect([fileDialog, game, playState]() {
        fileDialog->saveFile([game, playState](const std::string& fileName) {
            game->saveGame(playState, fileName);
        }); 
    });
    addObject(saveGameButton);
    addEventListener(saveGameButton);

    // Creamos el botón de cargar partida, con su callback, y lo añadimos al estado
    Rectangle loadGameButtonRect({Game::WINDOW_WIDTH / Game::WINDOW_CENTER_DIVISOR -
        (float)(loadGameButtonTexture->getFrameWidth() / Game::WINDOW_CENTER_DIVISOR),
        Game::WINDOW_HEIGHT * LOAD_BUTTON_Y_FACTOR}, loadGameButtonTexture->getFrameWidth(),
        loadGameButtonTexture->getFrameHeight());
    Button* loadGameButton = new Button(this, loadGameButtonRect, loadGameButtonTexture);
    loadGameButton->connect([fileDialog, game] {
        fileDialog->openFile([game](const std::string& fileName) {
            game->loadGame(fileName);
        });
    });
    addObject(loadGameButton);
    addEventListener(loadGameButton);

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