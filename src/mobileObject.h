#ifndef MOBILEOBJECT_H
#define MOBILEOBJECT_H

#include "sceneObject.h"
#include "vector2D.h"

class MobileObject : public SceneObject {
    public:

        // Constructor de la clase MobileObject
        MobileObject(PlayState* playState, const Rectangle& rect, Texture* texture, 
            const Vector2D<>& speed);

        // Sobreescritura del método update heredado de la clase GameObject
        bool update(const float delta) override;

        // Sobreescritura del método saveObject heredado de la clase SceneObject
        void saveObject(std::ostream& savedFile) const override;
        
        // Método que carga los datos de un MobileObject ya existente
        void loadObject(std::istream& savedGameFile, const int lineNumber) override;

    protected:

        // Getter de la velocidad
        const Vector2D<>& getSpeed() const;

        // Modificador de la velocidad
        void setSpeed(const Vector2D<>& newSpeed);

    private:

        static constexpr float MIN_POSITION = 0.0f;

        // Velocidad del objeto móvil
        Vector2D<> speed;
};

#endif