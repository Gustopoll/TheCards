#ifndef DECK_H
#define DECK_H

#include "card.h"

#include <vector>
#include <span>

class Deck
{
public:
    explicit Deck(std::span<const std::string_view> cardNames);

    void Shuffle();

    void AddCard(const Card& card);

    Card* Top();

    std::vector<Card> DrawCards(int count);

private:

    std::vector<Card> _cards;
};

#endif // DECK_H
