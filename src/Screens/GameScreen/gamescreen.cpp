#include "gamescreen.h"
#include "src/Utils/assets.h"
#include "ui_gamescreen.h"

#include <QDebug>

GameScreen::GameScreen(
    ScreenManager& screenManager,
    DataPreloader& dataPreloader,
    QWidget *parent)
    : ScreenWidget(parent)
    , ui(new Ui::GameScreen)
    , _screenManager(screenManager)
    , _dataPreloader(dataPreloader)
    , _parent(parent)
{
    ui->setupUi(this);

    ui->drawingWidget->Initialize(16, 9);
    ui->drawingWidget->ShowGrid(false);
}

GameScreen::~GameScreen()
{
    _game.reset();
    delete ui;
}

void GameScreen::OnScreenActive()
{
    auto background = _dataPreloader.GetPreloadedImages(Assets::Backgrounds::kGroup);

    ui->drawingWidget->SetBackgroundImage(background[1]);

    _game.emplace(5, ui->drawingWidget, _dataPreloader);
}

void GameScreen::OnScreenInactive()
{
    _game.reset();
}

void GameScreen::on_pushButton_clicked()
{
    _screenManager.ShowScreen(ScreenState::Settings);
}
