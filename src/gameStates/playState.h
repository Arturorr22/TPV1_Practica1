#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include "gameState.h"

#include <SDL3/SDL.h>
#include <fstream>
#include <list>
#include <random>
// #include <string>

class Texture;
class Game;
class Rectangle;
class Bow;
class SceneObject;
class InfoBar;

class PlayState: public GameState {

    // Atributos públicos de PlayState
    public:

        // Constructor y destructor
        PlayState(Game* game, Texture* bowTexture, Texture* arrowsTexture, 
            Texture* digitsTexture, Texture* butterfliesTexture, Texture* balloonsTexture,
            Texture* rewardsTexture);

        // Sobreescritura del método update
        void update(const float delta) override;

        // Ejecuta el bucle principal del juego
        void run();

        // Crea una flecha. Es público para que Bow pueda llamarlo
        void createArrow(const Rectangle& bowRect);

        // Comprueba si hay algún objeto colocado en ese rectángulo
        bool checkCollision(const Rectangle& rect);

        // Aumenta los puntos del jugador según los puntos por globo explotado
        void increasePoints(const int balloons);

        // Disminuye el número de mariposas y, si es posible, el número de puntos
        void decreasePoints();

        // Guardan y cargan partidas
        void saveGame(const std::string &fileName);
        void loadSavedGame(const std::string& fileName);

        // Método que indica que debe cargarse el siguiente nivel
        void setLoadNextLevelPending();

        // Método que crea una recompensa
        void createReward(const Rectangle& rect);

        // Método para aumentar el número de flechas del arco
        void increaseArrows();

    // Atributos privados de PlayState
    private:

        // Rutas y título
        // static constexpr const char* WINDOW_TITLE = "Bow & Arrow 3.0";
        // static constexpr const char* IMAGE_ROOT = "../assets/images/";
        static constexpr const char* LEVEL_ROOT = "../assets/levels/";
        // static constexpr Uint32 WINDOW_FLAGS = 0;
        // static constexpr int LEVEL_NUMBER_OFFSET = 1;
        static constexpr int INITIAL_PLAYER_POINTS = 0;
        static constexpr int BALLOON_BONUS_DIVISOR = 2;
        static constexpr int FIRST_LEVEL_LINE = 0;
        static constexpr int FIRST_SAVED_OBJECT_LINE = 1;
        static constexpr int NO_MAX_VALUE = 0;
        static constexpr int INITIAL_LEVEL_NUMBER = 1;
        static constexpr int LEVEL_NUMBER_OFFSET = 1;
        static constexpr int MIN_REWARD_RANDOM_VALUE = 0;
        static constexpr int MAX_REWARD_RANDOM_VALUE = 2;
        static constexpr int REWARD_RANDOM_TRIGGER = 1;
        static constexpr int REWARD_POSITION_DIVISOR = 4;
        static constexpr int FIRST_SAVED_METADATA_LINE = 0;
        static constexpr int MIN_SAVED_LEVEL = 1;
        static constexpr int MIN_SAVED_POINTS = 0;
        static constexpr int MIN_SAVED_BUTTERFLIES = 0;

        // static constexpr int SINGLE_FRAME_COUNT = 1;
        // static constexpr int BALLOON_TEXTURE_ROWS = 7;
        // static constexpr int BALLOON_TEXTURE_COLUMNS = 6;
        // static constexpr int BOW_TEXTURE_COLUMNS = 2;
        // static constexpr int DIGITS_TEXTURE_COLUMNS = 10;
        // static constexpr int BUTTERFLY_TEXTURE_ROWS = 4;
        // static constexpr int BUTTERFLY_TEXTURE_COLUMNS = 10;

        // Valores por defecto usados al cargar niveles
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

        // Mariposas
        static constexpr float BUTTERFLY_WIDTH_DIV = 10.0f;

        // Métodos usados para la carga de niveles
        std::ifstream getLevelFile(const std::string& FileName);
        float readValue(std::ifstream& file, const std::string& name, int line,
            int minValue, int maxValue = NO_MAX_VALUE);

        // Método que inicializa un nivel en base a los datos leidos 
        void initGame(const int arrows);

        // Liberación de recursos
        // void clearSceneObjects();
        void freeResources() override;

        // Método que reinicia los temporizadores de los globos
        void resetBalloonTimer();

        // Método que actualiza la barra de información
        void refreshInfoBar();

        void addObject(SceneObject* obj);
        void createBow(const int arrows);
        void createBalloon();
        void createButterflies();
        void update();
        void handleEvent(const SDL_Event& event) override;

        // Método que permite cargar un nivel
        void loadGame(std::ifstream file, const std::string& fileName);
        void loadNextLevel();

        // Variables del juego
        int baldelay; // Tiempo entre la generación de un globo y el siguiente
        int balPoints; // Puntos al explotar un globo
        float balSpeed; // Velocidad de los globos
        int goal; // Méta de puntos para pasar al siguiente nivel
        int numButterflies; // Número de mariposas en el nivel
        int playerPoints; // Puntos del jugador
        
        // Nivel a cargar
        int levelToLoad; 

        // Guardado de niveles
        // int savedLevel;
        // int savedPoints;
        // int savedButterflies;

        // Recursos y objetos de la escena
        Bow* bow = nullptr;
        std::list<SceneObject*> sceneObjects;
        SceneObject* lastArrow = nullptr;
        InfoBar* infoBar = nullptr;

        // Generador y temporizadores
        std::mt19937_64 generator;
        uint64_t LastBalloonTime;
        uint64_t nextBalloon;

        // Texturas de los objetos
        Texture* bowTexture;
        Texture* arrowsTexture;
        Texture* digitsTexture;
        Texture* butterfliesTexture;
        Texture* balloonsTexture;
        Texture* rewardsTexture;

        // Variable para cargar un nivel despues de una recompensa
        bool mustLoadNextLevel;
};

#endif