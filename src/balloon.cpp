#include "balloon.h"

#include <format>

#include "texture.h"
#include "error.h"
#include "gameStates/playState.h"

// Implementación del constructor de la clase Balloon
Balloon::Balloon(PlayState* playState, const Rectangle& rect, Texture* texture, 
    const Vector2D<>& speed, const int color, const bool exploded,
    const int animationFrame) 
    : MobileObject(playState, rect, texture, speed)
    , color(color)
    , exploded(exploded)
    , animationFrame(animationFrame)
{}

// Implementación del método hit de la clase Balloon
bool Balloon::hit(const Rectangle& obj) {
    if (exploded || !SceneObject::hit(obj))
        return false;

    exploded = true;
    return true;
}

// Implementación del método render de la clase Balloon
void Balloon::render() const {
    if (SceneObject::getTexture() != nullptr) {
        SceneObject::getTexture()->renderFrame(SceneObject::getRect().to_sdl(), color, animationFrame);
    }
}

// Implementación del método update de la clase Balloon
bool Balloon::update(const float delta) {
    if (!exploded) {
        return MobileObject::update(delta);
    }
    else {
        ++animationFrame;
        if (animationFrame == EXPLOSION_FRAMES) {
            getState()->createReward(SceneObject::getRect());
        }
        return animationFrame != EXPLOSION_FRAMES;
    }
}

// Implementación del método saveObject de la clase Balloon
void Balloon::saveObject(std::ostream& savedFile) const {

    // Escribimos una b minúscula para indicar que se trata de un globo
    savedFile << "b ";

    // Llamamos al método saveObject de MobileObject
    MobileObject::saveObject(savedFile);

    // Añadimos los atributos propios del globo
    savedFile << std::format("{} {} {}", color, exploded ? EXPLODED_FLAG : NOT_EXPLODED_FLAG,
        animationFrame) << "\n";
}

// Implementación del método loadObject de la clase Balloon
void Balloon::loadObject(std::istream& savedGameFile, const int lineNumber) {

    // Leemos los datos del MobileObject
    MobileObject::loadObject(savedGameFile, lineNumber);

    // Leemos los datos propios del globo
    int colorIndex, explodedFlag, animationFrame;

    if (!(savedGameFile >> colorIndex >> explodedFlag >> animationFrame) ||
        MobileObject::getSpeed().getX() != ZERO_SPEED ||
        MobileObject::getSpeed().getY() >= ZERO_SPEED ||
        colorIndex < FIRST_COLOR_INDEX || colorIndex > MAX_COLOR_INDEX ||
        (explodedFlag != NOT_EXPLODED_FLAG && explodedFlag != EXPLODED_FLAG) ||
        animationFrame < FIRST_ANIMATION_FRAME || animationFrame >= EXPLOSION_FRAMES) {
        throw FileFormatError("saved.txt", lineNumber, "Formato inválido del globo.");
    }

    // Devolvemos el globo
    color = colorIndex;
    exploded = (explodedFlag == EXPLODED_FLAG);
    this->animationFrame = animationFrame;
} 