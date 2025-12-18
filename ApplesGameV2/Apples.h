#pragma once
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Math.h"

namespace Ryzharto_ApplesGame
{
	// Структура Яблока
	struct Apple
	{
		// Apples data
		Position2D position;
		sf::CircleShape shape; // Задаем форму яблокам - круг
		sf::Sprite sprite; // Заменяем внешний вид яблок с круга на спрайт с текстурой
	};

	struct Game; // Ссылка на структуру Game для доступа к ее данным

	// Функция инициализации яблока
	void InitApples(Apple& apple, const Game& game);
}