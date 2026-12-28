#ifndef GAME_H
#define GAME_H

#include "src/GameLogic/Core/round.h"
#include "src/GameLogic/Views/enemyview.h"
#include "src/GameLogic/Views/hudview.h"
#include "src/GameLogic/Views/playerview.h"
#include "src/GameLogic/Views/tableview.h"

#include <optional>

class DrawingWidget;
class DataPreloader;

class Game
{
public:
    Game(
        int numberOfPlayers,
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);
    ~Game();

    void StartNewRound();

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
};

#endif // GAME_H
