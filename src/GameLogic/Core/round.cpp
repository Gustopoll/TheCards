#include "round.h"

#include "src/Utils/assets.h"

#include <algorithm>
#include <array>
#include <span>
#include <string_view>
#include <vector>

#include <QDebug>

namespace
{

std::string_view ExtractCardName(std::string_view path)
{
    const auto slashPos = path.find_last_of('/');
    if (slashPos != std::string_view::npos)
        path.remove_prefix(slashPos + 1);

    const auto dotPos = path.rfind('.');
    if (dotPos != std::string_view::npos)
        path = path.substr(0, dotPos);

    return path;
}

std::array<std::string_view, Assets::Cards::kPaths.size()> CreateStandardCardNames()
{
    std::array<std::string_view, Assets::Cards::kPaths.size()> result;

    std::ranges::transform(
        Assets::Cards::kPaths,
        result.begin(),
        [](const char* path) { return ExtractCardName(path); });

    return result;
}

void NextPlayerIndex(int& index, int max)
{
    index = (index + 1) % max;
}

} // namespace

Round::Round(const std::span<std::pair<std::string, int>> profiles)
    : _drawDeck{CreateStandardCardNames()}
    , _discardDeck{std::span<const std::string_view>()}
{
    if (profiles.empty())
    {
        // log an error
        return;
    }

    _drawDeck.Shuffle();

    for (const auto& [name, countCard] : profiles)
    {
        _players.emplace_back(name, _drawDeck.DrawCards(countCard));
    }

    const auto firstDiscardedCard = _drawDeck.DrawCards(1);
    if (!firstDiscardedCard.empty())
        _discardDeck.AddCard(firstDiscardedCard[0]);

    StartTurn();
}

int Round::GetTopDrawCardIndex()
{
    auto* topCard = _drawDeck.Top();
    return topCard ? topCard->GetImageIndex() : -1;
}

int Round::GetTopDiscardCardIndex()
{
    auto* topCard = _discardDeck.Top();
    return topCard ? topCard->GetImageIndex() : -1;
}

std::span<const Card> Round::GetPlayerCards(std::size_t playerIndex) const
{
    if (playerIndex >= _players.size())
        return {};

    return _players[playerIndex].GetCards();
}

void Round::HandleInput(const PlayerInput& input)
{
    if (_currentTurn)
        _currentTurn->HandleInput(input);
}

void Round::StartTurn()
{
    ++_turnCount;
    _currentTurn.emplace();

    _currentTurn->GetActionPlayedEvent().Subscribe(
        [this](const Turn::Action& action)
        {
            ActionPlayed(action);
        });
}

void Round::ActionPlayed(const Turn::Action& action)
{
    _currentTurn.reset();
    auto& currentPlayer = _players[_currentPlayerIndex];

    if (auto* actionPass = std::get_if<Turn::ActionPass>(&action))
    {
        qDebug() << std::format("Player '{}' ended turn with pass", _currentPlayerIndex + 1);
    }

    if (auto* actionPlay = std::get_if<Turn::ActionPlay>(&action))
    {
        qDebug() << std::format("Player '{}' ended turn with play card at index '{}'", _currentPlayerIndex + 1, actionPlay->cardIndex);

        const auto cardIndex = actionPlay->cardIndex;

        const auto card = currentPlayer.GetCard(cardIndex);
        if (card)
        {
            _discardDeck.AddCard(*card);
            currentPlayer.DiscardCard(cardIndex);
        }
    }

    if (auto* actionDraw = std::get_if<Turn::ActionDraw>(&action))
    {
        qDebug() << std::format("Player '{}' ended turn with draw '{} cards", _currentPlayerIndex + 1, actionDraw->count);
        currentPlayer.AddCards(_drawDeck.DrawCards(actionDraw->count));
    }

    if (CheckVictory(currentPlayer))
    {
        return;
    }

    NextPlayerIndex(_currentPlayerIndex, _players.size());
    StartTurn();
}

bool Round::CheckVictory(const Player& player)
{
    return player.HasNoCards();
}
