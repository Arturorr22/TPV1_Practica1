#include "playState.h"

#include <string>

#include "../error.h"
#include "../bow.h"
#include "../game.h"
#include "../infoBar.h"
#include "../texture.h"
#include "../butterfly.h"
#include "../arrow.h"
#include "../balloon.h"
#include "../reward.h"

// Implementación del constructor de PlayState 
PlayState::PlayState(Game* game, Texture* bowTexture, Texture* arrowsTexture,
	Texture* digitsTexture, Texture* butterfliesTexture, Texture* balloonsTexture, 
	Texture* rewardsTexture) 
	: GameState(game)
	, bowTexture(bowTexture)
	, arrowsTexture(arrowsTexture)
	, digitsTexture(digitsTexture)
	, butterfliesTexture(butterfliesTexture)
	, balloonsTexture(balloonsTexture)
	, rewardsTexture(rewardsTexture)
	, mustLoadNextLevel(false)
{
	// Leemos el nivel 1 y lo inicializamos
	levelToLoad = INITIAL_LEVEL_NUMBER;
	const std::string levelFileName = std::string(LEVEL_ROOT) + std::to_string(levelToLoad) + ".txt";
	loadGame(getLevelFile(levelFileName), levelFileName);
	++levelToLoad;
}

// Implementación del método initGame de PlayState
void 
PlayState::initGame(const int arrows) {

	// Fijamos los puntos del jugador a 0
	playerPoints = INITIAL_PLAYER_POINTS;

	// Creamos el arco
	createBow(arrows);

	// Creamos la infoBar con sus respectivos datos
	infoBar = new InfoBar(this, arrowsTexture, digitsTexture, bow->getArrows(), playerPoints);
	GameState::addObject(infoBar);

	// Configuramos la semilla del generador para la generación de globos
	generator.seed(std::random_device()());

	// Creamos las mariposas
	createButterflies();

	// Reiniciamos los temporizadores de los globos
	resetBalloonTimer();
}

/*
// #include <fstream>
// #include <iostream>
// #include <limits>
// #include <string>

#include "../error.h"
#include "../texture.h"
// #include "bow.h"
// #include "infoBar.h"
// #include "butterfly.h"
// #include "arrow.h"
// #include "balloon.h"

using namespace std;

struct TextureSpec {
	const char* name;
	int nrows;
	int ncols;
};

// Implementación del constructor de la clase PlayState
PlayState::PlayState(Game* game)
	: GameState(game)
    , exit(false)
{
	constexpr array<TextureSpec, NUM_TEXTURES> textureList {
		TextureSpec{"balloons.png", BALLOON_TEXTURE_ROWS, BALLOON_TEXTURE_COLUMNS},
		{"arrow.png", SINGLE_FRAME_COUNT, SINGLE_FRAME_COUNT},
		{"bow.png", SINGLE_FRAME_COUNT, BOW_TEXTURE_COLUMNS},
		{"digits.png", SINGLE_FRAME_COUNT, DIGITS_TEXTURE_COLUMNS},
		{"butterfly.png", BUTTERFLY_TEXTURE_ROWS, BUTTERFLY_TEXTURE_COLUMNS},
	};

	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError("SDL_Init");

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_FLAGS,
		&window, &renderer))
		throw SDLError("SDL_CreateWindowAndRenderer");

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;
		
		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
		
        //---------------------------------------------------------------------------------------------------------------------------------------//
	}
	catch (...) {
		
		// Liberamos todos los recursos
		freeResources();
		
		// Relanzamos la excepción
		throw;
	}
	
	// Fijamos los puntos del jugador a 0
	playerPoints = INITIAL_PLAYER_POINTS;

	// Creamos el arco
	createBow();

	// Creamos la infoBar con sus respectivos datos
	infoBar = new InfoBar(this, textures[ARROW], textures[DIGITS], bow->getArrows(), playerPoints);

	// Configuramos la semilla del generador para la generación de globos
	generator.seed(std::random_device()());

	// Creamos las mariposas
	createButterflies();

	// Reiniciamos los temporizadores de los globos
	resetBalloonTimer();
}

// Implementación del destructor de la clase PlayState
PlayState::~PlayState() {
	freeResources();
}

// ---------------------------------------------------------------------------
// Métodos públicos
// ---------------------------------------------------------------------------

// Implementación del método run de la clase PlayState
void
PlayState::run() {
	while (!exit) {

		// Calculamos frameStart y despues frameEnd
		int frameStart = SDL_GetTicks();

		// Manejamos los posibles eventos
		handleEvents();

		// Actualizamos el estado de todos los objetos del juego
		update();

		// Renderizamos todos los objetos del juego
		render();

		// Usamos frameEnd y frameStart para lograr que el juego se ciña a
		// FRAME_PERIOD, que se corresponde con el tiempo entre frames
		int frameEnd = SDL_GetTicks();
		if (frameEnd - frameStart < FRAME_PERIOD) {
			SDL_Delay(FRAME_PERIOD - (frameEnd - frameStart));
		}
	}
}
*/

