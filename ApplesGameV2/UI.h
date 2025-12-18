#pragma once
#include <SFML/Graphics.hpp>

namespace Ryzharto_ApplesGame
{
	struct UIState
	{
		bool ShowGameOverText = false; // Переменная для отображения надписи GameOver, по-умолчанию скрыта
		bool ShowGameFinishedText = false;

		bool isDefault = false;
		bool isModeInfiniteApples = false;
		bool isModeWithAcceleration = false;
		bool isModeNoAcceleration = false;

		sf::Text scoreText; // Инициализируем текстовый элемент для счета
		sf::Text gameOverText; // GameOver текст
		sf::Text gameFinishedText; // You Win текст
		sf::Text inputHintText; // Подсказка по управлению

		sf::Text ModeDefault;
		sf::Text Mode50Apples;
		sf::Text ModeRandomApples;
		sf::Text ModeInfiniteApples;
		sf::Text ModeWithAcceleration;
		sf::Text ModeNoAcceleration;

		sf::Text gameModeChangeHintText; // Подсказка по выбору режима игры

		sf::Text leaderboardHeaderText; // Переменная для заголовка таблицы рекордов
		sf::Text leadertable; // Непосредственно таблица рекордов
		sf::Text leaderboardBottomText; // Переменная для "подвала" таблицы рекордов
	};

	// Функция инициализации UI (наэкранный текст)
	void InitGameUI(UIState& uiState, const sf::Font& font);

	// Функция обновления UI
	void UpdateGameUI(UIState& uiState, const struct Game& gameState, float timeDelta);

	// Функция отрисовки обновленных данных
	void DrawGameUI(UIState& uiState, sf::RenderWindow& window);

	// Функция инициализации UI для главного меню
	void InitMainMenu(UIState& uiState, const sf::Font& font);

	// Функция обновления главного меню (проверка включенных режимов)
	void UpdateMainMenu(UIState& uiState, const struct Game& gameState);

	// Функция отрисовки главного меню
	void DrawMainMenu(UIState& uiState, sf::RenderWindow& window);
}