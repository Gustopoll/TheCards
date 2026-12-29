#include "gamescreen.h"
#include "pausescreen.h"
#include "roundendscreen.h"
#include "src/Utils/assets.h"
#include "ui_gamescreen.h"

#include <QGraphicsColorizeEffect>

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

    setFocusPolicy(Qt::StrongFocus);
    SetupPauseScreen();
    SetupRoundEndScreen();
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

    if (!_game)
    {
        _game.emplace(5, ui->drawingWidget, _dataPreloader);
        _game->GetRoundEndedEvent().Subscribe(
            [this](const std::string& loserName)
            {
                if (_pauseScreen && _pauseScreen->isVisible())
                {
                    _pauseScreen->hide();
                }

                SetBackgroundGrayedOut(true);
                _roundEndScreen->SetLoserName(QString::fromStdString(loserName));
                _roundEndScreen->setGeometry(rect());
                _roundEndScreen->show();
                _roundEndScreen->raise();
            });
    }

    setFocus();
}

void GameScreen::OnScreenInactive()
{
}

void GameScreen::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
    {
        if (_roundEndScreen && _roundEndScreen->isVisible())
        {
            event->accept();
            return;
        }

        TogglePauseScreen();
        event->accept();
        return;
    }

    ScreenWidget::keyPressEvent(event);
}

void GameScreen::resizeEvent(QResizeEvent* event)
{
    ScreenWidget::resizeEvent(event);

    if (_pauseScreen)
    {
        _pauseScreen->setGeometry(rect());
    }

    if (_roundEndScreen)
    {
        _roundEndScreen->setGeometry(rect());
    }
}

void GameScreen::SetupPauseScreen()
{
    _pauseScreen = new PauseScreen(this);
    _pauseScreen->setGeometry(rect());
    _pauseScreen->hide();

    _pauseScreen->GetContinueClickedEvent().Subscribe(
        [this]()
        {
            _pauseScreen->hide();
            SetBackgroundGrayedOut(false);
            setFocus();
        });

    _pauseScreen->GetSettingsClickedEvent().Subscribe(
        [this]()
        {
            _screenManager.ShowScreen(ScreenState::Settings);
        });

    _pauseScreen->GetEndGameClickedEvent().Subscribe(
        [this]()
        {
            _pauseScreen->hide();
            SetBackgroundGrayedOut(false);
            _game.reset();
            _screenManager.ShowScreen(ScreenState::MainMenu);
        });
}

void GameScreen::SetupRoundEndScreen()
{
    _roundEndScreen = new RoundEndScreen(this);
    _roundEndScreen->setGeometry(rect());
    _roundEndScreen->hide();

    _roundEndScreen->GetContinueClickedEvent().Subscribe(
        [this]()
        {
            _roundEndScreen->hide();
            SetBackgroundGrayedOut(false);
            if (_game)
            {
                _game->StartNewRound();
            }
            setFocus();
        });

    _roundEndScreen->GetExitClickedEvent().Subscribe(
        [this]()
        {
            _roundEndScreen->hide();
            SetBackgroundGrayedOut(false);
            _game.reset();
            _screenManager.ShowScreen(ScreenState::MainMenu);
        });
}

void GameScreen::TogglePauseScreen()
{
    if (!_pauseScreen)
        return;

    if (_pauseScreen->isVisible())
    {
        _pauseScreen->hide();
        SetBackgroundGrayedOut(false);
        setFocus();
    }
    else
    {
        SetBackgroundGrayedOut(true);
        _pauseScreen->setGeometry(rect());
        _pauseScreen->show();
        _pauseScreen->raise();
    }
}

void GameScreen::SetBackgroundGrayedOut(bool grayedOut)
{
    if (grayedOut)
    {
        auto* colorize = new QGraphicsColorizeEffect(ui->drawingWidget);
        colorize->setColor(QColor(90, 90, 90));
        colorize->setStrength(0.85);
        ui->drawingWidget->setGraphicsEffect(colorize);
    }
    else
    {
        ui->drawingWidget->setGraphicsEffect(nullptr);
    }
}

void GameScreen::on_pushButton_clicked()
{
    _screenManager.ShowScreen(ScreenState::Settings);
}
