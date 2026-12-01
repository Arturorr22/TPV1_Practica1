#ifndef REWARD_H
#define REWARD_H

#include "sceneObject.h"

class Reward : public SceneObject {

    // Métodos públicos de Reward
    public:

        static constexpr int LEVEL_REWARD = 0;

        // Constructor de Reward
        Reward(PlayState* playState, const Rectangle& rect, Texture* texture,
            const int rewardType);

        // Declaramos la sobreescritura de los métodos render y update
        void render() const override;
        bool update(const float delta) override;

        // Método hit de la clase Bow
        bool hit(const Rectangle& obj) override;

        // Sobreescritura de los métodos de guardado y carga
        void saveObject(std::ostream& savedFile) const override;
        void loadObject(std::istream& savedGameFile, const int lineNumber) override;

    // Métodos privados de Reward
    private:
    
        // Velocidad de movimiento vertical de la recompensa
        static constexpr float REWARD_SPEED = 0.15f; 
        static constexpr float ZERO_SPEED = 0.0f;
        static constexpr int INITIAL_ANIMATION_FRAME = 0;
        static constexpr int ANIMATION_FRAME_COUNT = 8;

        // Enumerado para el tipo de recompensa
        enum Type {
            level = LEVEL_REWARD,
            arrows
        };
        Type rewardType;

        // Variable para el frame de la animación
        int animationFrame;

        // Variable para gestionar su destrucción
        bool mustBeDestroyed;

};

#endif