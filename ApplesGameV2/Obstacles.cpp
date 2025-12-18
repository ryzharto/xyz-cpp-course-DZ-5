#include "Obstacles.h"
#include "Game.h"

namespace Ryzharto_ApplesGame
{
	// Функция инициализации препятствия
	void InitObstacles(Obstacle& obstacle, const Game& game)
	{
		// Генерируем случайную локацию для каждого препятствия
		obstacle.position = GetRandomPositionOnScreen(SCREEN_WIDHT, SCREEN_HEIGHT); // случайная координата

		// float obstacleSizeX[i] = rand() % 50; // Случайный размер по X
		// float obstacleSizeY[i] = rand() % 20; // Случайный размер по Y

		//obstacle.shape.setSize(sf::Vector2f(OBSTACLE_SIZE, OBSTACLE_SIZE)); // Присваиваем размер камням по X и Y, X=Y -> квадрат
		//obstacleShape[i].setSize(sf::Vector2f(obstacleSizeX, obstacleSizeY)); // Присваиваем случайные размеры камням по X и Y, в пределах 20-50 пикселей
		//obstacle.shape.setFillColor(sf::Color::White); // Задаем цвет препятствий - белый
		//obstacle.shape.setOrigin(OBSTACLE_SIZE / 2.f, OBSTACLE_SIZE / 2.f); // Задаем относительный центр (для квадрата)
		//obstacle.shape.setPosition(obstacle.position.x, obstacle.position.y); // Начальные координаты препятствия

		// Init obstacle sprite
		obstacle.sprite.setTexture(game.obstacleTexture);
		SetSpriteSize(obstacle.sprite, OBSTACLE_SIZE, OBSTACLE_SIZE);
		SetSpriteRelativeOrigin(obstacle.sprite, 0.5f, 0.5f);
		obstacle.sprite.setPosition(obstacle.position.x, obstacle.position.y);
	}
}