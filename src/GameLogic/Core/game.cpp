#include "game.h"

#include "src/Drawing/Widgets/drawingwidget.h"
#include "src/GameLogic/Core/playerinput.h"
#include "src/Utils/datapreloader.h"

#include <vector>

Game::Game(
    int numberOfPlayers,
    DrawingWidget* drawingWidget,
    DataPreloader& dataPreloader)
    : _numberOfPlayers(numberOfPlayers)
    , _drawingWidget(drawingWidget)
    , _dataPreloader(dataPreloader)
{
    _buttonView.emplace(_drawingWidget, _dataPreloader);
    _enemyView.emplace(_drawingWidget, _dataPreloader);
    _playerView.emplace(_drawingWidget, _dataPreloader);

    SubscribeToEvents();

    _enemyView->Show({ {"Player1", 16}, {"Player2", 20}, {"Player3", 22}, {"Player4", 16}});
    _playerView->ShowCards();

    StartNewRound();
}

void Game::StartNewRound()
{
    auto a = std::vector<std::pair<std::string, int>>({
        std::make_pair("Player1", 5),
        std::make_pair("Player2", 5),
        std::make_pair("Player3", 5),
        std::make_pair("Player4", 5)});

    _currentRound.emplace(a);
    _buttonView->Show(*_currentRound);
}

void Game::SubscribeToEvents()
{
    _buttonView->GetEndTurnClickedEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(PlayerInput::EndTurn);
        });

    _buttonView->GetDrawCardEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(PlayerInput::DrawPileClick);
        });

    _buttonView->GetDiscardedCardEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(PlayerInput::DiscardPileClick);
        });
}
