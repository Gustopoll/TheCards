#include "mainmenuscreen.h"
#include "ui_mainmenuscreen.h"
#include "src/Screens/stylesheetcontroller.h"

#include <QHeaderView>

MainMenuScreen::MainMenuScreen(
    ScreenManager& screenManager,
    QWidget* parent)
    : ScreenWidget(parent)
    , ui(new Ui::MainMenuScreen)
    , _screenManager(screenManager)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    ui->tableServers->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tableServers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->tableServers->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    StyleSheetController styleSheetController;
    const auto style = styleSheetController.GetStyleSheet(kStyleMainMenuScreenPath);
    if (!style.isEmpty())
    {
        setStyleSheet(style);
    }
}

MainMenuScreen::~MainMenuScreen()
{
    delete ui;
}

void MainMenuScreen::OnScreenActive()
{
}

void MainMenuScreen::OnScreenInactive()
{
}

void MainMenuScreen::on_buttonCreateGame_clicked()
{
    _screenManager.ShowScreen(ScreenState::Game);
}

void MainMenuScreen::on_buttonSettings_clicked()
{
}

void MainMenuScreen::on_tableServers_cellClicked(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
}
