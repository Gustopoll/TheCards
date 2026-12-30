#ifndef MAINMENUSCREEN_H
#define MAINMENUSCREEN_H

#include "src/Screens/screenmanager.h"

#include "src/Utils/datapreloader.h"

#include <QWidget>

namespace Ui {
class MainMenuScreen;
}

class MainMenuScreen : public ScreenWidget
{
    Q_OBJECT

public:
    explicit MainMenuScreen(
        ScreenManager& screenManager,
        DataPreloader& dataPreloader,
        QWidget* parent = nullptr);
    ~MainMenuScreen() override;

    void OnScreenActive() override;
    void OnScreenInactive() override;

private slots:
    void on_buttonCreateGame_clicked();
    void on_buttonSettings_clicked();
    void on_buttonExit_clicked();
    void on_tableServers_cellClicked(int row, int column);

private:
    Ui::MainMenuScreen* ui;
    ScreenManager& _screenManager;
    DataPreloader& _dataPreloader;
};

#endif // MAINMENUSCREEN_H
