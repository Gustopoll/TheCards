#ifndef PAUSESCREEN_H
#define PAUSESCREEN_H

#include "src/Utils/eventhandler.h"

#include <QWidget>

namespace Ui {
class PauseScreen;
}

class PauseScreen : public QWidget
{
    Q_OBJECT

public:
    using ActionEvent = EventHandler<>;

    explicit PauseScreen(QWidget* parent = nullptr);
    ~PauseScreen() override;

    ActionEvent::Subscriber& GetContinueClickedEvent()
    {
        return _continueClickedEvent.GetSubscriber();
    }

    ActionEvent::Subscriber& GetSettingsClickedEvent()
    {
        return _settingsClickedEvent.GetSubscriber();
    }

    ActionEvent::Subscriber& GetEndGameClickedEvent()
    {
        return _endGameClickedEvent.GetSubscriber();
    }

private slots:
    void on_buttonContinue_clicked();
    void on_buttonSettings_clicked();
    void on_buttonEndGame_clicked();

private:
    Ui::PauseScreen* ui;

    ActionEvent _continueClickedEvent;
    ActionEvent _settingsClickedEvent;
    ActionEvent _endGameClickedEvent;
};

#endif // PAUSESCREEN_H
