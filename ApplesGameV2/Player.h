#pragma once
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Math.h"

namespace Ryzharto_ApplesGame
{
	// Перечисление возможных направлений движения игрока
	enum class PlayerDirection
	{
		Right = 0,
		Up,
		Left,
		Down
	};

	// Player data
	struct Player
	{
		Position2D position; // Объявляем положение игрока
		float speed = 0.f; // Задаем начальную скорость игроку, при старте стоим неподвижно
		PlayerDirection direction = PlayerDirection::Right; // Задаем начальное направление игрока
		//sf::RectangleShape shape; // Задаем форму игроку - квадрат
		sf::Sprite sprite; // Заменяем внешний вид игрока с прямоугольника на спрайт с текстурой
	};

	// Функция инициализации игрока
	void InitPlayer(Player& player, const struct Game& game);

	// Функция обновления положения игрока в зависимости от направления
	void UpdatePlayer(Player& player, float timeDelta);

	// Функция проверки столкновений с краями экна
	bool HasPlayerCollisionWithScreenBorder(const Player& player);

	/*
	// Функция проверки столкновений с яблоками
	bool HasPlayerCollisionWithApple(const Player& player, const struct Apple& apple);

	// Функция проверки столкновений с препятствиями
	bool HasPlayerCollisionWithObstacle(const Player& player, const struct Obstacle& obstacle);
	*/

	// Функция отрисовки игрока
	void DrawPlayer(Player& player, sf::RenderWindow& window);
}
