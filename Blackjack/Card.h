

#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

class Card: public sf::Drawable, public sf::Transformable
{
public:
	Card(sf::Texture& texture, sf::Texture& upsideDownTexture, int symbol, int value, bool flipped);
	void FlipCard() { isFlipped = false; }
private:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		states.transform *= getTransform();
		if (!isFlipped)
			target.draw(sprite, states);
		else
			target.draw(upsideDownSprite, states);
	}
private:
	sf::Sprite sprite, upsideDownSprite;
	bool isFlipped;
	std::pair<int, int> symbolValue;
};

