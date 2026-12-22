#include "card.h"

namespace
{

constexpr std::size_t kRanksPerSuit = 8;

Card::Suit CharToSuit(char c)
{
    switch (c)
    {
    case 'A': return Card::Suit::Acorns;
    case 'B': return Card::Suit::Bells;
    case 'H': return Card::Suit::Hearts;
    case 'L': return Card::Suit::Leaves;
    default : return Card::Suit::Unknown;
    }
}

Card::Rank StringToRank(std::string_view code)
{
    if (code == "07") return Card::Rank::Seven;
    if (code == "08") return Card::Rank::Eight;
    if (code == "09") return Card::Rank::Nine;
    if (code == "10") return Card::Rank::Ten;
    if (code == "J1") return Card::Rank::Lower;
    if (code == "J2") return Card::Rank::Upper;
    if (code == "KI") return Card::Rank::King;
    if (code == "0A") return Card::Rank::Ace;

    return Card::Rank::Unknown;
}

} // namespace

Card::Card(const std::string_view name)
{
    if (name.size() != 4 || name[1] != '-')
        return;

    _suit = CharToSuit(name[0]);
    _rank = StringToRank(name.substr(2));
    _imageIndex = static_cast<std::size_t>(_suit) * kRanksPerSuit + static_cast<std::size_t>(_rank);
}

int Card::GetImageIndex() const
{
    return _imageIndex;
}
