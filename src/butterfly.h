#ifndef BUTTERFLY_H
#define BUTTERFLY_H

#include <numbers>
#include <random>

#include "mobileObject.h"

// Mariposa que vuela por la ventana de forma aleatoria. Al ser alcanzada por una
// flecha muere y su cadáver cae hasta salir por el borde inferior
class Butterfly : public MobileObject {
	
	// Atributos privados de Butterfly
	private:

		static constexpr float MIN_DIRECTION_CHANGE_TIME = 0.0f;

	public:

		static constexpr float INITIAL_DIRECTION_CHANGE_TIME = MIN_DIRECTION_CHANGE_TIME;
		static constexpr int INITIAL_ANIMATION_FRAME = 0;

		// Constructor de la clase Butterfly. La dirección inicial es aleatoria
		Butterfly(PlayState* playState, const Rectangle& rect, Texture* texture,
			const Vector2D<>& speed, const float timeSinceDirectionChange,
			const int animationFrame, const bool dead, std::mt19937_64& generator);

		// Método hit de la clase Butterfly: la mariposa viva muere al recibir el impacto
		bool hit(const Rectangle& obj) override;

		// Método render de la clase Butterfly
		void render() const override;

		// Método update de la clase Butterfly
		bool update(const float delta) override;

		// Sobreescritura del método saveObject heredado de la clase SceneObject
		void saveObject(std::ostream& savedFile) const override;

		// Método loadObject para cargar una mariposa en base a los datos guardados
		void loadObject(std::istream& savedGameFile, const int lineNumber) override;

	private:

		// Tiempo (en milisegundos) entre dos cambios aleatorios de dirección
		static constexpr float DIRECTION_CHANGE_TIME = 5000.0f;

		// Módulo de la velocidad de vuelo y velocidad de caída del cadáver (píxeles/ms)
		static constexpr float FLIGHT_SPEED = 0.08f;
		static constexpr float FALL_SPEED = 0.15f;

		// Una vuelta completa en radianes
		static constexpr float TWO_PI = 2.0f * std::numbers::pi_v<float>;
		static constexpr float MIN_DIRECTION_ANGLE = 0.0f;
		static constexpr float ZERO_SPEED = 0.0f;
		static constexpr float MIN_BORDER_POSITION = 0.0f;
		static constexpr int NEXT_ANIMATION_FRAME = 1;
		static constexpr int NOT_DEAD_FLAG = 0;
		static constexpr int DEAD_FLAG = 1;

		// Número de frames de la animación de vuelo (columnas de butterfly.png)
		static constexpr int FLIGHT_FRAMES = 10;
		static constexpr int FLIGHT_ROW = 0;

		// Elige una dirección aleatoria manteniendo el módulo de la velocidad
		void randomizeDirection();

		// Invierte la componente de la velocidad que empuja a la mariposa fuera de
		// la ventana, de modo que se aleje del borde
		void bounceOffBorders();

		// Tiempo (en milisegundos) transcurrido desde el último cambio de dirección
		float timeSinceDirectionChange;

		// Frame actual de la animación de vuelo
		int animationFrame;

		// Indica si la mariposa ha sido alcanzada por una flecha
		bool dead;

		std::mt19937_64& generator;
};

#endif // BUTTERFLY_H
