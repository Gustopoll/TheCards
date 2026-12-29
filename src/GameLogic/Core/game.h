#ifndef GAME_H
#define GAME_H

#include "src/GameLogic/Core/round.h"
#include "src/GameLogic/Views/enemyview.h"
#include "src/GameLogic/Views/hudview.h"
#include "src/GameLogic/Views/playerview.h"
#include "src/GameLogic/Views/tableview.h"
#include "src/Utils/eventhandler.h"

#include <optional>
#include <string>

class DrawingWidget;
class DataPreloader;

class Game
{
public:
    using RoundEndedEvent = EventHandler<std::string>;

    Game(
        int numberOfPlayers,
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);
    ~Game();

    void StartNewRound();

    RoundEndedEvent::Subscriber& GetRoundEndedEvent()
    {
        return _roundEndedEvent.GetSubscriber();
    }

private:

    void RefreshViews();

    void SubscribeToEvents();

    int _numberOfPlayers;
    std::optional<Round> _currentRound;

    std::optional<TableView> _tableView;
    std::optional<EnemyView> _enemyView;
    std::optional<PlayerView> _playerView;
    std::optional<HudView> _hudView;

    DrawingWidget* _drawingWidget;
    DataPreloader& _dataPreloader;

    RoundEndedEvent _roundEndedEvent;
};

#endif // GAME_H
