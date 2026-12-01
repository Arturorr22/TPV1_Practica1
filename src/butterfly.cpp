#include "butterfly.h"

#include <cmath>
#include <format>

#include "game.h"
#include "texture.h"
#include "error.h"
#include "gameStates/playState.h"

// Implementación del constructor de la clase Butterfly
Butterfly::Butterfly(PlayState* playState, const Rectangle& rect, Texture* texture, 
	const Vector2D<>& speed, const float timeSinceDirectionChange, 
	const int animationFrame, const bool dead, std::mt19937_64& generator)
	: MobileObject(playState, rect, texture, speed)
	, timeSinceDirectionChange(timeSinceDirectionChange)
	, animationFrame(animationFrame)
	, dead(dead)
	, generator(generator)
{
	if (timeSinceDirectionChange == INITIAL_DIRECTION_CHANGE_TIME) randomizeDirection();
}

// Implementación del método hit de la clase Butterfly
bool Butterfly::hit(const Rectangle& obj) {

	// La mariposa muere y su cadáver pasa a caer a velocidad constante
	if (!dead && SceneObject::hit(obj)) {
		if (PlayState* state = SceneObject::getState()) {
			state->decreasePoints();
		}
		dead = true;
		MobileObject::setSpeed(Vector2D<>(ZERO_SPEED, FALL_SPEED));
	}

	// Devolvemos falso para que así la flecha no incremente el número de puntos
	return false;
}

// Implementación del método render de la clase Butterfly
void Butterfly::render() const {
	if (SceneObject::getTexture() != nullptr) {
		SceneObject::getTexture()->renderFrame(SceneObject::getRect().to_sdl(), FLIGHT_ROW, animationFrame);
	}
}

// Implementación del método update de la clase Butterfly
bool Butterfly::update(const float delta) {

	// El cadáver cae hasta salir por el borde inferior de la ventana
	if (dead) {
		SceneObject::moveRect(MobileObject::getSpeed() * delta);
		return SceneObject::getRect().getTopLeftCorner().getY() < Game::WINDOW_HEIGHT;
	}

	// Cada cierto tiempo, la mariposa viva cambia de dirección al azar
	timeSinceDirectionChange += delta;
	if (timeSinceDirectionChange > DIRECTION_CHANGE_TIME) {
		randomizeDirection();
		timeSinceDirectionChange = INITIAL_DIRECTION_CHANGE_TIME;
	}

	// Se mueve, rebota si intenta salirse de la ventana y avanza su animación
	SceneObject::moveRect(MobileObject::getSpeed() * delta);
	bounceOffBorders();
	animationFrame = (animationFrame + NEXT_ANIMATION_FRAME) % FLIGHT_FRAMES;
	return true;
}

// Implementación del método saveObject de la clase Butterfly
void Butterfly::saveObject(std::ostream& savedFile) const {

    // Escribimos una f minúscula para indicar que se trata de una mariposa
    savedFile << "f ";

    // Llamamos al método saveObject de MobileObject
    MobileObject::saveObject(savedFile);

    // Añadimos los atributos propios de la mariposa
    savedFile << std::format("{} {} {}", timeSinceDirectionChange, 
		animationFrame, dead ? DEAD_FLAG : NOT_DEAD_FLAG) << "\n";
}

// Implementación del método loadObject de la clase Butterfly
void Butterfly::loadObject(std::istream& savedGameFile, const int lineNumber) {

	// Leemos los datos del MobileObject
	MobileObject::loadObject(savedGameFile, lineNumber);

	// Leemos los datos propios de la mariposa
    float directionChangeTimer;
	int animationFrame, deadFlag;

	// Comprobamos que los datos propios de la mariposa estén en el formato correcto
	if (!(savedGameFile >> directionChangeTimer >> animationFrame >> deadFlag) ||
		directionChangeTimer < MIN_DIRECTION_CHANGE_TIME
		|| animationFrame < INITIAL_ANIMATION_FRAME || animationFrame >= FLIGHT_FRAMES
		|| (deadFlag != NOT_DEAD_FLAG && deadFlag != DEAD_FLAG)) {
		throw FileFormatError("saved.txt", lineNumber, "Formato inválido de la mariposa.");
	}
	
	// Modificamos los datos propios de la mariposa
    timeSinceDirectionChange = directionChangeTimer;
	this->animationFrame = animationFrame;
	dead = (deadFlag == DEAD_FLAG);
}

// Implementación del método randomizeDirection de la clase Butterfly
void Butterfly::randomizeDirection() {

	// Sorteamos un ángulo y lo convertimos en velocidad con el módulo fijo
	const float angle = std::uniform_real_distribution<float>(MIN_DIRECTION_ANGLE, TWO_PI)(generator);
	MobileObject::setSpeed(Vector2D<>(FLIGHT_SPEED * std::cos(angle), FLIGHT_SPEED * std::sin(angle)));
}

// Implementación del método bounceOffBorders de la clase Butterfly
void Butterfly::bounceOffBorders() {
	const Point2D<> corner = SceneObject::getRect().getTopLeftCorner();
	float speedX = MobileObject::getSpeed().getX();
	float speedY = MobileObject::getSpeed().getY();

	// Solo invertimos la componente que apunta hacia fuera de la ventana
	if ((corner.getX() < MIN_BORDER_POSITION && speedX < ZERO_SPEED) ||
		(corner.getX() + SceneObject::getRect().getWidth() > Game::WINDOW_WIDTH &&
			speedX > ZERO_SPEED))
		speedX = -speedX;

	if ((corner.getY() < MIN_BORDER_POSITION && speedY < ZERO_SPEED) ||
		(corner.getY() + SceneObject::getRect().getHeight() > Game::WINDOW_HEIGHT &&
			speedY > ZERO_SPEED))
		speedY = -speedY;

	MobileObject::setSpeed(Vector2D<>(speedX, speedY));
}