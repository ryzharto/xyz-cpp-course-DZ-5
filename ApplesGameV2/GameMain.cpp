// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)
// Modified and extended by Ryzharto (ryzharto@yandex.ru)

#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"

using namespace Ryzharto_ApplesGame;

/* Обработка событий */
void HandleWindowEvents(sf::RenderWindow& window)
{
	sf::Event event; // Обработка событий от OS
	while (window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			window.close();
		}
		if ((event.type == sf::Event::KeyPressed) && (event.key.code == sf::Keyboard::Escape)) // Закрытие приложения при нажатии Escape
		{
			window.close();
		}
	}
}

int main()
{
	// Инициализируем ГПСЧ
	int seed = (int)time(nullptr); // Задаем seed при помощи текущего времени
	srand(seed);

	// Инициализация приложения
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDHT, SCREEN_HEIGHT), "Ryzharto's Apples Game. Homework #5. Records Table"); // Создаем окно с заданными размерами и заголовком

	// Game initialization
	Ryzharto_ApplesGame::Game game;

	InitGame(game);
	
	// Инициализируем счетчик времени
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds(); // Сохраняем прошедшее с момента запуска время в переменную

	// Main loop, основной цикл
	while (window.isOpen())
	{
		HandleWindowEvents(window);

		HandleInput(game);

		if (!window.isOpen())
		{
			return 0;
		}

		// Reduce framerate to not spam CPU and GPU
		sf::sleep(sf::milliseconds(16));

		/* Отрисовка игры */

		window.clear(); // Очищаем окно в начале каждого кадра

		// Расчет разницы во времени, отвязываем выполнение логики от скорости ПК
		float currentTime = gameClock.getElapsedTime().asSeconds(); // Текущее время на данный момент
		float deltaTime = currentTime - lastTime; // Разница во времени
		lastTime = currentTime;

		UpdatePlayingState(game, deltaTime); // Вызываем функцию обновления игрового состояния 

		DrawGame(game, window);

		window.display(); // Отображаем обновления в окне 
	}

	// Deinitializing
	DeinitializeGame(game);

	return 0;
}

