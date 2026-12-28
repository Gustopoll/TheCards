#include "deck.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <string_view>

Deck::Deck(std::span<const std::string_view> cardNames)
{
    _cards.reserve(cardNames.size());
    for (const auto name : cardNames)
    {
        Card card(name);
        if (!card.IsValid())
        {
            // in the future create console and write the output in the console
            continue;
        }

        _cards.push_back(card);
    }
}

void Deck::Shuffle()
{
    static thread_local std::mt19937 rng(
        std::random_device{}()
        ^ static_cast<std::mt19937::result_type>(
            std::chrono::steady_clock::now().time_since_epoch().count()));

    std::shuffle(_cards.begin(), _cards.end(), rng);
}

void Deck::AddCard(const Card& card)
{
    _cards.push_back(card);
}

const Card* Deck::Top() const
{
    if (_cards.empty())
        return nullptr;

    return &_cards[_cards.size() - 1];
}

std::vector<Card> Deck::DrawCards(const int count)
{
    const int countToDraw = std::clamp(count, 0, static_cast<int>(_cards.size()));

    std::vector<Card> drawnCards(
        _cards.begin(),
        _cards.begin() + countToDraw);

    _cards.erase(_cards.begin(), _cards.begin() + countToDraw);

    return drawnCards;
}