// Implementación del método createArrow de la clase PlayState
void
PlayState::createArrow(const Rectangle& bowRect) {

	// Creamos una flecha y la añadimos a la lista de objetos de la escena
	// Antes de incorporarla a la lista, hacemos que el puntero lastArrow apunte a ella
	lastArrow = new Arrow(this, Rectangle({Game::WINDOW_ORIGIN,
		bowRect.getTopLeftCorner().getY() + (float)(Game::WINDOW_HEIGHT / ARROW_OFFSET_DIV) },
		Game::WINDOW_WIDTH / ARROW_WIDTH_DIV, Game::WINDOW_HEIGHT / ARROW_HEIGHT_DIV),
		arrowsTexture, Vector2D(ARROW_SPEED, Arrow::HORIZONTAL_SPEED), Arrow::NO_BALLOONS);
	addObject(lastArrow);

	// Actualizamos el valor del número de flechas que maneja infoBar
	infoBar->updateArrows(bow->getArrows());
}

// Implementación del método checkCollision de la clase PlayState
bool
PlayState::checkCollision(const Rectangle& rect) {

	// Recorremos todos los objetos de la escena comprobando si se dan colisiones
	auto it = sceneObjects.begin();
	while (it != sceneObjects.end() && !(*it)->hit(rect)) {
		++it;
	}
	return it != sceneObjects.end();
}

// Implementación del método increasePoints de la clase PlayState
void
PlayState::increasePoints(const int balloons) {

	// Aumentamos el número de puntos del jugador y actualizamos el valor almacenado
	// en infoBar
	playerPoints += balPoints + (balPoints / BALLOON_BONUS_DIVISOR) * balloons;
	infoBar->updatePlayerPoints(playerPoints);
}

// Implementación del método decreasePoints de la clase PlayState
void 
PlayState::decreasePoints() {

	--numButterflies;

	// Comprueba si se pueden restar puntos, y en ese caso los resta y actualiza el valor
	// almacenado en infoBar
	if (playerPoints >= balPoints) {
		playerPoints -= balPoints;
		infoBar->updatePlayerPoints(playerPoints);
	}
	
}

// Implementación del método createReward de PlayState
void
PlayState::createReward(const Rectangle& rect) {
	if (std::uniform_int_distribution<int>(MIN_REWARD_RANDOM_VALUE,
		MAX_REWARD_RANDOM_VALUE)(generator) == REWARD_RANDOM_TRIGGER) {
		Rectangle rewardRect({rect.getTopLeftCorner().getX() +
			rect.getWidth() / REWARD_POSITION_DIVISOR,
			rect.getTopLeftCorner().getY() + rect.getHeight()}, rewardsTexture->getFrameWidth(), 
			rewardsTexture->getFrameHeight());
		addObject(new Reward(this, rewardRect, rewardsTexture, 
			std::uniform_int_distribution<int>(MIN_REWARD_RANDOM_VALUE,
				MAX_REWARD_RANDOM_VALUE)(generator)));
	}
}

