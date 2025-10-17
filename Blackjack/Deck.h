#include "Card.h"
#include <iostream>
#include <random>

enum Result {Win=0, Lose, Draw, Continue};

class Deck
{
public:
	Deck();
	void DrawDealer(bool flipped);
	void DrawPlayer(bool flipped);
	void DrawDeck(sf::RenderTarget& target);

	Result CheckCards(bool turnEnding);
	void MoveDeck();
	void MoveAway(int index);
	void FlipCard(int index);
	void ShuffleDeck();
	void debugPrint() {
		for (int i = 0; i < dealer.size(); i++) {
			std::cout << dealer[i].getPosition().y << " ";
		}
		std::cout << "\n";
		for (int i = 0; i < player.size(); i++) {
			std::cout << player[i].getPosition().y << " ";
		}
	}

	bool isOffScreen();
	bool isInPosition();
private:
	Card DrawCard(int& c, bool flipped);
	void moveSpriteToY(Card& sprite, float targetY, float speed);
	void moveSpriteToX(Card& sprite, float targetX, float speed);

	int CheckPlayerScore();
	int CheckDealerScore();

	int min(int a, int b) {
		if (a < b) return a;
		return b;
	}
private:
	sf::Texture clubs, spades, hearts, diamonds, upsideDown;
	std::vector<std::vector<int>> cards_set;
	std::vector<int> dealer_score, player_score;
	std::vector<Card> dealer, player;

	std::mt19937 rng;
	std::random_device rd;
};

