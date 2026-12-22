#include "turn.h"

Turn::Turn()
{
}

void Turn::HandleInput(PlayerInput input)
{
    switch (input)
    {
    case PlayerInput::EndTurn:
        _actionPlayedEvent.Fire(ActionPass{});
        break;
    case PlayerInput::DrawPileClick:
        _actionPlayedEvent.Fire(ActionDraw{1});
        break;
    case PlayerInput::DiscardPileClick:
        // TODO: handle discard pile click according to turn rules
        break;
    case PlayerInput::HandCardClick:
        // TODO: handle hand card click according to turn rules
        break;
    }
}
