#include "mainmenuscreen.h"
#include "ui_mainmenuscreen.h"
#include "src/Screens/stylesheetcontroller.h"
#include "src/Utils/assets.h"

#include <QHeaderView>
#include <QPixmap>

MainMenuScreen::MainMenuScreen(
    ScreenManager& screenManager,
    DataPreloader& dataPreloader,
    QWidget* parent)
    : ScreenWidget(parent)
    , ui(new Ui::MainMenuScreen)
    , _screenManager(screenManager)
    , _dataPreloader(dataPreloader)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    ui->tableServers->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tableServers->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->tableServers->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    ui->labelLogo->setText(QString());
    ui->labelLogo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    ui->labelLogo->setMinimumSize(0, 0);
    ui->labelLogo->setScaledContents(true);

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
    if (ui->labelLogo->pixmap().isNull())
    {
        const auto logos = _dataPreloader.GetPreloadedImages(Assets::Logo::kGroup);
        if (!logos.empty() && logos[Assets::Logo::kLogo])
        {
            ui->labelLogo->setPixmap(QPixmap::fromImage(*logos[Assets::Logo::kLogo]));
        }
    }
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

void MainMenuScreen::on_buttonExit_clicked()
{
    qApp->quit();
}

void MainMenuScreen::on_tableServers_cellClicked(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
}
