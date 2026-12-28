#ifndef ROUND_H
#define ROUND_H

#include "playerinput.h"
#include "turn.h"
#include "src/GameLogic/Models/player.h"
#include "src/GameLogic/Models/deck.h"

#include <optional>
#include <vector>

struct PlayerProfile;

class Round
{
public:
    Round(std::span<std::pair<std::string, int>> profiles);
    ~Round() = default;

    int GetTopDrawCardIndex();
    int GetTopDiscardCardIndex();
    std::span<const Card> GetPlayerCards(std::size_t playerIndex) const;
    std::span<const Player> GetPlayers() const { return _players; }
    std::string_view GetCurrentPlayerName() const;

    bool HandleInput(const PlayerInput& input);

private:

    void StartTurn();

    void ActionPlayed(const Turn::Action& action);

    Deck _drawDeck;
    Deck _discardDeck;

    std::vector<Player> _players;
    int _currentPlayerIndex = 0;

    std::optional<Turn> _currentTurn;
    int _turnCount = 0;
};

#endif // ROUND_H