// Implementación del método increaseArrows de PlayState
void 
PlayState::increaseArrows() {
	bow->increaseArrows();
	refreshInfoBar();
}

// Implementación del método setLoadNextLevelPending
void
PlayState::setLoadNextLevelPending() {
	mustLoadNextLevel = true;
}

/*

// ---------------------------------------------------------------------------
// Métodos privados
// ---------------------------------------------------------------------------

*/
// Método que devuelve el archivo "level.txt" si existe
// En caso de que no existe, lanza una excepción
std::ifstream PlayState::getLevelFile(const std::string& fileName) {
	std::ifstream levelFile(fileName);
	if (!levelFile.is_open())
		throw FileNotFoundError(fileName);
	return levelFile;
}

// Lee un número del archivo y comprueba que no sea menor o igual que minValue
// o mayor o igual que maxValue, siempre y cuando se haya introducido un valor para
// este último argumento
// Si no es válido, lanza una excepción con el nombre de la palabra clave
float PlayState::readValue(std::ifstream& file, const std::string& name, const int line,
	const int minValue, const int maxValue) {
	float value;
	if (!(file >> value) || value <= minValue ||
		(maxValue != NO_MAX_VALUE && value >= maxValue))
		throw FileFormatError(name, line, "Valor incorrecto.");
	return value;
}

/*
// Método que destruye todos los objetos de la escena
void
PlayState::clearSceneObjects() {
	auto it = sceneObjects.begin();
	while (it != sceneObjects.end()) {
		delete *it;
		it = sceneObjects.erase(it);
	}
}
*/

// Libera los recursos reservados
void
PlayState::freeResources()
{

	// Vaciamos la lista
	auto it = sceneObjects.begin();
	while (it != sceneObjects.end()) {
		it = sceneObjects.erase(it);
	}

	// Destruimos todos los objetos de la escena
	GameState::freeResources();

}

// Método que reinicia los temporizadores de los globos
void 
PlayState::resetBalloonTimer() {

	// Recalculamos el valor hasta el siguiente globo
	nextBalloon = std::exponential_distribution<double>(BALLOONS_PER_DELAY / baldelay)(generator);

	// Actualizamos el valor de LastBalloonTime
	LastBalloonTime = SDL_GetTicks();
}

// Implementación del método refreshInfoBar
void
PlayState::refreshInfoBar() {
	infoBar->updateArrows(bow->getArrows());
	infoBar->updatePlayerPoints(playerPoints);
}

// Implementación del método addObject de la clase PlayState
void
PlayState::addObject(SceneObject* obj) {
	if (obj != nullptr) {
		sceneObjects.push_back(obj);
		GameState::addObject(obj); // Lo añadimos también a la lista de GameObjects
	}
}

// Crea el arco y lo añade a la lista de objetos de la escena
void
PlayState::createBow(const int arrows) {
	bow = new Bow(this, Rectangle({Game::WINDOW_ORIGIN,
		(float)(Game::WINDOW_HEIGHT / Game::WINDOW_CENTER_DIVISOR -
			Game::WINDOW_HEIGHT / BOW_HEIGHT_DIV) },
		Game::WINDOW_WIDTH / BOW_WIDTH_DIV, Game::WINDOW_HEIGHT / BOW_HEIGHT_DIV), bowTexture, arrows, false);
	addObject(bow);
	addEventListener(bow);
}

