#pragma once
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Math.h"

namespace Ryzharto_ApplesGame
{
	// Структура препятстсвия
	struct Obstacle
	{
		// Obstacle data
		Position2D position;
		sf::RectangleShape shape; // Задаем форму нашим препятствиям - квадрат
		sf::Sprite sprite; // Заменяем внешний вид препятствий с прямоугольника на спрайт с текстурой
	};

	struct Game; // Ссылка на структуру Game для доступа к ее данным

	// Функция инициализации препятствия
	void InitObstacles(Obstacle& obstacle, const Game& game);
}
