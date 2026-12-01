#ifndef GAME_H
#define GAME_H

#include "gameStateMachine.h"

#include <SDL3/SDL.h>
#include <array>
#include <string>

class Texture;
class PlayState;

// Clase Game que hereda privadamente de GameStateMachine
class Game : private GameStateMachine {

	// Atributos públicos de Game
	public:

		// Struct para el color de fondo del juego
        struct Color {
            int r;
            int g;
            int b;
        };

		enum TextureName {
			BALLOON = 0,
			ARROW,
			BOW,
			DIGITS,
			BUTTERFLY,
			MENU_BACKGROUND,
			NEW_GAME_BUTTON,
			LOAD_GAME_BUTTON,
			QUIT_GAME_BUTTON,
			CONTINUE_GAME_BUTTON,
			SAVE_GAME_BUTTON,
			RETURN_TO_MENU_BUTTON,
			LEVEL,
			POINTS,
			REWARDS,
			NUM_TEXTURES
		};

		// Número de actualizaciones por segundo
		static constexpr int FRAME_RATE = 30;
		// Periodo entre actualizaciones en milisegundos
		static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;

		// Tamaño real de la ventana
		static constexpr int WINDOW_WIDTH = 800;
		static constexpr int WINDOW_HEIGHT = 600;
		static constexpr int WINDOW_CENTER_DIVISOR = 2;
		static constexpr float WINDOW_ORIGIN = 0.0f;
		static constexpr Color DEFAULT_BACKGROUND_COLOR = {135, 135, 10};

		// Constructor y destructor de Game
		Game();
		~Game();

		// Hacemos visibles los métodos de GameStateMachine que manejan la pila
		using GameStateMachine::pushState;
		using GameStateMachine::replaceState;
		using GameStateMachine::popState;

		// Ejecuta el bucle principal del juego
		void run();

		// Método público para establecer el color de fondo desde otros estados
		void setBackgroundColor(const Color newBackgroundColor);

		// Método para nueva partida
		void newGame();

		// Método para salir del juego
		void quitGame();

		// Método para terminar una partida
		void endGame(const int level, const int points);

		// Método para pausar el juego
		void pauseGame(PlayState* playState);

		// Método para continuar después de pausar
		void continueGame();

		// Método para guardar y cargar partida
		void saveGame(PlayState* playState, const std::string& fileName);
		void loadGame(const std::string& fileName);

		// Método para volver al menú principal
		void returnToMenu();

		// Método que devuelve la referencia a window
		SDL_Window* getWindow();

	// Atributos privados de Game
	private:

		// Rutas y título
		static constexpr const char* WINDOW_TITLE = "Bow & Arrow 3.0";
		static constexpr const char* IMAGE_ROOT = "../assets/images/";
		static constexpr Uint8 OPAQUE_ALPHA = 255;
		static constexpr Uint32 WINDOW_FLAGS = 0;

		struct TextureSpec {
			const char* name;
			int nrows;
			int ncols;
		};

		inline static constexpr std::array<TextureSpec, NUM_TEXTURES> TEXTURE_SPECS{{
			{"balloons.png", 7, 6},
			{"arrow.png", 1, 1},
			{"bow.png", 1, 2},
			{"digits.png", 1, 10},
			{"butterfly.png", 4, 10},
			{"menuBackground.png", 1, 1},
			{"nuevaPartida.png", 1, 1},
			{"cargarPartida.png", 1, 1},
			{"salir.png", 1, 1},
			{"continuar.png", 1, 1},
			{"guardarPartida.png", 1, 1},
			{"volverAlMenu.png", 1, 1},
			{"nivel.png", 1, 1},
			{"puntuacion.png", 1, 1},
			{"rewards.png", 10, 8}
		}};

		// Obtiene una textura por su nombre
		Texture* getTexture(TextureName name) const;

		// Liberación de recursos
		void freeResources();

		// Método render de Game (Sobreescritura)
		void render() const override;

		// Ventana, renderer y texturas
		SDL_Window* window = nullptr;
		SDL_Renderer* renderer = nullptr;
		std::array<Texture*, NUM_TEXTURES> textures;

		// Estado de la partida
		bool exit;
		Color backgroundColor;

};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}