// Implementación del método createBalloon de la clase PlayState
void
PlayState::createBalloon() {

	// Calculamos, de manera pseudoaleatoria, la posición del borde inferior
	// en la que aparecerá el globo y su color
	int color = std::uniform_int_distribution<int>(Balloon::FIRST_COLOR_INDEX,
		Balloon::MAX_COLOR_INDEX)(generator);
	float speedY = balSpeed * std::uniform_real_distribution<float>(MIN_GENERATOR_BALSPEED, 
		MAX_GENERATOR_BALSPEED)(generator);
	float posX = std::uniform_real_distribution<float>(Game::WINDOW_WIDTH / BALLOON_MIN_X_DIV,
		Game::WINDOW_WIDTH - Game::WINDOW_WIDTH / BALLOON_WIDTH_DIV)(generator);

	// Creamos el globo y lo añadimos a las listas de objetos de la escena y del estado
	addObject(new Balloon(this, Rectangle({posX, Game::WINDOW_HEIGHT},
		Game::WINDOW_WIDTH / BALLOON_WIDTH_DIV, Game::WINDOW_HEIGHT / BALLOON_HEIGHT_DIV),
		balloonsTexture, Vector2D<>(Balloon::ZERO_SPEED, -speedY), color, false,
		Balloon::FIRST_ANIMATION_FRAME));

	resetBalloonTimer();
}

// Implementación del método createButterflies de la clase PlayState
void
PlayState::createButterflies() {

	// Calculamos el tamaño, igual para todas: el alto sale de la proporción del frame
	float width = Game::WINDOW_WIDTH / BUTTERFLY_WIDTH_DIV;
	float height = width / butterfliesTexture->getAspectRatio();

	for (int i = 0; i < numButterflies; ++i) {

		// Posición aleatoria con la mariposa completa dentro de la ventana
		float posX = std::uniform_real_distribution<float>(Game::WINDOW_ORIGIN,
			Game::WINDOW_WIDTH - width)(generator);
		float posY = std::uniform_real_distribution<float>(Game::WINDOW_ORIGIN,
			Game::WINDOW_HEIGHT - height)(generator);

		// La dirección inicial la elige la propia mariposa
		addObject(new Butterfly(this, Rectangle({posX, posY}, width, height),
			butterfliesTexture, Vector2D(), Butterfly::INITIAL_DIRECTION_CHANGE_TIME,
			Butterfly::INITIAL_ANIMATION_FRAME, false, generator));
	}
}
		
// Implementación del método update de la clase PlayState
void
PlayState::update(const float delta) {

	// Actualizamos todos los objetos de la escena borrando aquellos cuyo update indique
	// su eliminación
	auto it = sceneObjects.begin();
	while (it != sceneObjects.end()) {
		if ((*it)->update(delta)) ++it;
		else {

			// Comprobamos si se trata de la última flecha de la que disponía el
			// jugador
			if (bow->getArrows() == Bow::NO_ARROWS && *it == lastArrow) {
				
				// Fin de juego
				game->endGame(levelToLoad - LEVEL_NUMBER_OFFSET, playerPoints);
			}

			// Borramos el objeto de la lista
			GameState::removeObject(*it);
			delete *it;
			it = sceneObjects.erase(it);
		}
	}

	// Comprobamos si ya ha pasado suficiente tiempo desde la generación del último globo
	if (SDL_GetTicks() - LastBalloonTime > nextBalloon) createBalloon();

	// Si el jugador acaba con todas las mariposas, pierde
	if (numButterflies == MIN_BUTTERFLIES) {
		
		// Fin de juego
		game->endGame(levelToLoad - LEVEL_NUMBER_OFFSET, playerPoints);

	}

	// Si el jugador supera la meta, cargamos el siguiente nivel
	if ((goal != DEFAULT_GOAL && playerPoints >= goal) || mustLoadNextLevel) {
		mustLoadNextLevel = false;
		loadNextLevel();
	} 
}

// Implementación del método handleEvent de la clase PlayState
void
PlayState::handleEvent(const SDL_Event& event) {

	// Comprobamos si se ha pulsado la tecla ESC
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
		game->pauseGame(this);
	} 

	GameState::handleEvent(event);
	/*
	// Quit y las combinaciones CTRL + S y CTRL + O se manejan directamente
	// El resto se delega al arco
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;
		else if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
			if (event.type == SDL_EVENT_KEY_DOWN && (event.key.mod & SDL_KMOD_CTRL)) {
				if (event.key.key == SDLK_S) saveGame();
				else if (event.key.key == SDLK_O) loadSavedGame();
			}
			else { 
				bow->handleEvent(event); 
			}
		}
	}
	*/
}

