#include "reward.h"

#include "sceneObject.h"
#include "texture.h"
#include "game.h"
#include "gameStates/playState.h"
#include "error.h"

// Implementación del constructor de Reward
Reward::Reward(PlayState* playState, const Rectangle& rect, 
    Texture* texture, const int rewardType)
    : SceneObject(playState, rect, texture)
    , rewardType((rewardType == LEVEL_REWARD ? Type::level : Type::arrows))
    , mustBeDestroyed(false)
    , animationFrame(INITIAL_ANIMATION_FRAME)
{
}

// Implemetación del método update de la clase Reward
bool Reward::update(const float delta) {

    // Comprobamos que no salga del borde inferior de la pantalla
    if (SceneObject::getRect().getTopLeftCorner().getY() >= Game::WINDOW_HEIGHT || mustBeDestroyed) {
        return false;
    }

    SceneObject::moveRect(Vector2D(ZERO_SPEED, REWARD_SPEED * delta));
    ++animationFrame;
    return true;  

}

// Implementación del método render de la clase Reward
void Reward::render() const {
    if (SceneObject:: getTexture() != nullptr) {
        SceneObject:: getTexture()->renderFrame(SceneObject::getRect().to_sdl(), rewardType,
            animationFrame % ANIMATION_FRAME_COUNT);
    }
}

// Implementación del método hit de la clase Reward
bool Reward::hit(const Rectangle& obj) {

    // Comprobamos si se da una colisión, en ese caso, en función del tipo
    // de la recompensa, devolvemos una cosa u otra
    if (SceneObject::hit(obj)) {
        if (rewardType == Type::level) {
            getState()->setLoadNextLevelPending();
        }
        else {
            getState()->increaseArrows();
        }
        mustBeDestroyed = true;
    }
    return mustBeDestroyed;
}

// Implementación del método saveObject de Reward
void Reward::saveObject(std::ostream& savedFile) const {
    savedFile << "R ";
    SceneObject::saveObject(savedFile);
    savedFile << rewardType << "\n";
}

// Implementación del método loadObject de Reward
void Reward::loadObject(std::istream& savedGameFile, const int lineNumber) {
    SceneObject::loadObject(savedGameFile, lineNumber);

    int savedRewardType;
    if (!(savedGameFile >> savedRewardType)
        || savedRewardType < Type::level || savedRewardType > Type::arrows) {
        throw FileFormatError("saved.txt", lineNumber, "Formato inválido de la recompensa.");
    }

    rewardType = static_cast<Type>(savedRewardType);
}