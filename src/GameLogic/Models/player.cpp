#include "player.h"

Player::Player(std::string displayName,  const std::vector<Card>& cards)
    : _displayName{displayName}
    , _cards{cards}
{

}

void Player::DiscardCard(const int index)
{
    if (index >= 0 && index < static_cast<int>(_cards.size()))
    {
        _cards.erase(_cards.begin() + index);
    }
}

void Player::AddCards(const std::vector<Card>& cards)
{
    _cards.insert(_cards.end(), cards.begin(), cards.end());
}
