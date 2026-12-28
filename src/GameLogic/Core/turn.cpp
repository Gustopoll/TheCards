#include "turn.h"

#include "src/GameLogic/Models/card.h"
#include "src/GameLogic/Models/deck.h"
#include "src/GameLogic/Models/player.h"

#include <QDebug>

Turn::Turn(const Player& currentPlayer, const Deck& discardDeck)
    : _currentPlayer(currentPlayer)
    , _discardDeck(discardDeck)
{
}

bool Turn::HandleInput(const PlayerInput& input)
{
    if (std::get_if<InputEndTurn>(&input))
    {
        if (!_isCardPlayed)
            return false;

        _actionPlayedEvent.Fire(ActionPass{});
        return true;
    }
    else if (std::get_if<InputDrawPileClick>(&input))
    {
        if (_isCardPlayed)
            return false;

        _actionPlayedEvent.Fire(ActionDraw{1});
        return true;
    }
    else if (const auto* handCard = std::get_if<InputHandCardPlay>(&input))
    {
        const auto card = _currentPlayer.GetCard(handCard->cardIndex);
        if (!card || !CanPlayCard(*card))
            return false;

        _isCardPlayed = true;
        qDebug() << "hand card played" << handCard->cardIndex;
        _actionPlayedEvent.Fire(ActionPlay{handCard->cardIndex});
        return true;
    }

    return false;
}

bool Turn::CanPlayCard(const Card& card) const
{
    const Card* topCard = _discardDeck.Top();
    if (!topCard)
        return true;

    return _isCardPlayed
        ? card.GetRank() == topCard->GetRank()
        : card.GetRank() == topCard->GetRank() ||
            card.GetSuit() == topCard->GetSuit();
}
