#include "UIRecords.h"
#include "Game.h"
#include <vector>

namespace Ryzharto_ApplesGame
{
	// Добавляем вектор по структуре с данными об очках игроков
	std::vector<Record>
		leaderboard = {
		{"Nina", 19},
		{"Shurik", 16},
		{"Tov_Saakhov", 14},
		{"Byvaliy", 12},
		{"Balbes", 6},
		{"Trus", 6},
		{"Player", 0},
	};

	// Функция инициализации Таблицы рекордов
	void InitLeaderboard(UIRecords& uiRecords, const sf::Font& font)
	{
		// Заголовок таблицы рекордов
		uiRecords.HeaderText.setFont(font);
		uiRecords.HeaderText.setCharacterSize(24); // Задаем размер шрифта
		uiRecords.HeaderText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiRecords.HeaderText.setString("==== LEADERBOARD ====");
		sf::FloatRect leaderboardTextBounds = uiRecords.HeaderText.getLocalBounds();
		uiRecords.HeaderText.setOrigin(leaderboardTextBounds.width / 2, leaderboardTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiRecords.HeaderText.setPosition(SCREEN_WIDHT / 2.f, 125.f); // Задаем положение на экране (по центру)

		// Элементы таблицы
		uiRecords.leadertable.setFont(font);
		uiRecords.leadertable.setCharacterSize(24);
		uiRecords.leadertable.setFillColor(sf::Color::Yellow);

		// "Подвал" таблицы рекордов
		uiRecords.BottomText.setFont(font);
		uiRecords.BottomText.setCharacterSize(24); // Задаем размер шрифта
		uiRecords.BottomText.setFillColor(sf::Color::Yellow); // Задаем цвет
		uiRecords.BottomText.setString("====================");
		sf::FloatRect leaderboardBottomTextBounds = uiRecords.BottomText.getLocalBounds();
		uiRecords.BottomText.setOrigin(leaderboardBottomTextBounds.width / 2, leaderboardBottomTextBounds.height / 2); // Расположить текст по центру его "поля"
		uiRecords.BottomText.setPosition(SCREEN_WIDHT / 2.f, uiRecords.HeaderText.getPosition().y + uiRecords.TextGap * (leaderboard.size() + 1)); // Задаем положение на экране (по центру)

		// Hint text 
		uiRecords.HintText.setFont(font);
		uiRecords.HintText.setCharacterSize(24); // Font size
		uiRecords.HintText.setFillColor(sf::Color::Yellow); // Font color
		uiRecords.HintText.setString("Press SPACE to restart"); // Text message
		sf::FloatRect HintTextBounds = uiRecords.HintText.getLocalBounds(); 
		uiRecords.HintText.setOrigin(HintTextBounds.width / 2, HintTextBounds.height / 2);
		uiRecords.HintText.setPosition(SCREEN_WIDHT / 2.f, uiRecords.BottomText.getPosition().y + uiRecords.TextGap); // Set text position depending on Bottom text position.y
	}

	// Функция обновления Таблицы рекордов
	void UpdateLeaderboard(const struct Game& game)
	{
		int num_Apples = game.CURRENT_NUM_APPLES; // Local variable for calculate other players scores

		// Get current session max apples count and divide it for every player position in leaderboard
		for (int i = 0; i < leaderboard.size(); ++i)
		{
			leaderboard[i].score = num_Apples / (i + 1) - 1;
			if (leaderboard[i].score < 0)
			{
				leaderboard[i].score = 0;
			}
		}

		for (auto& rec : leaderboard)
		{
			if (rec.name == "Player")
			{
				rec.score = game.numEatenApples;
			}
		}

		// Сортировка результатов
		//SortLeaderboard(leaderboard);
		BubbleSortOptimized(leaderboard);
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

	// Optimized Bubble sort function
	void BubbleSortOptimized(std::vector<Record>& records)
	{
		int n = records.size();
		bool swapped; // Checks for swapps

		for (int i = 0; i < n - 1; i++)
		{
			swapped = false;

			for (int j = 0; j < n - 1 - i; j++)
			{
				if (records[j].score < records[j + 1].score) // > - descending sorting, < - ascending
				{
					std::swap(records[j], records[j + 1]);
					swapped = true; 
				}
			}

			if (!swapped)
			{
				break;
			}
		}
	}

	// Функция отрисовки Таблицы рекордов
	void DrawLeaderboard(UIRecords& uiRecords, sf::RenderWindow& window)
	{
		window.draw(uiRecords.Background);
		window.draw(uiRecords.HeaderText);

		float ypos = uiRecords.HeaderText.getPosition().y + uiRecords.TextGap; // Задаем начальную координату по Y для списка игроков относительно заголовка
		int i = 1; // Начальный индекс для нумерации в таблице
		for (const auto& rec : leaderboard)
		{
			uiRecords.leadertable.setString(std::to_string(i) + ". " + rec.name + " - " + std::to_string(rec.score));
			sf::FloatRect leadertableBounds = uiRecords.leadertable.getLocalBounds();
			uiRecords.leadertable.setOrigin(leadertableBounds.width / 2, leadertableBounds.height / 2); // Расположить текст по центру его "поля"
			uiRecords.leadertable.setPosition(SCREEN_WIDHT / 2.f, ypos);
			window.draw(uiRecords.leadertable);

			ypos += 36.f; // Смещение по Y для следующего элемента
			++i;
		}

		window.draw(uiRecords.BottomText);
		window.draw(uiRecords.HintText);
	}

}