#ifndef REWARD_H
#define REWARD_H

#include "sceneObject.h"

class Reward : public SceneObject {

    // Métodos públicos de Reward
    public:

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

        // Enumerado para el tipo de recompensa
        enum Type {
            level = 0,
            arrows
        };
        Type rewardType;

        // Variable para el frame de la animación
        int animationFrame;

        // Variable para gestionar su destrucción
        bool mustBeDestroyed;

};

#endif