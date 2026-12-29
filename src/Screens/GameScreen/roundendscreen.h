#ifndef ROUNDENDSCREEN_H
#define ROUNDENDSCREEN_H

#include "src/Utils/eventhandler.h"

#include <QString>
#include <QWidget>

namespace Ui {
class RoundEndScreen;
}

class RoundEndScreen : public QWidget
{
    Q_OBJECT

public:
    using ActionEvent = EventHandler<>;

    explicit RoundEndScreen(QWidget* parent = nullptr);
    ~RoundEndScreen() override;

    void SetLoserName(const QString& loserName);

    ActionEvent::Subscriber& GetContinueClickedEvent()
    {
        return _continueClickedEvent.GetSubscriber();
    }

    ActionEvent::Subscriber& GetExitClickedEvent()
    {
        return _exitClickedEvent.GetSubscriber();
    }

private slots:
    void on_buttonContinue_clicked();
    void on_buttonExit_clicked();

private:
    Ui::RoundEndScreen* ui;

    ActionEvent _continueClickedEvent;
    ActionEvent _exitClickedEvent;
};

#endif // ROUNDENDSCREEN_H
