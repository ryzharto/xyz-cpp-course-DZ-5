#pragma once

const std::string RESOURCES_PATH = "Resources/"; // Указываем путь к ресурсам

const int SCREEN_WIDHT = 800; // Ширина окна
const int SCREEN_HEIGHT = 600; // Высота окна

/*
Параметры игрока
*/
const float INITIAL_SPEED = 100.f; // Начальная скорость игрока, кол-во пикселей в секунду
const float PLAYER_SIZE = 20.f; // Размер игрока
const float ACCELERATION = 10.f; // Ускорение игрока

/*
Параметры яблок
*/
const int NUM_APPLES = 20; // Кол-во яблок на экране
const int EXTENDED_NUM_APPLES = 50; // Яблок для режима с увеличенным количеством
const float APPLE_SIZE = 20.f; // Размер яблока

/*
Параметры камней (obstacles)
*/
const int NUM_OBSTACLES = 20; // Кол-во препятствий (камней) на экране
const float OBSTACLE_SIZE = 20.f; // Размер препятствия

/*
Режимы игры через битовые маски
*/
enum GameModes
{
	MODE_DEFAULT = 1 << 1, // 0001, стандартный режим, 20 яблок
	MODE_50_APPLES = 1 << 2, // 0010, 50 яблок
	MODE_RANDOM_APPLES = 1 << 3, // 0100, случайное число яблок
	MODE_INFINITE_APPLES = 1 << 4, // 1000,, с бесконечным числом яблок
	MODE_WITH_ACCELERATION = 1 << 5, // 0001 0000, с ускорением
	MODE_NO_ACCELERATION = 1 << 6 // 0010 0000, без ускорения
};



