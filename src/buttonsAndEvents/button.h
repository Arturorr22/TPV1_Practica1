#ifndef BUTTON_H
#define BUTTON_H

#include "label.h"
#include "eventHandler.h"

#include <functional>
#include <queue>

class Button : public Label, public EventHandler {

    // Atributos públicos de Button
    public:

        // Alias para los callbacks
        using Callback = std::function<void()>;

        // Constructor de Button
        Button(GameState* gameState, const Rectangle& rect, Texture* texture);

        // Método render de Button
        void render() const override;

        // Método handleEvent de Button (Sobreescritura)
        void handleEvent(const SDL_Event& event) override;

        // Método connect de Button que permite registrar Callbacks
        void connect(const Button::Callback& callback);

    // Atributos protegidos de Button

    // Atributos privados de Button
    private:

        // Pila de callbacks
        std::queue<Callback> callbacks;

        // Variable para controlar
        bool isMouseOver;
};

#endif