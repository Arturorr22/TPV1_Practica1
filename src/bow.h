#ifndef BOW_H
#define BOW_H

#include "sceneObject.h"
#include "buttonsAndEvents/eventHandler.h"

#include <SDL3/SDL_events.h>


class Bow : public SceneObject, public EventHandler {

    // Atributos públicos de Bow
    public:

        static constexpr int NO_ARROWS = 0;
        static constexpr float NO_HORIZONTAL_SPEED = 0.0f;

        // Constructor de la clase Bow
        Bow(PlayState* playState, const Rectangle& rect, Texture* texture, const int numArrows, 
            const bool loaded);

        // Método para manejar los eventos (Sobreescritura)
        void handleEvent(const SDL_Event& event) override;

        // Declaramos la sobreescritura de los métodos render y update
        void render() const override;
        bool update(const float delta) override;

        // Método hit de la clase Bow
        bool hit(const Rectangle& obj) override;

        // Método del arco que devuelve el número de flechas que este tiene
        int getArrows() const;

        // Método que aumenta el número de flechas
        void increaseArrows();

        // Sobreescritura del método saveObject heredado de SceneObject
        void saveObject(std::ostream& savedFile) const override;

        // Método loadObject para cargar un arco en base a los datos guardados 
        void loadObject(std::istream& savedGameFile, const int lineNumber) override;

    // Atributos privados de Bow
    private:

        // Dirección del movimiento del arco
        enum dir {
            none,
            up,
            down
        };

        // Velocidad de movimiento vertical del arco
        static constexpr float BOW_SPEED = 0.4f;
        static constexpr int ARROWS_PER_REWARD = 3;
        static constexpr float MIN_VERTICAL_POSITION = 0.0f;
        static constexpr int NOT_LOADED_FLAG = 0;
        static constexpr int LOADED_FLAG = 1;

        // Frames de la textura del arco
        static constexpr int BOW_ROW = 0;
        static constexpr int LOADED_FRAME = 0;
        static constexpr int UNLOADED_FRAME = 1;

        // Número de flechas de las que dispone el arco
        int numArrows;

        // Variable que indica si el arco está cargado o no
        bool loaded;

        dir bowDir;
};

#endif