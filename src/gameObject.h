#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameState;

class GameObject {

    // Atributos públicos de GameObject
    public:
        
        // Destructor virtual
        virtual ~GameObject() = default;

        // Render y update virtuales que después se sobreescribirán
        virtual void render() const = 0;
        virtual bool update(const float delta) = 0;
        
    // Atributos protegidos de GameObject
    protected:

        // Constructor de la clase
        GameObject(GameState* gameState);

        // Puntero a Game
        GameState* gameState;

};

#endif 