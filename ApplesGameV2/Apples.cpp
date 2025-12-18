#include "Apples.h"
#include "Game.h"

namespace Ryzharto_ApplesGame
{
	// Функция инициализации яблока
	void InitApples(Apple& apple, const Game& game)
	{
		apple.position = GetRandomPositionOnScreen(SCREEN_WIDHT, SCREEN_HEIGHT); // случайная координата

		//appleShape[i].setSize(sf::Vector2f(APPLE_SIZE, APPLE_SIZE)); // Присваиваем размер яблока по X и Y, X=Y -> квадрат
		//apple.shape.setRadius(APPLE_SIZE / 2); // Задаем размер яблока круглой формы
		//apple.shape.setFillColor(sf::Color::Green); // Задаем цвет яблок
		//apple.shape.setOrigin(APPLE_SIZE / 2.f, APPLE_SIZE / 2.f); // Задаем относительный центр (половина ширины, половина высоты спрайта -> центр). Точка, вокруг которой проиходит вращение спрайта
		//apple.shape.setPosition(apple.position.x, apple.position.y); // Начальные координаты яблока

		// Init apple sprite
		apple.sprite.setTexture(game.appleTexture);
		SetSpriteSize(apple.sprite, APPLE_SIZE, APPLE_SIZE);
		SetSpriteRelativeOrigin(apple.sprite, 0.5f, 0.5f);
		apple.sprite.setPosition(apple.position.x, apple.position.y);
	}
}