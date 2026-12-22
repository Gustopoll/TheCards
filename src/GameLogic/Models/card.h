#ifndef CARD_H
#define CARD_H

#include <string_view>

class Card
{
public:
    enum class Suit
    {
        Acorns,
        Bells,
        Hearts,
        Leaves,
        Unknown
    };

    enum class Rank
    {
        Seven,
        Eight,
        Nine,
        Ten,
        Lower,
        Upper,
        King,
        Ace,
        Unknown
    };

    Card(std::string_view name);

    Suit GetSuit() const { return _suit; }
    Rank GetRank() const { return _rank; }
    bool IsValid() const { return _suit != Suit::Unknown && _rank != Rank::Unknown; }
    int GetImageIndex() const;

private:

    Suit _suit = Suit::Unknown;
    Rank _rank = Rank::Unknown;
    int _imageIndex = -1;
};

#endif // CARD_H
