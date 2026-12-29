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

void NextPlayerIndex(int& index, const std::vector<Player>& players)
{
    const int playersCount = static_cast<int>(players.size());
    int oldIndex = index;

    do
    {
        index = (index + 1) % playersCount;

        if (!players[index].IsFinished())
        {
            // Next player index found
            return;
        }
    } while (index != oldIndex);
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

std::string_view Round::GetCurrentPlayerName() const
{
    if (_currentPlayerIndex < 0 || _currentPlayerIndex >= static_cast<int>(_players.size()))
        return {};

    return _players[_currentPlayerIndex].GetDisplayName();
}

bool Round::HandleInput(const PlayerInput& input)
{
    if (_isFinished)
        return false;

    return _currentTurn ? _currentTurn->HandleInput(input) : false;
}

void Round::StartTurn()
{
    ++_turnCount;
    _currentTurn.emplace(_players[_currentPlayerIndex], _discardDeck);

    _currentTurn->GetActionPlayedEvent().Subscribe(
        [this](const Turn::Action& action)
        {
            ActionPlayed(action);
        });
}

void Round::ActionPlayed(const Turn::Action& action)
{
    auto& currentPlayer = _players[_currentPlayerIndex];

    if (auto* actionPass = std::get_if<Turn::ActionPass>(&action))
    {
        qDebug() << std::format("Player '{}' ended turn", _currentPlayerIndex + 1);

        NextPlayerIndex(_currentPlayerIndex, _players);
        StartTurn();
    }

    if (auto* actionPlay = std::get_if<Turn::ActionPlay>(&action))
    {
        qDebug() << std::format("Player '{}' played card at index '{}'", _currentPlayerIndex + 1, actionPlay->cardIndex);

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

        NextPlayerIndex(_currentPlayerIndex, _players);
        StartTurn();
    }

    if (currentPlayer.HasNoCards())
    {
        currentPlayer.SetFinished(true);
        qDebug() << std::format("Player '{}' has won round", _currentPlayerIndex + 1);

        std::string displayName;
        for (const auto& player : _players)
        {
            if (!player.IsFinished())
            {
                displayName = player.GetDisplayName();
                break;
            }
        }

        if (!displayName.empty())
        {
            _roundEndedEvent.Fire(displayName);
        }
    }
}

