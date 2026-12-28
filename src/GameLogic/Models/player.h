#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

#include <string>
#include <vector>
#include <optional>

class Player
{
public:
    Player(std::string displayName, const std::vector<Card>& cards);

    std::optional<Card> GetCard(int index) const;

    void DiscardCard(int index);

    void AddCards(const std::vector<Card>& cards);

    bool HasNoCards() const { return _cards.empty(); }

    const std::string& GetDisplayName() const { return _displayName; }
    const std::vector<Card>& GetCards() const { return _cards; }

    bool IsFinished() const { return _isFinished; }
    void SetFinished(bool value) { _isFinished = value; }
private:

    bool _isFinished = false;
    std::string _displayName;
    std::vector<Card> _cards;
};

#endif // PLAYER_H
