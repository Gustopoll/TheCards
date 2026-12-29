#include "roundendscreen.h"
#include "ui_roundendscreen.h"
#include "src/Screens/stylesheetcontroller.h"

RoundEndScreen::RoundEndScreen(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::RoundEndScreen)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    StyleSheetController styleSheetController;
    const auto style = styleSheetController.GetStyleSheet(kStyleRoundEndScreenPath);
    if (!style.isEmpty())
    {
        setStyleSheet(style);
    }
}

RoundEndScreen::~RoundEndScreen()
{
    delete ui;
}

void RoundEndScreen::SetLoserName(const QString& loserName)
{
    ui->labelMessage->setText(QString("%1 lost this round").arg(loserName));
}

void RoundEndScreen::on_buttonContinue_clicked()
{
    _continueClickedEvent.Fire();
}

void RoundEndScreen::on_buttonExit_clicked()
{
    _exitClickedEvent.Fire();
}
