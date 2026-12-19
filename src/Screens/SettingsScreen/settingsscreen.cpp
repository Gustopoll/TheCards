#include "settingsscreen.h"
#include "ui_settingsscreen.h"

#include "src/Settings/settings.h"

#include <QScreen>

SettingsScreen::SettingsScreen(
    ScreenManager& screenManager,
    Settings::SettingsManager& settings,
    QWidget *parent)
    : ScreenWidget(parent)
    , ui(new Ui::SettingsScreen)
    , _screenManager(screenManager)
    , _settings(settings)
    , _parent(parent)
{
    ui->setupUi(this);
}

SettingsScreen::~SettingsScreen()
{
    delete ui;
}

void SettingsScreen::OnScreenActive()
{
    ui->serverPort->setText(QString::fromStdString(_settings.GetValue(Settings::Network::kServerPort)));
    ui->checkBoxFullscreen->setChecked(_settings.GetValue(Settings::General::kFullscreen) == "true");
}

void SettingsScreen::OnScreenInactive()
{
    qDebug() << "settings are no longer active";
}

void SettingsScreen::on_pushButton_clicked()
{
    if (!_screenManager.GoBack())
    {
        _screenManager.ShowScreen(ScreenState::Game);
    }
}

void SettingsScreen::on_serverPort_textChanged()
{
    _settings.SetValue(Settings::Network::kServerPort, ui->serverPort->text().toStdString());
}

void SettingsScreen::on_checkBoxFullscreen_checkStateChanged(const Qt::CheckState &arg1)
{
    qDebug() << "checkbox clicked" << arg1;
    if (arg1 == Qt::CheckState::Checked)
    {
        qDebug() << "on";
        ui->checkBoxFullscreen->setText("On");
        _settings.SetValue(Settings::General::kFullscreen, "true");
    }
    else
    {
        qDebug() << "off";
        ui->checkBoxFullscreen->setText("Off");
        _settings.SetValue(Settings::General::kFullscreen, "false");
    }
}
