#ifndef TURN_H
#define TURN_H

#include "playerinput.h"
#include "src/Utils/eventhandler.h"

#include <variant>

class Card;
class Deck;
class Player;

class Turn
{
public:
    struct ActionPass {};
    struct ActionPlay
    {
        int cardIndex = 0;
    };
    struct ActionDraw
    {
        int count = 0;
    };

    using Action = std::variant<ActionPass, ActionPlay, ActionDraw>;

    using ActionPlayedEvent = EventHandler<Action>;

    Turn(const Player& currentPlayer, const Deck& discardDeck);
    ~Turn() = default;

    bool HandleInput(const PlayerInput& input);

    ActionPlayedEvent::Subscriber& GetActionPlayedEvent()
    {
        return _actionPlayedEvent.GetSubscriber();
    }

private:
    bool CanPlayCard(const Card& card) const;

    const Player& _currentPlayer;
    const Deck& _discardDeck;
    bool _isCardPlayed = false;

    ActionPlayedEvent _actionPlayedEvent;
};

#endif // TURN_H
