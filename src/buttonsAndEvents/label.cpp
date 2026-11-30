#include "label.h"

#include "../texture.h"

// Implementación del constructor de Label
Label::Label(GameState* gameState, const Rectangle& rect, Texture* texture,
    int frameRow, int frameColumn)
    : GameObject(gameState)
    , rect(rect)
    , texture(texture)
    , frameRow(frameRow)
    , frameColumn(frameColumn)
{
}

// Implementación del método update de Label
bool Label::update(const float delta) {
    return true;
}

// Implementación del método render de Label
void Label::render() const {
    if (texture != nullptr) {
        texture->renderFrame(rect.to_sdl(), frameRow, frameColumn);
    }
}

void Label::renderPressed() const {
    if (texture != nullptr) {
        texture->render(rect.to_sdl(), LABEL_PRESSED_COLOR);
    }
}

// Implementación del método getRect de Label
Rectangle Label::getRect() const {
    return rect;
}