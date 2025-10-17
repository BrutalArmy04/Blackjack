#include "Card.h"

Card::Card(sf::Texture& texture, sf::Texture& upsideDownTexture, int symbol, int value, bool flipped){
	sprite.setTexture(texture);
	sprite.setTextureRect(sf::IntRect(((value - 1) % 5) * 88, ((value - 1) / 5) * 124, 88, 124));

	upsideDownSprite.setTexture(upsideDownTexture);
	upsideDownSprite.setTextureRect(sf::IntRect(88, 0, 88, 124));

	isFlipped = flipped;
	symbolValue = std::make_pair(symbol, value);
}