// Implementación del método LoadGame de PlayState
void
PlayState::loadGame(std::ifstream file, const std::string& fileName)
{
	// Asignamos unos valores por defecto a los atributos de PlayState por si el archivo
	// no los modifica
	Game::Color backgroundColor = Game::DEFAULT_BACKGROUND_COLOR;
	int arrows = DEFAULT_ARROWS;
	baldelay = DEFAULT_BALDELAY;
	balPoints = DEFAULT_BALPOINTS;
	balSpeed = DEFAULT_BALSPEED;
	goal = DEFAULT_GOAL;
	numButterflies = DEFAULT_BUTTERFLIES;

	// Leemos el archivo y modificamos los atributos de PlayState
	std::string keyword;
	int lineNumber = FIRST_LEVEL_LINE;
	while (file >> keyword) {

		// Leemos la primera palabra de cada línea e intentamos almacenar el valor
		// escrito después
		if (keyword == "bgcolor") {
			backgroundColor.r = readValue(file, fileName, lineNumber, MIN_BACKGROUND, MAX_BACKGROUND);
			backgroundColor.g = readValue(file, fileName, lineNumber, MIN_BACKGROUND, MAX_BACKGROUND);
			backgroundColor.b = readValue(file, fileName, lineNumber, MIN_BACKGROUND, MAX_BACKGROUND);
		}
		else if (keyword == "arrows") arrows = readValue(file, fileName, lineNumber, MIN_ARROWS);
		else if (keyword == "baldelay") baldelay = readValue(file, fileName, lineNumber, MIN_BALDELAY);
		else if (keyword == "balpoints") balPoints = readValue(file, fileName, lineNumber, MIN_BALPOINTS);
		else if (keyword == "balspeed") balSpeed = readValue(file, fileName, lineNumber, MIN_BALSPEED);
		else if (keyword == "goal") goal = readValue(file, fileName, lineNumber, MIN_GOAL);
		else if (keyword == "butterflies") numButterflies = readValue(file, fileName, lineNumber, MIN_BUTTERFLIES);
		else file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		++lineNumber;
	}

	// Cambiamos el color de fondo 
	game->setBackgroundColor(backgroundColor);

	// Inicializamos el nivel en base a los datos leidos
	initGame(arrows);

	// Cerramos el archivo
	file.close();
}

// Implementación del método loadNextLevel de la clase PlayState
void
PlayState::loadNextLevel()
{
	const std::string levelFileName = std::string(LEVEL_ROOT) + std::to_string(levelToLoad) + ".txt";
	
	// Intentamos cargar el archivo del nivel a cargar
	// Si al hacerlo, no se encuentra el archivo, declaramos victorioso al jugador
	try {

		// Borramos todos los objetos de la escena antes de pasar al siguiente nivel
		freeResources();
		bow = nullptr;
		lastArrow = nullptr;

		// Cargamos la partida en base al siguiente nivel
		loadGame(getLevelFile(levelFileName), levelFileName);
	
		// Actualizamos la infoBar
		refreshInfoBar();
		
		++levelToLoad;
	}
	catch (FileNotFoundError) {
		
		// Fin del juego
		game->endGame(levelToLoad - LEVEL_NUMBER_OFFSET, playerPoints);

	}
}

