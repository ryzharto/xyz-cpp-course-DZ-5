#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameSettings.h"
#include "Player.h"
#include "Apples.h"
#include "Obstacles.h"
#include "UI.h"
#include "UIRecords.h"
#include <vector>

namespace Ryzharto_ApplesGame
{
	/* Game initializing */

// Основные сущности и ресурсы игры
	struct Game
	{
		Player player;
		//Apple apples[NUM_APPLES];
		std::vector<Apple> apples;
		Obstacle obstacles[NUM_OBSTACLES];

		UIState uiState;

		UIRecords uiRecords;

		uint8_t gameMode = 0; // Переменная для переключения режимов игры с помощью битовых масок

		// Global game data
		int numEatenApples = 0; // Кол-во съеденных яблок
		int CURRENT_NUM_APPLES = 0; 
		bool isGameOver = false; // Введем переменную для фиксации статуса игры
		bool isGameFinished = false; // Состояние игры при победе - все яблоки собраны
		bool isGamePaused = false; // Cостояние паузы
		bool isInMainMenu = false; // Состояние "в главном меню" (выбор режима)
		bool isInLeadertable = false; 
		float GameOverCooldown = 5.f; // Время паузы перед стартом новой игры после проигрыша
		float GameOverCooldownTimeLeft = 0.f; // Время до конца паузы

		sf::RectangleShape background; // Фон, используемый в состоянии GameOver (заливка красным), GameFinished (заливка зеленым)

		// Resources
		sf::Texture playerTexture;
		sf::Texture obstacleTexture;
		sf::Texture appleTexture;
		sf::Texture backgroundTexture;
		sf::Sprite backgroundSprite;

		sf::Font font;

		// Sounds
		sf::SoundBuffer eatAppleBuffer;
		sf::SoundBuffer gameOverBuffer;
		sf::SoundBuffer gameFinishedBuffer;
		sf::Sound soundPlayer;
	};

	// Функция выбора режима игры
	void ChangeGameMode(Game& game);

	// Функция обработки ввода с клавиатуры
	void HandleInput(Game& game);

	// Функция инициализации состояния игры
	void InitGame(Game& game);

	// Функция обновления состояния игры
	void UpdatePlayingState(Game& game, float deltaTime);

	// Функция перезапуска игры
	void RestartGame(Game& game);

	// Функция инициализации состояния GameOver
	void InitGameOverState(Game& game);

	// Функция инициализации состояния Win
	void InitGameFinishedState(Game& game);

	// Функция обновления состояния GameOver
	void UpdateGameOverState(Game& game, float deltaTime);

	/* Draw updated game states */
	void DrawGame(Game& game, sf::RenderWindow& window);

	void DeinitializeGame(Game& game);
}

