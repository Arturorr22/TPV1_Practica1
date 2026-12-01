#include "bow.h"

#include "game.h"
#include "texture.h"
#include "error.h"
#include "gameStates/playState.h"

// Implementación del constructor de la clase Bow
Bow::Bow(PlayState* playState, const Rectangle& rect, Texture* texture, 
    const int numArrows, const bool loaded) 
    : SceneObject(playState, rect, texture)
    , numArrows(numArrows)
    , loaded(loaded)
    , bowDir(dir::none)
{}

// Implementación del método handleEvent de la clase Bow
void Bow::handleEvent(const SDL_Event& event) {

    // Detectamos si se pulsa una tecla
    if (event.type == SDL_EVENT_KEY_DOWN) {

        // Comprobamos si el jugador quiere mover el arco
        if (event.key.key == SDLK_DOWN) {
            bowDir = dir::down;
        }
        else if (event.key.key == SDLK_UP) {
            bowDir = dir::up;
        }

        // Comprobamos si el jugador quiere cargar o disparar el arco
        if (event.key.key == SDLK_LEFT && numArrows > NO_ARROWS) loaded = true;
        else if (event.key.key == SDLK_RIGHT && loaded) {
            --numArrows;
            if (PlayState* state = SceneObject::getState()) {
                state->createArrow(SceneObject::getRect());
            }
            loaded = false;
        }
    }
    else if (event.type == SDL_EVENT_KEY_UP && (event.key.key == SDLK_UP 
        || event.key.key == SDLK_DOWN)) {
        bowDir = dir::none;
    }
}

// Implementación del método render de la clase Bow
void Bow::render() const {
    if (SceneObject:: getTexture() != nullptr) {
        SceneObject:: getTexture()->renderFrame(SceneObject::getRect().to_sdl(), BOW_ROW, (loaded ? LOADED_FRAME : UNLOADED_FRAME));
    }
}

// Implemetación del método update de la clase Bow
bool Bow::update(const float delta) {

    // En función de la dirección comprobamos si se saldría de los límites de la pantalla
    // Si no se saldría, movemos el arco
    if (bowDir == dir::down && 
        SceneObject::getRect().getTopLeftCorner().getY() + SceneObject::getRect().getHeight() + BOW_SPEED * delta <= Game::WINDOW_HEIGHT) {
        SceneObject::moveRect(Vector2D(NO_HORIZONTAL_SPEED, BOW_SPEED * delta));
    }
    else if (bowDir == dir::up && SceneObject::getRect().getTopLeftCorner().getY() -
        BOW_SPEED * delta > MIN_VERTICAL_POSITION) {
        SceneObject::moveRect(Vector2D(NO_HORIZONTAL_SPEED, -BOW_SPEED * delta));
    }
    
    return true;
}

// Implementación del método hit de la clase Bow
bool Bow::hit(const Rectangle&) {

    // Las colisiones con el arco no las contamos, por lo que devolvemos falso
    return false;
}

// Implementación del método getArrows de la clase Bow
int Bow::getArrows() const {
    return numArrows;
}

// Implementación del método increaseArrows de la clase Bow
void Bow::increaseArrows() {
    numArrows += ARROWS_PER_REWARD;
}

// Implementación de la sobreesctritura del método saveObject
void Bow::saveObject(std::ostream& savedFile) const {

    // Escribimos una B para identificar el arco
    savedFile << "B ";
    SceneObject::saveObject(savedFile);

    // Incluimos el número de flechas y el estado de carga del arco
    savedFile << numArrows << " " << (loaded ? LOADED_FLAG : NOT_LOADED_FLAG) << "\n";
}

// Implementación de la sobreescritura del método loadObject
void Bow::loadObject(std::istream& savedGameFile, const int lineNumber) {

    // Llamamos al loadObject de SceneObject para comprobar que sea válido
    SceneObject::loadObject(savedGameFile, lineNumber);

    // Leemos los datos propios del arco
    int arrowCount, loadedFlag;

    // Comprobamos que la lectura de los datos sea correcta y que estos sean válidos 
    if (!(savedGameFile >> arrowCount >> loadedFlag)|| arrowCount < NO_ARROWS
        || (loadedFlag != NOT_LOADED_FLAG && loadedFlag != LOADED_FLAG)) {
        throw FileFormatError("saved.txt", lineNumber, "Formato inválido del arco.");
    }

    // Modificamos los valores restantes del arco
    numArrows = arrowCount;
    loaded = (loadedFlag == LOADED_FLAG);
}