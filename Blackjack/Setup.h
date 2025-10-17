#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <deque>

enum Actions {F=0, D, A, S, ESC, NONE};

struct stats {
	int earnings, chips, bet, originalbet;
	Actions action;
};

void LoadAudio(std::vector<sf::SoundBuffer>& buf) {
	if (!buf[0].loadFromFile("Resurse\\Sunete\\cards1.mp3")) std::cout << "Sunetul nu a fost incarcat\n";
	if (!buf[1].loadFromFile("Resurse\\Sunete\\cards2.ogg")) std::cout << "Sunetul nu a fost incarcat\n";
	if (!buf[2].loadFromFile("Resurse\\Sunete\\chips1.ogg")) std::cout << "Sunetul nu a fost incarcat\n";
	if (!buf[3].loadFromFile("Resurse\\Sunete\\carddeal1.mp3")) std::cout << "Sunetul nu a fost incarcat\n";
	if (!buf[4].loadFromFile("Resurse\\Sunete\\carddeal2.mp3")) std::cout << "Sunetul nu a fost incarcat\n";
}

void Setup(sf::Font& font) {
	if (!font.loadFromFile("Resurse\\vegas.ttf")) std::cout << "Fontul nu a fost incarcat\n";
}


void RenderText(sf::RenderTarget& target, sf::Font& font, stats chestii, bool start) {
	

	std::vector<std::string> s1 = { "Deal W)", "Increase Bet D)", "Decrease Bet A)", "Bet Max S)", "Exit ESC" };
	std::vector<std::string> s2 = { "Hit F)", "Double Down W)", "Surrender S)", "Stay R)" };

	if (start) {
		for (int i = 0; i < s2.size(); i++) {
			sf::Text text;
			text.setFont(font);
			text.setString(s2[i]);
			text.setCharacterSize(24);
			text.setPosition(sf::Vector2f(850.0f, 400 + i * 50.0f));

			target.draw(text);
		}
	}
	else {
		for (int i = 0; i < s1.size(); i++) {
			sf::Text text;
			text.setFont(font);
			text.setString(s1[i]);
			text.setCharacterSize(24);
			text.setPosition(sf::Vector2f(850.0f, 400 + i * 50.0f));

			if (i == 0 && chestii.bet == 0) text.setFillColor(sf::Color(0, 0, 0, 150));

			target.draw(text);
		}
	}

	sf::Text earnings(sf::String("Total Earnings: " + std::to_string(chestii.earnings)), font, 24);
	sf::Text chips(sf::String("Chips: " + std::to_string(chestii.chips)), font, 24);
	sf::Text bet(sf::String("Current bet: " + std::to_string(chestii.originalbet)), font, 24);

	earnings.setPosition(sf::Vector2f(10.0f, 450));
	chips.setPosition(sf::Vector2f(10.0f, 500));
	bet.setPosition(sf::Vector2f(10.0f, 550));

	target.draw(earnings);
	target.draw(chips);
	target.draw(bet);
}