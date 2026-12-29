#ifndef GAMESCREEN_H
#define GAMESCREEN_H

#include "src/Screens/screenmanager.h"
#include "src/GameLogic/Core/game.h"
#include "src/Utils/datapreloader.h"

#include "src/Screens/GameScreen/pausescreen.h"

#include <QKeyEvent>
#include <QResizeEvent>
#include <QWidget>

class PauseScreen;
class RoundEndScreen;

namespace Ui {
class GameScreen;
}

class GameScreen : public ScreenWidget
{
    Q_OBJECT

public:
    GameScreen(
        ScreenManager& screenManager,
        DataPreloader& dataPreloader,
        QWidget *parent = nullptr);
    ~GameScreen() override;

    void OnScreenActive() override;
    void OnScreenInactive() override;

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void on_pushButton_clicked();

private:
    void SetupPauseScreen();
    void SetupRoundEndScreen();
    void TogglePauseScreen();
    void SetBackgroundGrayedOut(bool grayedOut);

    Ui::GameScreen *ui;

    ScreenManager& _screenManager;
    std::optional<Game> _game;
    PauseScreen* _pauseScreen = nullptr;
    RoundEndScreen* _roundEndScreen = nullptr;

    DataPreloader& _dataPreloader;
    QWidget* _parent;
};

#endif // GAMESCREEN_H
