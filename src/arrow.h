#ifndef ARROW_H
#define ARROW_H

#include "mobileObject.h"

// Clase que representa una flecha en el juego. Es un objeto móvil de la escena
// (game, rect, texture y speed los guardan sus clases base)
class Arrow : public MobileObject {
	public:

		static constexpr float HORIZONTAL_SPEED = 0.0f;
		static constexpr int NO_BALLOONS = 0;

		// Constructor de la clase Arrow
		Arrow(PlayState* playState, const Rectangle& rect, Texture* texture, const Vector2D<>& speed, 
			const int balloons);

		// Renderiza la flecha en la pantalla
		void render() const override;

		// Mueve la flecha, comprueba si su punta alcanza algo y devuelve true si sigue
		// activa, false si ha salido de la pantalla. La velocidad es en píxeles/milisegundo
		bool update(const float delta) override;

		// Una flecha no es un objetivo: nunca recibe impactos (ni de sí misma)
		bool hit(const Rectangle& obj) override;

		// Sobreescritura del método saveObject heredado de la clase SceneObject
        void saveObject(std::ostream& savedFile) const override;

        // Método loadObject para cargar una flecha en base a los datos guardados
        void loadObject(std::istream& savedGameFile, const int lineNumber) override;

	private:

		// Proporciones del rectángulo de la punta respecto al rectángulo de la flecha
		static constexpr float TIP_X_FACTOR = 2.0f / 3.0f;
		static constexpr float TIP_Y_FACTOR = 1.0f / 3.0f;
		static constexpr float TIP_WIDTH_FACTOR = 1.0f / 4.0f;
		static constexpr float TIP_HEIGHT_FACTOR = 1.0f / 2.0f;
		static constexpr int MIN_BALLOON_COUNT = 0;
		static constexpr float MIN_SPEED = 0.0f;

		// Calcula el rectángulo de la punta a partir de la posición actual de la flecha
		Rectangle getArrowHeadRect() const;

		// Conteo de globos explotados
		int balloons;
};

#endif // ARROW_H
