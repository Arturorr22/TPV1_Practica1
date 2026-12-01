#ifndef LABEL_H
#define LABEL_H

#include <SDL3/SDL_pixels.h>

#include "../gameObject.h"
#include "../rectangle.h"

class Texture;

class Label : public GameObject {

    // Atributos públicos de Label
    public:
    
        static constexpr int DEFAULT_FRAME_INDEX = 0;

        // Contructor de Label
        Label(GameState* gameState, const Rectangle& rect, Texture* texture,
            int frameRow = DEFAULT_FRAME_INDEX, int frameColumn = DEFAULT_FRAME_INDEX);

        // Método update de Label
        bool update(const float delta) override;

        // Método render de Label (Sobreescritura)
        void render() const override;

    // Atributos protegidos de Label
    protected:

        // Getter del rectángulo
        Rectangle getRect() const;

        // Método que renderiza Label con otro color
        void renderPressed() const;

    // Atributos privados de Label
    private: 

        // Constante para el color de Label presionado
        static constexpr SDL_Color LABEL_PRESSED_COLOR = {255, 255, 0, 255};

        // Dimensiones y posición de Label
        Rectangle rect;

        // Textura de Label
        Texture* texture;
        int frameRow;
        int frameColumn;

};

#endif