#include "button.h"

Button::Button(GameState* gameState, const Rectangle& rect, Texture* texture) 
    : Label(gameState, rect, texture)
    , isMouseOver(false)
{
}

// Implementación del método render de Button
void Button::render() const {
    if (isMouseOver) {
        Label::renderPressed();
    }
    else Label::render();
}

// Implementación del método handleEvent de Button
void Button::handleEvent(const SDL_Event& event) {

    // Comprobamos si el evento captado se corresponde con el movimiento del mouse
    if (event.type == SDL_EVENT_MOUSE_MOTION) {

        // Guardamos las coordenadas x e y de este en dos variables diferentes para mayor claridad
        float mouseX = event.motion.x;
        float mouseY = event.motion.y;

        // También guardamos el rectángulo del boton en una variable para evitar llamar al mismo método repetidas veces
        Rectangle buttonRect = Label::getRect();

        // Comprobamos entonces si el mouse se encuentra dentro del rectángulo del boton
        if (mouseX >= buttonRect.getTopLeftCorner().getX() && 
            mouseX <= buttonRect.getTopLeftCorner().getX() + buttonRect.getWidth() && 
            mouseY >= buttonRect.getTopLeftCorner().getY() && 
            mouseY <= buttonRect.getTopLeftCorner().getY() + buttonRect.getHeight()) {
                isMouseOver = true;
            }
        else isMouseOver = false;
    }

    // Si el evento recibido se corresponde con un clic del mouse, comprobamos si el mouse está sobre el botón
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && isMouseOver) {

        std::queue<Callback> callbacksToExecute(callbacks);

        while (!callbacksToExecute.empty()) {
            callbacksToExecute.front()();
            callbacksToExecute.pop();
        }
    }
}

// Implementación del método connect de Button
void Button::connect(const Button::Callback& callback) {
    callbacks.push(callback);
}