#pragma once

namespace sf
{
	class Sprite;
}

namespace Ryzharto_ApplesGame
{
	// Объявляем структуру для координат
	struct Vector2D
	{
		float x = 0;
		float y = 0;
	};

	// Объявляем синоним для структуры Vector2D
	typedef Vector2D Position2D;

	// Генерация случайной позиции на экране (x,y)
	Position2D GetRandomPositionOnScreen(float screen_Widht, float screen_Height);

	// Проверка коллизии между квадратными объектами
	bool IsRectanglesCollide(Position2D rect1Position, Vector2D rect1Size, Position2D rect2Position, Vector2D rect2Size);

	// Проверка коллизии между круглыми объектами
	bool IsCircleCollide(Position2D circle1Position, float circle1Radius, Position2D circle2Position, float circle2Radius);

	// Функция масштабирования спрайта 
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidht, float desiredHeight);

	// Функция смещения начала координат для спрайта
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY); 
}