#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include "gameObject.h"
#include "rectangle.h"

class Texture;
class PlayState;

class SceneObject : public GameObject {
    public:

        // Método que comprueba si se da la colisión entre dos objetos de la escena
        virtual bool hit(const Rectangle& obj);

        // Método de la clase SceneObject que guarda todos los datos relativos a
        // un objeto de la clase que son vitales para su recreación
        virtual void saveObject(std::ostream& savedFile) const; 

        // Carga los datos de un SceneObject ya existente
        virtual void loadObject(std::istream& savedGameFile, const int lineNumber);
        
    protected:

        // Constructor de la clase
        SceneObject(PlayState* playState, const Rectangle& rect, Texture* texture);

        // Getter y move del rectángulo
        const Rectangle& getRect() const;
        void moveRect(const Vector2D<>& v);

        // Getter de texture
        Texture* getTexture() const;

        // Método para verificar si el estado recibido es un estado de juego
        PlayState* getState() const;

    private:

        static constexpr float MIN_POSITION = 0.0f;
        static constexpr float MIN_DIMENSION = 0.0f;

        // Dimensiones y posición del objeto en escena representados por un rectángulo
        Rectangle rect;

        // Textura del objeto de la escena
        Texture* texture;
};

#endif