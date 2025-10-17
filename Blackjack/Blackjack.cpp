#include "Setup.h"
#include "Deck.h"
#include "Utils.h"


bool start = false, turnEnding = false;
bool reshuffling = false;
int turns = 0;
Result rezultat = Continue;

stats chestii({ 0, 100, 0, 0, NONE });

void HandleResult(Deck& deck, Result& result) {
    switch (result) {
    case Win: {chestii.chips += chestii.bet; chestii.earnings += chestii.bet;  break; }
    case Lose: { chestii.chips -= chestii.bet; chestii.earnings -= chestii.bet;  break; }
    case Draw: { break; }
    }
    reshuffling = true;
    start = false;
    turnEnding = false;
    turns = 0;
    rezultat = Continue;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "Blackjack", sf::Style::Titlebar | sf::Style::Close);
    window.setVerticalSyncEnabled(true);

    sf::Font font;
    Setup(font);

    Deck deck;

    sf::Clock pressed, shuffleAnimation;
    sf::Time shuffleTime = sf::seconds(10);

    std::vector<sf::SoundBuffer> soundBuffers(5);
    LoadAudio(soundBuffers);
    sf::Sound chipSound, cardSound1, cardSound2, deckSound;
    chipSound.setBuffer(soundBuffers[2]);
    deckSound.setBuffer(soundBuffers[0]);
    cardSound1.setBuffer(soundBuffers[3]);
    cardSound2.setBuffer(soundBuffers[4]);
    std::deque<sf::Sound> soundQue;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (!reshuffling) {
                if (!start) {
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::W && chestii.originalbet > 0) {
                        deck.DrawDealer(true);
                        cardSound1.play();
                        deck.DrawPlayer(false);
                        cardSound2.play();
                        deck.DrawDealer(false);
                        cardSound1.play();
                        deck.DrawPlayer(false);
                        cardSound2.play();
                        start = true;
                        rezultat = deck.CheckCards(false);
                        turns++;
                        chestii.bet = chestii.originalbet;
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::D) {
                        chipSound.play();

                        int aux = increment(chestii.originalbet);
                        chestii.originalbet = min(chestii.chips, aux);
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::A) {
                        chipSound.play();

                        int aux = decrement(chestii.originalbet);
                        chestii.originalbet = max(0, aux);
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::S) {
                        chestii.originalbet = min(chestii.originalbet, 200);
                        chipSound.play();
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) window.close();
                }
                else {
                    if (rezultat != Continue) continue;
                    if (turnEnding) continue;
                    if (pressed.getElapsedTime() < sf::milliseconds(500)) continue;

                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F) {
                        deck.DrawPlayer(false);
                        rezultat = deck.CheckCards(false);
                        pressed.restart();
                        cardSound1.play();
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::W) {
                        chestii.bet *= 2;
                        deck.DrawPlayer(false);
                        turnEnding = true;
                        pressed.restart();
                        cardSound1.play();
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::S) {
                        rezultat = Lose;
                        chipSound.play();
                        chestii.bet /= 10;
                        pressed.restart();
                    }
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
                        turnEnding = true;
                        pressed.restart();
                    }
                }
            }
        }

        //deck.debugPrint();

        if (pressed.getElapsedTime() >= sf::milliseconds(500)) {
            if (rezultat != Continue) {
                deck.FlipCard(0);
                HandleResult(deck, rezultat);
                shuffleAnimation.restart();
            }
            if (turnEnding) {
                deck.FlipCard(0);
                rezultat = deck.CheckCards(true);
                if (rezultat != Continue) {         // Handle Result
                    HandleResult(deck, rezultat);
                    shuffleAnimation.restart();
                }
                else {
                    deck.DrawDealer(false);
                    pressed.restart();
                    cardSound1.play();
                }
            }
        }

        if (!reshuffling) deck.MoveDeck();
        if (reshuffling) {
            shuffleTime = shuffleAnimation.getElapsedTime();
            deck.MoveAway(shuffleTime.asMilliseconds() / 500);
            if (shuffleTime.asMilliseconds() % 500 == 0) cardSound1.play();
            if (deck.isOffScreen()) {
                reshuffling = false;
                deck.ShuffleDeck();
                deckSound.setBuffer(soundBuffers[1]);
                deckSound.play();
                chipSound.play();
            }
        }
        
        window.clear(sf::Color(49, 102, 60));
        deck.DrawDeck(window);
        RenderText(window, font, chestii, start);
        window.display();
    }

    return 0;
}