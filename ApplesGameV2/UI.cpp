#include "UI.h"
#include "Game.h"
#include <string>

namespace Ryzharto_ApplesGame
{
	// Функция инициализации UI (наэкранный текст)
	void InitGameUI(UIState& uiState, const sf::Font& font)
	{
		// Инициализируем текстовый элемент для счета
		uiState.scoreText.setFont(font);
		uiState.scoreText.setCharacterSize(24); // Задаем размер шрифта
		uiState.scoreText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.scoreText.setPosition(10.f, 10.f); // Задаем положение на экране
		
		// Инициализируем параметры подсказки
		uiState.inputHintText.setFont(font);
		uiState.inputHintText.setCharacterSize(24);
		uiState.inputHintText.setFillColor(sf::Color::White);
		uiState.inputHintText.setString("Use arrow keys to move, Space to restart, ESC to exit");
		sf::FloatRect inputHintTextBounds = uiState.inputHintText.getLocalBounds();
		uiState.inputHintText.setPosition(SCREEN_WIDHT - 580.f, 10.f);

		// GameOver текст
		uiState.gameOverText.setFont(font);
		uiState.gameOverText.setCharacterSize(48); // Задаем размер шрифта
		uiState.gameOverText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.gameOverText.setString("Game Over");
		sf::FloatRect gameOverTextBounds = uiState.gameOverText.getLocalBounds();
		uiState.gameOverText.setOrigin(gameOverTextBounds.width / 2, gameOverTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiState.gameOverText.setPosition(SCREEN_WIDHT / 2.f, SCREEN_HEIGHT / 2.f); // Задаем положение на экране (по центру)

		// You Win текст
		uiState.gameFinishedText.setFont(font);
		uiState.gameFinishedText.setCharacterSize(48); // Задаем размер шрифта
		uiState.gameFinishedText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.gameFinishedText.setString("You win!");
		sf::FloatRect gameFinishedTextBounds = uiState.gameFinishedText.getLocalBounds();
		uiState.gameFinishedText.setOrigin(gameFinishedTextBounds.width / 2, gameFinishedTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiState.gameFinishedText.setPosition(SCREEN_WIDHT / 2.f, SCREEN_HEIGHT / 2.f); // Задаем положение на экране (по центру)
	}

	// Функция обновления UI
	void UpdateGameUI(UIState& uiState, const struct Game& gameState, float timeDelta)
	{
		uiState.scoreText.setString("Apples eaten: " + std::to_string(gameState.numEatenApples)); // Текст сообщения
		uiState.ShowGameOverText = gameState.isGameOver;
		uiState.ShowGameFinishedText = gameState.isGameFinished;
	}

	// Функция отрисовки обновленных данных
	void DrawGameUI(UIState& uiState, sf::RenderWindow& window)
	{
		window.draw(uiState.scoreText);

		window.draw(uiState.inputHintText);

		if (uiState.ShowGameOverText)
		{
			window.draw(uiState.gameOverText);
		}

		if (uiState.ShowGameFinishedText)
		{
			window.draw(uiState.gameFinishedText);
		}
	}

	// Функция инициализации UI для главного меню
	void InitMainMenu(UIState& uiState, const sf::Font& font)
	{
		uiState.ModeDefault.setFont(font);
		uiState.ModeDefault.setCharacterSize(48); // Задаем размер шрифта
		uiState.ModeDefault.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.ModeDefault.setString("1. Default Game Mode");
		uiState.ModeDefault.setOrigin(uiState.ModeDefault.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.ModeDefault.setPosition(SCREEN_WIDHT / 2.f, 75); // Задаем положение на экране

		uiState.Mode50Apples.setFont(font);
		uiState.Mode50Apples.setCharacterSize(48); // Задаем размер шрифта
		uiState.Mode50Apples.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.Mode50Apples.setString("2. 50 Apples Mode");
		uiState.Mode50Apples.setOrigin(uiState.Mode50Apples.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.Mode50Apples.setPosition(SCREEN_WIDHT / 2.f, 150); // Задаем положение на экране

		uiState.ModeRandomApples.setFont(font);
		uiState.ModeRandomApples.setCharacterSize(48); // Задаем размер шрифта
		uiState.ModeRandomApples.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.ModeRandomApples.setString("3. Random Apples Mode");
		uiState.ModeRandomApples.setOrigin(uiState.ModeRandomApples.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.ModeRandomApples.setPosition(SCREEN_WIDHT / 2.f, 225); // Задаем положение на экране

		uiState.ModeInfiniteApples.setFont(font);
		uiState.ModeInfiniteApples.setCharacterSize(48); // Задаем размер шрифта
		uiState.ModeInfiniteApples.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.ModeInfiniteApples.setString("4. Infinite Apples");
		uiState.ModeInfiniteApples.setOrigin(uiState.ModeInfiniteApples.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.ModeInfiniteApples.setPosition(SCREEN_WIDHT / 2.f, 300); // Задаем положение на экране

		uiState.ModeWithAcceleration.setFont(font);
		uiState.ModeWithAcceleration.setCharacterSize(48); // Задаем размер шрифта
		uiState.ModeWithAcceleration.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.ModeWithAcceleration.setString("5. With Acceleration");
		uiState.ModeWithAcceleration.setOrigin(uiState.ModeWithAcceleration.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.ModeWithAcceleration.setPosition(SCREEN_WIDHT / 2.f, 375); // Задаем положение на экране

		uiState.ModeNoAcceleration.setFont(font);
		uiState.ModeNoAcceleration.setCharacterSize(48); // Задаем размер шрифта
		uiState.ModeNoAcceleration.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiState.ModeNoAcceleration.setString("6. No Acceleration");
		uiState.ModeNoAcceleration.setOrigin(uiState.ModeNoAcceleration.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.ModeNoAcceleration.setPosition(SCREEN_WIDHT / 2.f, 450); // Задаем положение на экране

		uiState.gameModeChangeHintText.setFont(font);
		uiState.gameModeChangeHintText.setCharacterSize(24); // Задаем размер шрифта
		uiState.gameModeChangeHintText.setFillColor(sf::Color::White); // Задаем цвет
		uiState.gameModeChangeHintText.setString("Switch Game Mode using 1-6 keys, then press SPACE to start");
		uiState.gameModeChangeHintText.setOrigin(uiState.gameModeChangeHintText.getLocalBounds().width / 2, 0); // Расположить текст по центру его "поля"
		uiState.gameModeChangeHintText.setPosition(SCREEN_WIDHT / 2.f, 550); // Задаем положение на экране
	}

	// Функция обновления главного меню (проверка включенных режимов, меняем цвета)
	void UpdateMainMenu(UIState& uiState, const struct Game& gameState)
	{
		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_DEFAULT))
		{
			uiState.ModeDefault.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.ModeDefault.setFillColor(sf::Color::Yellow); // Задаем цвет
		}

		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_50_APPLES))
		{
			uiState.Mode50Apples.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.Mode50Apples.setFillColor(sf::Color::Yellow); // Задаем цвет
		}

		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_RANDOM_APPLES))
		{
			uiState.ModeRandomApples.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.ModeRandomApples.setFillColor(sf::Color::Yellow); // Задаем цвет
		}

		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_INFINITE_APPLES))
		{
			uiState.ModeInfiniteApples.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.ModeInfiniteApples.setFillColor(sf::Color::Yellow); // Задаем цвет
		}

		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_WITH_ACCELERATION))
		{
			uiState.ModeWithAcceleration.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.ModeWithAcceleration.setFillColor(sf::Color::Yellow); // Задаем цвет
		}

		if (gameState.gameMode & static_cast<uint8_t>(GameModes::MODE_NO_ACCELERATION))
		{
			uiState.ModeNoAcceleration.setFillColor(sf::Color::Green); // Задаем цвет
		}
		else
		{
			uiState.ModeNoAcceleration.setFillColor(sf::Color::Yellow); // Задаем цвет
		}
	}

	// Функция отрисовки главного меню
	void DrawMainMenu(UIState& uiState, sf::RenderWindow& window)
	{
		window.draw(uiState.ModeDefault);
		window.draw(uiState.Mode50Apples);
		window.draw(uiState.ModeRandomApples);
		window.draw(uiState.ModeInfiniteApples);
		window.draw(uiState.ModeWithAcceleration);
		window.draw(uiState.ModeNoAcceleration);
		window.draw(uiState.gameModeChangeHintText);
	}
}