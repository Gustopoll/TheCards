#include "turn.h"

#include <QDebug>

Turn::Turn()
{
}

void Turn::HandleInput(const PlayerInput& input)
{
    if (std::get_if<InputEndTurn>(&input))
    {
        _actionPlayedEvent.Fire(ActionPass{});
    }
    else if (std::get_if<InputDrawPileClick>(&input))
    {
        _actionPlayedEvent.Fire(ActionDraw{1});
    }
    else if (std::get_if<InputDiscardPileClick>(&input))
    {
        // TODO: handle discard pile click according to turn rules
    }
    else if (const auto* handCard = std::get_if<InputHandCardPlay>(&input))
    {
        qDebug() << "hand card played" << handCard->cardIndex;
        _actionPlayedEvent.Fire(ActionPlay{handCard->cardIndex});
    }
}
