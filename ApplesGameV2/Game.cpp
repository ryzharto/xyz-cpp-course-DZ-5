#include "Game.h"
#include <cassert>

namespace Ryzharto_ApplesGame
{
	// Функция выбора режимов игры
	void ChangeGameMode(Game& game)
	{
		// Запускаем ГПСЧ для получения случайного количества яблок
		int seed = (int)time(nullptr); // Задаем seed при помощи текущего времени
		srand(seed);
		int RANDOM_NUM_APPLES = rand() % 50; // Ограничим случайное число яблок 50-ю

		if (game.isInMainMenu)
		{
			// Обработка ввода, выбор режимов игры (один включаем, противоречащий - выключаем
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_DEFAULT); // Включаем стандартный режим с конечными яблоками
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_50_APPLES); // Выключаем режим с 50 яблоками
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_RANDOM_APPLES); // Выключаем режим со случайными кол-вом яблок
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_INFINITE_APPLES); // Выключаем режим с бесконечными яблоками

				game.apples.resize(NUM_APPLES); // 20 яблок
				game.CURRENT_NUM_APPLES = NUM_APPLES;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_50_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_DEFAULT);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_RANDOM_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_INFINITE_APPLES);

				game.apples.resize(EXTENDED_NUM_APPLES); // 50 яблок
				game.CURRENT_NUM_APPLES = EXTENDED_NUM_APPLES;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_RANDOM_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_DEFAULT);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_50_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_INFINITE_APPLES);

				game.apples.resize(RANDOM_NUM_APPLES); // случайное число яблок
				game.CURRENT_NUM_APPLES = RANDOM_NUM_APPLES;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_INFINITE_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_DEFAULT);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_50_APPLES);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_RANDOM_APPLES);

				game.apples.resize(RANDOM_NUM_APPLES); // случайное число яблок
				game.CURRENT_NUM_APPLES = RANDOM_NUM_APPLES;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_WITH_ACCELERATION);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_NO_ACCELERATION);
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num6))
			{
				game.gameMode |= static_cast<uint8_t>(GameModes::MODE_NO_ACCELERATION);
				game.gameMode &= ~static_cast<uint8_t>(GameModes::MODE_WITH_ACCELERATION);
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && game.gameMode & static_cast<uint8_t>(GameModes::MODE_DEFAULT | GameModes::MODE_50_APPLES | GameModes::MODE_RANDOM_APPLES))
			{
				game.isInMainMenu = false;
				sf::sleep(sf::milliseconds(16)); // Небольшая задержка, чтобы избежать "дребезга" пробела
				RestartGame(game);
			}

			UpdateMainMenu(game.uiState, game); // Запускаем обновление изменений нашего Главного меню (отображение выбора)
		}
	}

	// Функция обработки ввода с клавиатуры, вызываем каждый кадр из GameLoop
	void HandleInput(Game& game)
	{

		// Обработка ввода
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			game.player.direction = PlayerDirection::Right;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			game.player.direction = PlayerDirection::Up;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			game.player.direction = PlayerDirection::Down;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			game.player.direction = PlayerDirection::Left;
		}
	}

	// Функция 
	void InitGame(Game& game)
	{
		game.isInMainMenu = true; // Запускаем главное меню (выбор режимов)

		// Текстуры
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "Pacman.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "Apple.png"));
		assert(game.obstacleTexture.loadFromFile(RESOURCES_PATH + "Rock.png"));
		assert(game.backgroundTexture.loadFromFile(RESOURCES_PATH + "grass_3.jpg"));

		// Шрифт
		assert(game.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));
		
		// Звуки
		game.eatAppleBuffer.loadFromFile(RESOURCES_PATH + "AppleEat.wav"); // Звук, проигрываемый при съедении яблока
		game.gameOverBuffer.loadFromFile(RESOURCES_PATH + "Death.wav"); // Звук, проигрываемый при проигрыше (GameOver)
		game.gameFinishedBuffer.loadFromFile(RESOURCES_PATH + "tada-fanfare.wav"); // Звук, проигрываемый при выигрыше
		game.soundPlayer.setVolume(80.f);

		// Фон
		game.background.setSize(sf::Vector2f(SCREEN_WIDHT, SCREEN_HEIGHT));
		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);

		// Фоновая текстура
		game.backgroundSprite.setTexture(game.backgroundTexture);
		SetSpriteSize(game.backgroundSprite, 800.f, 600.f);
		SetSpriteRelativeOrigin(game.backgroundSprite, 0.5f, 0.5f);
		game.backgroundSprite.setPosition(SCREEN_WIDHT / 2.f, SCREEN_HEIGHT / 2.f);

		InitMainMenu(game.uiState, game.font); // Инициализируем главное меню
		InitLeaderboard(game.uiRecords, game.font); // Инициализируем Таблицу рекордов
		InitGameUI(game.uiState, game.font); // Инициализируем игровой UI
	}

	/* Функция обновления состояния Playing */
	void UpdatePlayingState(Game& game, float deltaTime)
	{
		if (game.isInMainMenu)
		{
			ChangeGameMode(game);
		}
		else if (game.isInLeadertable)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
			{
				RestartGame(game);
			}
		}
		else if (!game.isGameOver && !game.isGameFinished) // Пока игра не в состоянии GameOver или GameFinished, выполняем всю логику
		{
			// Обновляем положение игрока в зависимости от направления
			UpdatePlayer(game.player, deltaTime);

			// Проверка столкновения с краями окна
			if (HasPlayerCollisionWithScreenBorder(game.player))
			{
				// Установить игру в состояние GameOver
				InitGameOverState(game);
			}

			// Проверка коллизии с препятствиями
			for (int i = 0; i < NUM_OBSTACLES; ++i)
			{
				if (IsRectanglesCollide(game.player.position, { PLAYER_SIZE , PLAYER_SIZE }, game.obstacles[i].position, { OBSTACLE_SIZE, OBSTACLE_SIZE }))
				{
					// Установить игру в состояние GameOver
					InitGameOverState(game);
				}
			}

			// Проверка коллизии с яблоками
			for (int i = 0; i < game.apples.size(); ++i)
			{
				if (IsCircleCollide(game.player.position, PLAYER_SIZE / 2, game.apples[i].position, APPLE_SIZE / 2))
				{
					++game.numEatenApples; // Инкрементируем кол-во съеденных

					// Если режим игры стандартный, или режим с 50 яблоками, либо со случайным кол-вом, то съедаем (уничтожаем) яблоко
					if (game.gameMode & static_cast<uint8_t>(GameModes::MODE_DEFAULT | GameModes::MODE_50_APPLES | GameModes::MODE_RANDOM_APPLES))
					{
						if (game.gameMode & static_cast<uint8_t>(GameModes::MODE_WITH_ACCELERATION)) // Проверяем выключен ли режим на ускорение
						{
							game.player.speed += ACCELERATION; // Увелические скорости игрока с каждым съеденным яблоком
						}

						// Уничтожаем яблоко
						game.apples.erase(game.apples.begin() + i);
					}
					else
					{
						// Перемещаем съеденное яблоко в новое случайное место
						game.apples[i].position = GetRandomPositionOnScreen(SCREEN_WIDHT, SCREEN_HEIGHT); // случайная координата
						game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y); // Задаем новую координату
					}

					// Проверяем количество съеденых яблок с их общим количеством
					if (game.numEatenApples == game.CURRENT_NUM_APPLES)
					{
						game.isGameFinished = true;
						InitGameFinishedState(game);
					}
					else
					{
						game.soundPlayer.setBuffer(game.eatAppleBuffer);
						game.soundPlayer.play();
					}
				}
			}

			UpdateGameUI(game.uiState, game, deltaTime);
		}
		else // Ставим игру на паузу при проигрыше (столкновение с краями экрана, столкновение с препятствием) - автоматический перезапуск игры по истечении Cooldown
		{
			UpdateGameOverState(game, deltaTime);
		}
	}

	// Функция перезапуска игры
	void RestartGame(Game& game)
	{
		// Инициализируем игрока
		InitPlayer(game.player, game);

		game.apples.resize(game.CURRENT_NUM_APPLES); // Заного заполняем массив яблок

		// Инициализируем яблоки
		for (int i = 0; i < game.apples.size(); ++i)
		{
			InitApples(game.apples[i], game);
		}

		// Инициализируем препятствия
		for (int i = 0; i < NUM_OBSTACLES; ++i)
		{
			InitObstacles(game.obstacles[i], game);
		}

		game.numEatenApples = 0; // Кол-во съеденных яблок

		// Реализация перезапуска игры при проигрыше или выигрыше
		game.isGameOver = false;
		game.isGameFinished = false;
		game.isInLeadertable = false;
		game.GameOverCooldown = 3.f; // Время паузы перед стартом новой игры после проигрыша
		game.GameOverCooldownTimeLeft = 0.f; // Время до конца паузы
	}

	// Функция инициализации состояния GameOver
	void InitGameOverState(Game& game)
	{
		game.isGameOver = true;
		game.GameOverCooldownTimeLeft = game.GameOverCooldown;
		game.soundPlayer.setBuffer(game.gameOverBuffer);
		game.soundPlayer.play();
		game.uiState.ShowGameOverText = true;
	}

	void InitGameFinishedState(Game& game)
	{
		game.isGameFinished = true;
		game.GameOverCooldownTimeLeft = game.GameOverCooldown;
		game.soundPlayer.setBuffer(game.gameFinishedBuffer);
		game.soundPlayer.play();
		game.uiState.ShowGameFinishedText = true;
	}

	// Функция обновления состояния GameOver
	void UpdateGameOverState(Game& game, float deltaTime)
	{
		// Ставим игру на паузу при проигрыше (столкновение с краями экрана, столкновение с препятствием)
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			RestartGame(game);
		}

		game.GameOverCooldownTimeLeft -= deltaTime; // Уменьшаем паузу каждый кадр

		if (game.GameOverCooldownTimeLeft <= 0.f) // Когда пауза истечет, перезапускаем игру
		{
			game.isGameOver = false;
			game.isInLeadertable = true;
			UpdateLeaderboard(game);
		}
	}

	// Отрисовать обновленные данные 
	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		// Если мы в состоянии "Главное меню"
		if (game.isInMainMenu) 
		{
			DrawMainMenu(game.uiState, window); // Отрисовываем меню
		}
		else if (game.isInLeadertable)
		{
			DrawLeaderboard(game.uiRecords, window); // Выведем таблицу рекордов
		}
		else
		{
			window.draw(game.backgroundSprite);

			if (game.isGameOver) // Если проиграли - меняем цвет фона
			{
				game.background.setFillColor(sf::Color::Red);
				window.draw(game.background);
			}

			if (game.isGameFinished)
			{
				game.background.setFillColor(sf::Color::Green);
				window.draw(game.background);
			}

			for (int i = 0; i < game.apples.size(); ++i) // Обновляем положение всех несъеденных яблок
			{
				window.draw(game.apples[i].sprite); // Отрисовываем яблоки
			}

			for (int i = 0; i < NUM_OBSTACLES; ++i)
			{
				window.draw(game.obstacles[i].sprite);
			}

			DrawPlayer(game.player, window);
			DrawGameUI(game.uiState, window);
		}
	}

	void DeinitializeGame(Game& game)
	{

	}

}

