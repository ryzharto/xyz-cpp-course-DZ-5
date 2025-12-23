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
		sf::Text HeaderText; // Переменная для заголовка таблицы рекордов
		sf::Text leadertable; // Непосредственно таблица рекордов
		sf::Text BottomText; // Переменная для "подвала" таблицы рекордов
		sf::Text HintText; // "Press Space to restart" hint text
		sf::Sprite Background; // Background image for Records table 

		int TextGap = 36; // Gap between leaderboard text lines
	};

	// Функция инициализации Таблицы рекордов
	void InitLeaderboard(UIRecords& uiRecords, const sf::Font& font);

	// Функция обновления Таблицы рекордов
	void UpdateLeaderboard(const struct Game& game);

	// Функция сортировки Таблицы рекордов
	void SortLeaderboard(std::vector<Record>& records);

	// Optimized Bubble sort function
	void BubbleSortOptimized(std::vector<Record>& records);

	// Функция отрисовки Таблицы рекордов
	void DrawLeaderboard(UIRecords& uiRecords, sf::RenderWindow& window);
}