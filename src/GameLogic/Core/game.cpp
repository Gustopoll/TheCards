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
    _tableView.emplace(_drawingWidget, _dataPreloader);
    _enemyView.emplace(_drawingWidget, _dataPreloader);
    _playerView.emplace(_drawingWidget, _dataPreloader);
    _hudView.emplace(_drawingWidget);

    SubscribeToEvents();

    StartNewRound();
}

Game::~Game()
{
    if (_drawingWidget)
        _drawingWidget->ClearEntities();
}

void Game::StartNewRound()
{
    /*
    auto a = std::vector<std::pair<std::string, int>>({
        std::make_pair("Player1", 5),
        std::make_pair("Player2", 5),
        std::make_pair("Player3", 5),
        std::make_pair("Player4", 5)});*/

    auto a = std::vector<std::pair<std::string, int>>({
       std::make_pair("Me", 2),
       std::make_pair("You", 2)});

    _currentRound.emplace(a);
    _currentRound->GetRoundEndedEvent().Subscribe(
        [this](const std::string& loserName)
        {
            _roundEndedEvent.Fire(loserName);
        });

    RefreshViews();
}

void Game::RefreshViews()
{
    if (!_currentRound)
        return;

    const auto players = _currentRound->GetPlayers();
    std::vector<EnemyView::Enemy> enemies;
    for (std::size_t i = 1; i < players.size(); ++i)
    {
        const auto displayName = players[i].GetDisplayName();

        enemies.push_back({
            QString::fromStdString(displayName),
            static_cast<uint32_t>(players[i].GetCards().size()),
            displayName == _currentRound->GetCurrentPlayerName(),
            !players[i].IsFinished()
        });
    }
    _enemyView->Show(enemies);
    _tableView->Show(*_currentRound);
    _playerView->Show(players[0]);
    _hudView->Show(_currentRound->GetCurrentPlayerName());
}

void Game::SubscribeToEvents()
{
    _tableView->GetEndTurnClickedEvent().Subscribe(
        [this]()
        {
            if (_currentRound && _currentRound->HandleInput(InputEndTurn{}))
                RefreshViews();
        });

    _tableView->GetDrawCardEvent().Subscribe(
        [this]()
        {
            if (_currentRound && _currentRound->HandleInput(InputDrawPileClick{}))
                RefreshViews();
        });

    _playerView->GetCardReleasedEvent().Subscribe(
        [this](const int cardIndex, const QPointF centerPos)
        {
            if (!_currentRound)
                return;

            if (_tableView->IsInsideDiscardPile(centerPos))
            {
                qDebug() << "card is inside dicard pile";
                if (_currentRound->HandleInput(InputHandCardPlay{cardIndex}))
                    RefreshViews();
                else
                    _playerView->Show(_currentRound->GetPlayers()[0]);
            }
            else
            {
                qDebug() << "card is not inside dicard pile, reset player view";
                _playerView->Show(_currentRound->GetPlayers()[0]);
            }
        });
}
