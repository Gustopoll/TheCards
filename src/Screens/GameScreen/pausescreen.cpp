#include "pausescreen.h"
#include "ui_pausescreen.h"
#include "src/Screens/stylesheetcontroller.h"

PauseScreen::PauseScreen(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::PauseScreen)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    StyleSheetController styleSheetController;
    const auto style = styleSheetController.GetStyleSheet(kStylePauseScreenPath);
    if (!style.isEmpty())
    {
        setStyleSheet(style);
    }
}

PauseScreen::~PauseScreen()
{
    delete ui;
}

void PauseScreen::on_buttonContinue_clicked()
{
    _continueClickedEvent.Fire();
}

void PauseScreen::on_buttonSettings_clicked()
{
    _settingsClickedEvent.Fire();
}

void PauseScreen::on_buttonEndGame_clicked()
{
    _endGameClickedEvent.Fire();
}