// Implementación del método saveGame de la clase PlayState
void
PlayState::saveGame(const std::string& fileName) {

	// Creamos el archivo de guardado
	std::ofstream savedFile(fileName + ".txt");

	if (!savedFile.is_open()) {
		throw GameError("No se pudo abrir el archivo: " + fileName);
	}

	// Guardamos el nivel, los puntos del jugador y las mariposas
	savedFile << (levelToLoad - LEVEL_NUMBER_OFFSET) << " " << playerPoints << " " <<
		numButterflies << "\n";

	// Guardamos cada objeto en el archivo
	for (auto it = sceneObjects.begin(); it != sceneObjects.end(); ++it)
		(*it)->saveObject(savedFile);
		
	// Cerramos el archivo de escritura
	savedFile.close();
}

// Implementación del método loadSavedGame de la clase PlayState
void
PlayState::loadSavedGame(const std::string& fileName) {

	std::ifstream savedFile(fileName);
	if (!savedFile.is_open()) throw FileNotFoundError("saved.txt");

	if (!(savedFile >> levelToLoad) || levelToLoad < MIN_SAVED_LEVEL) {
		throw FileFormatError("saved.txt", FIRST_SAVED_METADATA_LINE, "Formato erroneo del nivel");
	}

	// Leemos los datos del nivel en el que el jugador se encontraba cuando guardo
	const std::string levelFileName = std::string(LEVEL_ROOT) + std::to_string(levelToLoad) + ".txt";
	loadGame(getLevelFile(levelFileName), levelFileName);
	++levelToLoad;

	// Actualizamos los datos en base a la carga de la partida
	if (!(savedFile >> playerPoints >> numButterflies) || playerPoints < MIN_SAVED_POINTS ||
		numButterflies <= MIN_SAVED_BUTTERFLIES) {
		throw FileFormatError("saved.txt", FIRST_SAVED_METADATA_LINE,
			"Formato erroneo de los puntos del jugador y de las mariposas");
	};

	// Eliminamos todos los objetos de la escena
	freeResources();
	bow = nullptr;
	lastArrow = nullptr;
	infoBar = nullptr;

	// Leemos todos los objetos
	// Primero crearemos un objeto de dicha clase, para posteriormente modificarlo con los datos leidos
	char c;
	int lineNumber = FIRST_SAVED_OBJECT_LINE;
	SceneObject* obj;
	while (savedFile >> c) {
		if (c == 'B') {
			if (bow != nullptr) throw FileFormatError("saved.txt", lineNumber, "Existencia de dos arcos.");
			obj = bow = new Bow(this, Rectangle(), bowTexture, Bow::NO_ARROWS, false);
		}
		else if (c == 'b') obj = new Balloon(this, Rectangle(), balloonsTexture,
			Vector2D(), Balloon::FIRST_COLOR_INDEX, false, Balloon::FIRST_ANIMATION_FRAME);
		else if (c == 'A') obj = lastArrow = new Arrow(this, Rectangle(), arrowsTexture,
			Vector2D(), Arrow::NO_BALLOONS);
		else if (c == 'f') obj = new Butterfly(this, Rectangle(), butterfliesTexture,
			Vector2D(), Butterfly::INITIAL_DIRECTION_CHANGE_TIME,
			Butterfly::INITIAL_ANIMATION_FRAME, false, generator);
		else if (c == 'R') obj = new Reward(this, Rectangle(), rewardsTexture, Reward::LEVEL_REWARD);
		else throw FileFormatError("saved.txt", lineNumber, "Incoherencia en formato.");
		obj->loadObject(savedFile, lineNumber);
		addObject(obj);
		++lineNumber;
	}

	// Si no se ha leido ningun arco, lo notificamos
	if (bow == nullptr) throw FileFormatError("saved.txt", lineNumber, "Arco no encontrado.");

	// Recreamos la barra de informacion, eliminada junto con el nivel temporal
	addEventListener(bow);
	infoBar = new InfoBar(this, arrowsTexture, digitsTexture, bow->getArrows(), playerPoints);
	GameState::addObject(infoBar);

	// Actualizamos la barra de información
	refreshInfoBar();
	
	// Reiniciamos los temporizadores de los globos
	resetBalloonTimer();

	savedFile.close();
}