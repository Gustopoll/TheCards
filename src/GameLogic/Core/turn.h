#ifndef TURN_H
#define TURN_H

#include "playerinput.h"
#include "src/Utils/eventhandler.h"

#include <variant>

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

    Turn();
    ~Turn() = default;

    void HandleInput(const PlayerInput& input);

    ActionPlayedEvent::Subscriber& GetActionPlayedEvent()
    {
        return _actionPlayedEvent.GetSubscriber();
    }

private:

    ActionPlayedEvent _actionPlayedEvent;
};

#endif // TURN_H
