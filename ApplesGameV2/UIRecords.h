#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace Ryzharto_ApplesGame
{
	/*
	Структура для таблицы очков игроков
	*/
	struct Record
	{
		std::string name;
		int score;
	};

	struct UIRecords
	{
		sf::Text leaderboardHeaderText; // Переменная для заголовка таблицы рекордов
		sf::Text leadertable; // Непосредственно таблица рекордов
		sf::Text leaderboardBottomText; // Переменная для "подвала" таблицы рекордов

		Game game;
	};

	// Функция инициализации Таблицы рекордов
	void InitLeaderboard(UIRecords& uiRecords, const sf::Font& font);

	// Функция обновления Таблицы рекордов
	void UpdateLeaderboard(UIRecords& uiRecords, const struct Game& gameState);

	// Функция сортировки Таблицы рекордов
	void SortLeaderboard(std::vector<Record>& records);

	// Функция отрисовки Таблицы рекордов
	void DrawLeaderboard(UIRecords& uiRecords, sf::RenderWindow& window);
}