#include "Deck.h"

Deck::Deck(){
	

	for (int i = 1; i <= 4; i++) {
		std::vector<int> v;
		for (int j = 1; j <= 13; j++) {
			v.push_back(j);
		}
		cards_set.push_back(v);
	}

	rng.seed(rd());
}

Result Deck::CheckCards(bool turnEnding) {
	int playerScore = CheckPlayerScore();

	if (playerScore == 21) {
		if (CheckDealerScore() == 21) return Draw;
		return Win;
	}
	else if (playerScore > 21) return Lose;

	if (turnEnding) {
		int dealerScore = CheckDealerScore();
		if (dealerScore > 21) return Win;
		else if (dealerScore < 17) return Continue;
		else if (dealerScore == playerScore) return Draw;
		else if (dealerScore > playerScore) return Lose;
		else if (dealerScore < playerScore) return Win;
	}

	return Continue;
}

int Deck::CheckPlayerScore() {
	int playerScore = 0;
	for (int i = 0; i < player_score.size(); i++) {
		if (player_score[i] == 1) playerScore += 11;
		else playerScore += min(player_score[i], 10);
	}
	for (int i = 0; i < player_score.size() && playerScore>21; i++) {
		if (player_score[i] == 1) playerScore -= 10;
	}

	return playerScore;
}

int Deck::CheckDealerScore() {
	int dealerScore = 0;
	for (int i = 0; i < dealer_score.size(); i++) {
		if (dealer_score[i] == 1) dealerScore += 11;
		else dealerScore += min(dealer_score[i], 10);
	}
	for (int i = 0; i < dealer_score.size() && dealerScore>21; i++) {
		if (dealer_score[i] == 1) dealerScore -= 10;
	}

	return dealerScore;
}

void Deck::MoveDeck() {
	for (int i = 0; i < dealer.size(); i++) {
		moveSpriteToY(dealer[i], 100.0f, 5.0f);
	}
	for (int i = 0; i < player.size(); i++) {
		moveSpriteToY(player[i], 400.0f, 5.0f);
	}
}

void Deck::moveSpriteToY(Card& card, float targetY, float speed) {
	sf::Vector2f currentPosition = card.getPosition();
	float distance = std::abs(targetY - currentPosition.y);

	if (distance <= 0) {
		return;
	}

	float slowdownFactor = distance / 100.0f;
	float adjustedSpeed = speed * slowdownFactor;
	if (currentPosition.y < targetY) {
		card.move(0, adjustedSpeed); 
	}
	else {
		card.move(0, -adjustedSpeed); 
	}
}

void Deck::moveSpriteToX(Card& card, float targetX, float speed) {
	sf::Vector2f currentPosition = card.getPosition();
	float distance = std::abs(targetX - currentPosition.x);

	if (distance <= 0) {
		return;
	}

	float slowdownFactor = distance / 100.0f;
	float adjustedSpeed = speed * slowdownFactor;
	if (currentPosition.x < targetX) {
			card.move(adjustedSpeed, 0);
	}
	else {
			card.move(-adjustedSpeed, 0);
	}
}

void Deck::MoveAway(int index) {
	for (int i = 0; i < min(index, dealer.size()); i++) {
		moveSpriteToY(dealer[i], -200.0f, 5.0f);
	}
	for (int i = 0; i < min(index, player.size()); i++) {
		moveSpriteToY(player[i], 700.0f, 5.0f);
	}
}

Card Deck::DrawCard(int& c, bool flipped) {
	std::uniform_int_distribution<int> symbol(0, 3);
	std::uniform_int_distribution<int> value(0, 12);
	int s = symbol(rng);
	int v = value(rng);
	c = cards_set[s][v];
	switch (s)
	{
	case 0: { return  Card(clubs, upsideDown, s, c, flipped); break; }
	case 1: { return  Card(spades, upsideDown, s, c, flipped); break; }
	case 2: { return  Card(hearts, upsideDown, s, c, flipped); break; }
	case 3: { return  Card(diamonds, upsideDown, s, c, flipped); break; }
	default: { return  Card(spades, upsideDown, s, c, flipped); break; }
	}

	cards_set[s].erase(cards_set[s].begin() + v);
}

void Deck::DrawDealer(bool flipped){
	int value = 0;
	dealer.push_back(DrawCard(value, flipped));
	value = min(value, 10);
	dealer_score.push_back(value);

	dealer.back().setPosition(sf::Vector2f(500.0f + dealer.size() * 20.0f, -130.0f));
}

void Deck::DrawPlayer(bool flipped) {
	int value = 0;
	player.push_back(DrawCard(value, flipped));
	value = min(value, 10);
	player_score.push_back(value);

	player.back().setPosition(sf::Vector2f(500.0f + player.size() * 20.0f, 600.0f));
}

void Deck::DrawDeck(sf::RenderTarget& target) {
	for (int i = 0; i < dealer.size(); i++) {
		target.draw(dealer[i]);
	}
	for (int i = 0; i < player.size(); i++) {
		target.draw(player[i]);
	}
}

void Deck::FlipCard(int index) {
	dealer[index].FlipCard();
}

void Deck::ShuffleDeck() {
	dealer.clear();
	player.clear();
	dealer_score.clear();
	player_score.clear();

	cards_set.clear();
	for (int i = 1; i <= 4; i++) {
		std::vector<int> v;
		for (int j = 1; j <= 13; j++) {
			v.push_back(j);
		}
		cards_set.push_back(v);
	}
}

bool Deck::isOffScreen() {
	for (int i = 0; i < dealer.size(); i++) {
		if (dealer[i].getPosition().y > -130.0f) return false;
	}
	for (int i = 0; i < player.size(); i++) {
		if (player[i].getPosition().y < 600.0f) return false;
	}
	return true;
}

bool Deck::isInPosition() {
	for (int i = 0; i < dealer.size(); i++) {
		if (dealer[i].getPosition().y < 99.0f) return false;
	}
	for (int i = 0; i < player.size(); i++) {
		if (player[i].getPosition().y < 399.0f) return false;
	}
	return true;
}