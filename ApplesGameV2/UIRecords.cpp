#include "UIRecords.h"
#include "Game.h"

namespace Ryzharto_ApplesGame
{
	// Добавляем вектор по структуре с данными об очках игроков
	std::vector<Record>
		leaderboard = {
		{"Shurik", 19},
		{"Byvaliy", 12},
		{"Balbes", 6},
		{"Trus", 6},
		{"Player", 0},
	};

	// Функция инициализации Таблицы рекордов
	void InitLeaderboard(UIRecords& uiRecords, const sf::Font& font)
	{
		// Заголовок таблицы рекордов
		uiRecords.leaderboardHeaderText.setFont(font);
		uiRecords.leaderboardHeaderText.setCharacterSize(24); // Задаем размер шрифта
		uiRecords.leaderboardHeaderText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiRecords.leaderboardHeaderText.setString("==== LEADERBOARD ====");
		sf::FloatRect leaderboardTextBounds = uiRecords.leaderboardHeaderText.getLocalBounds();
		uiRecords.leaderboardHeaderText.setOrigin(leaderboardTextBounds.width / 2, leaderboardTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiRecords.leaderboardHeaderText.setPosition(SCREEN_WIDHT / 2.f, SCREEN_HEIGHT / 2.f + 60); // Задаем положение на экране (по центру)

		// Элементы таблицы
		uiRecords.leadertable.setFont(font);
		uiRecords.leadertable.setCharacterSize(24);
		uiRecords.leadertable.setFillColor(sf::Color::Yellow);

		// "Подвал" таблицы рекордов
		uiRecords.leaderboardBottomText.setFont(font);
		uiRecords.leaderboardBottomText.setCharacterSize(24); // Задаем размер шрифта
		uiRecords.leaderboardBottomText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiRecords.leaderboardBottomText.setString("====================");
		sf::FloatRect leaderboardBottomTextBounds = uiRecords.leaderboardBottomText.getLocalBounds();
		uiRecords.leaderboardBottomText.setOrigin(leaderboardBottomTextBounds.width / 2, leaderboardBottomTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiRecords.leaderboardBottomText.setPosition(SCREEN_WIDHT / 2.f, uiRecords.leaderboardHeaderText.getPosition().y + 208.f); // Задаем положение на экране (по центру)		
	}

	// Функция обновления Таблицы рекордов
	void UpdateLeaderboard(UIRecords& uiRecords, const struct Game& gameState)
	{
		for (auto& rec : leaderboard)
		{
			if (rec.name == "Player")
			{
				rec.score = gameState.numEatenApples;
			}
		}

		// Сортировка результатов
		SortLeaderboard(leaderboard);
	}

	// Функция сортировки Таблицы рекордов
	void SortLeaderboard(std::vector<Record>& records)
	{
		// Стабильная сортировка (если будут игроки с равным счетом, то их позиции останутся в том порядке, в котором они попали в вектор)
		std::stable_sort(records.begin(), records.end(), [](const Record& a, const Record& b)
			{
				return a.score > b.score;
			});
	}

	// Функция отрисовки Таблицы рекордов
	void DrawLeaderboard(UIRecords& uiRecords, sf::RenderWindow& window)
	{
		window.draw(uiRecords.leaderboardHeaderText);

		float ypos = uiRecords.leaderboardHeaderText.getPosition().y + 36.f; // Задаем начальную координату по Y для списка игроков относительно заголовка
		int i = 1; // Начальный индекс для нумерации в таблице
		for (const auto& rec : leaderboard)
		{
			uiRecords.leadertable.setPosition(SCREEN_WIDHT / 2.f, ypos);
			sf::FloatRect leadertableBounds = uiRecords.leadertable.getLocalBounds();
			uiRecords.leadertable.setOrigin(leadertableBounds.width / 2, leadertableBounds.height / 2); // Расположить текст по центру его "поля"
			uiRecords.leadertable.setString(std::to_string(i) + ". " + rec.name + " - " + std::to_string(rec.score));
			window.draw(uiRecords.leadertable);

			ypos += 36.f; // Смещение по Y для следующего элемента
			++i;
		}

		window.draw(uiRecords.leaderboardBottomText);
	}

}