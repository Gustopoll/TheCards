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

    StartNewRound();
}

Game::~Game()
{
    if (_drawingWidget)
        _drawingWidget->ClearEntities();
}

void Game::StartNewRound()
{
    auto a = std::vector<std::pair<std::string, int>>({
        std::make_pair("Player1", 5),
        std::make_pair("Player2", 5),
        std::make_pair("Player3", 5),
        std::make_pair("Player4", 5)});

    _currentRound.emplace(a);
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
        enemies.push_back({
            QString::fromStdString(players[i].GetDisplayName()),
            static_cast<uint32_t>(players[i].GetCards().size())
        });
    }
    _enemyView->Show(enemies);
    _buttonView->Show(*_currentRound);
    _playerView->Show(_currentRound->GetPlayerCards(0));
}

void Game::SubscribeToEvents()
{
    _buttonView->GetEndTurnClickedEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(InputEndTurn{});
        });

    _buttonView->GetDrawCardEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(InputDrawPileClick{});

            RefreshViews();
        });

    _buttonView->GetDiscardedCardEvent().Subscribe(
        [this]()
        {
            if (_currentRound)
                _currentRound->HandleInput(InputDiscardPileClick{});

            RefreshViews();
        });

    _playerView->GetCardReleasedEvent().Subscribe(
        [this](const int cardIndex, const QPointF centerPos)
        {
            if (!_currentRound)
                return;

            if (_buttonView->IsInsideDiscardPile(centerPos))
            {
                qDebug() << "card is inside dicard pile";
                _currentRound->HandleInput(InputHandCardPlay{cardIndex});
            }
            else
            {
                qDebug() << "card is not inside dicard pile, reset player view";
            }

            RefreshViews();
        });
}
