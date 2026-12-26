#ifndef PLAYERINPUT_H
#define PLAYERINPUT_H

#include <variant>

struct InputEndTurn {};
struct InputDrawPileClick {};
struct InputDiscardPileClick {};
struct InputHandCardPlay
{
    int cardIndex = 0;
};

using PlayerInput = std::variant<
    InputEndTurn,
    InputDrawPileClick,
    InputDiscardPileClick,
    InputHandCardPlay>;

#endif // PLAYERINPUT_H
