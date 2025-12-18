#include "Player.h"
#include "Game.h"
#include "Apples.h"

namespace Ryzharto_ApplesGame
{
	// Инициализация игрока
	void InitPlayer(Player& player, const Game& game)
	{
		player.position = { SCREEN_WIDHT / 2.f , SCREEN_HEIGHT / 2.f };
		//float playerX = SCREEN_WIDHT / 2.f; // Начальное положение по X (центр окрана)
		//float playerY = SCREEN_HEIGHT / 2.f; // Начальное положение по Y
		player.speed = INITIAL_SPEED; // Присваиваем начальную скорость игроку
		player.direction = PlayerDirection::Right; // Назначаем начальное направление движения

		//player.shape.setSize(sf::Vector2f(PLAYER_SIZE, PLAYER_SIZE)); // Присваиваем размер игрока по X и Y, X=Y -> квадрат
		//player.shape.setFillColor(sf::Color::Red); // Задаем цвет игрока
		//player.shape.setOrigin(PLAYER_SIZE / 2.f, PLAYER_SIZE / 2.f); // Задаем относительный центр (половина ширины, половина высоты спрайта -> центр). Точка, вокруг которой проиходит вращение спрайта
		//player.shape.setPosition(player.position.x, player.position.y); // Начальные координаты игрока

		// Init player sprite
		player.sprite.setTexture(game.playerTexture);
		SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
		SetSpriteRelativeOrigin(player.sprite, 0.5f, 0.5f);
	}

	// Функция обновления положения игрока в зависимости от направления
	void UpdatePlayer(Player& player, float deltaTime)
	{
		// Обновляем положение игрока
		switch (player.direction)
		{
		case PlayerDirection::Right:
		{
			player.position.x += player.speed * deltaTime;
			player.sprite.setRotation(0);
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			//game.player.sprite.setScale(1, 1); 
			break;
		}
		case PlayerDirection::Up:
		{
			player.position.y -= player.speed * deltaTime;
			player.sprite.setRotation(-90);
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			break;
		}
		case PlayerDirection::Down:
		{
			player.position.x -= player.speed * deltaTime;
			player.sprite.setRotation(0);
			SetSpriteSize(player.sprite, -PLAYER_SIZE, PLAYER_SIZE); // Используем отрицательные значения масштаба для инвертирования спрайта
			break;
		}
		case PlayerDirection::Left:
		{
			player.position.y += player.speed * deltaTime;
			player.sprite.setRotation(90);
			SetSpriteSize(player.sprite, PLAYER_SIZE, -PLAYER_SIZE); // Используем отрицательные значения масштаба для инвертирования спрайта
			break;
		}
		}
	}

	// Функция проверки столкновений с краями экна
	bool HasPlayerCollisionWithScreenBorder(const Player& player)
	{
		return(player.position.x - PLAYER_SIZE / 2.f < 0.f || player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDHT ||
			player.position.y - PLAYER_SIZE / 2.f < 0.f || player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT);
	}

	/*
	// Функция проверки столкновений с яблоками
	bool HasPlayerCollisionWithApple(const Player& player, const Apple& apple)
	{
		return 0;
	}

	// Функция проверки столкновений с препятствиями
	bool HasPlayerCollisionWithObstacle(const Player& player, const Obstacle& obstacle)
	{
		return 0;
	}
	*/

	void DrawPlayer(Player& player, sf::RenderWindow& window)
	{
		player.sprite.setPosition(player.position.x, player.position.y); // Обновляем положение игрока
		//window.draw(game.player.shape); // Отрисуем игрока
		window.draw(player.sprite); // Отрисуем спрайт игрока
	}
}