/*

#include <fstream>
#include <list>
#include <random>
#include <string>

class Rectangle;
class Bow;
class SceneObject;
class InfoBar;

class Game {
public:

	// Crea una flecha. Es público para que Bow pueda llamarlo
	void createArrow(const Rectangle& bowRect);

	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect);

	// Aumenta los puntos del jugador según los puntos por globo explotado
	void increasePoints(const int balloons);

	// Disminuye el número de mariposas y, si es posible, el número de puntos
	void decreasePoints();

private:

	struct Color {
		int r;
		int g;
		int b;
	};

	// Rutas y título
	static constexpr const char* LEVEL_ROOT = "../assets/levels/";
	static constexpr int LEVEL_NUMBER_OFFSET = 1;
	static constexpr int INITIAL_PLAYER_POINTS = 0;
	static constexpr int BALLOON_BONUS_DIVISOR = 2;
	static constexpr int FIRST_LEVEL_LINE = 0;
	static constexpr int FIRST_SAVED_OBJECT_LINE = 4;
	static constexpr int NO_MAX_VALUE = 0;

	static constexpr int SINGLE_FRAME_COUNT = 1;
	static constexpr int BALLOON_TEXTURE_ROWS = 7;
	static constexpr int BALLOON_TEXTURE_COLUMNS = 6;
	static constexpr int BOW_TEXTURE_COLUMNS = 2;
	static constexpr int DIGITS_TEXTURE_COLUMNS = 10;
	static constexpr int BUTTERFLY_TEXTURE_ROWS = 4;
	static constexpr int BUTTERFLY_TEXTURE_COLUMNS = 10;

	// Valores por defecto usados al cargar niveles
	static constexpr Color DEFAULT_BACKGROUND = {135, 135, 10};
	static constexpr int DEFAULT_ARROWS = 10;
	static constexpr int DEFAULT_BALDELAY = 2000;
	static constexpr int DEFAULT_BALPOINTS = 10;
	static constexpr float DEFAULT_BALSPEED = 0.2f;
	static constexpr int DEFAULT_GOAL = 0;
	static constexpr int DEFAULT_BUTTERFLIES = 5;
	
	// Límites usados al validar los valores de los niveles
	static constexpr int MIN_BACKGROUND = -1;
	static constexpr int MAX_BACKGROUND = 256;
	static constexpr int MIN_ARROWS = 0;
	static constexpr int MIN_BALDELAY = 0;
	static constexpr int MIN_BALPOINTS = -1;
	static constexpr float MIN_BALSPEED = 0.0f;
	static constexpr int MIN_GOAL = -1;
	static constexpr int MIN_BUTTERFLIES = 0;

	// Constantes de renderizado
	static constexpr Uint8 OPAQUE_ALPHA = 255;

	// Proporciones del arco
	static constexpr float BOW_HEIGHT_DIV = 6.3f;
	static constexpr float BOW_WIDTH_DIV = 8.0f;

	// Globos
	static constexpr float MIN_GENERATOR_BALSPEED = 0.75;
	static constexpr float MAX_GENERATOR_BALSPEED = 1.25;
	static constexpr float BALLOON_MIN_X_DIV = 3.0f;
	static constexpr float BALLOON_WIDTH_DIV = 6.25f;
	static constexpr float BALLOON_HEIGHT_DIV = 4.7f;
	static constexpr float BALLOONS_PER_DELAY = 1.0f;

	// Flechas
	static constexpr float ARROW_WIDTH_DIV = 8.0f;
	static constexpr float ARROW_HEIGHT_DIV = 40.0f;
	static constexpr float ARROW_OFFSET_DIV = 13.0f;
	static constexpr float ARROW_SPEED = 0.4f;

	//Butterflies
	static constexpr float BUTTERFLY_WIDTH_DIV = 10.0f;

	// Estado de la partida
	bool exit;
	Color backgroundColor;
	int arrows;
	int baldelay;
	int balPoints;
	float balSpeed;
	int goal;
	int numButterflies;
	int levelToLoad;
	int playerPoints;

	// Guardado de niveles
	int savedLevel;
	int savedPoints;
	int savedButterflies;

	Bow* bow = nullptr;
	std::list<SceneObject*> sceneObjects;
	SceneObject* lastArrow = nullptr;
	InfoBar* infoBar = nullptr;

	// Generador y temporizadores
	std::mt19937_64 generator;
	uint64_t LastBalloonTime;
	uint64_t nextBalloon;

	// Método usado para la carga de niveles
	std::ifstream getLevelFile(const std::string& FileName);
	static float readValue(std::ifstream& file, const std::string& name, int line,
		int minValue, int maxValue = NO_MAX_VALUE);

	// Liberación de recursos
	void clearSceneObjects();
	void freeResources();

	// Método que reinicia los temporizadores de los globos
	void resetBalloonTimer();

	// Método que actualiza la barra de información
	void refreshInfoBar();

	void addObject(SceneObject* obj);
	void createBow();
	void createBalloon();
	void createButterflies();
	void render() const;
	void update();
	void handleEvents();
	void loadGame(std::ifstream file, const std::string& fileName);
	void loadNextLevel();
	
	// Guardan y cargan partidas
	void saveGame();
	void loadSavedGame();
};
*/

#endif // GAME_H