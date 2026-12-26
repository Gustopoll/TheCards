#ifndef BUTTONVIEW_H
#define BUTTONVIEW_H

#include "src/Utils/eventhandler.h"
#include "src/GameLogic/Core/round.h"

#include <QPointF>

#include <memory>

class DrawingWidget;
class IDrawingEntity;
class DataPreloader;

class ButtonView
{
public:
    using EndTurnClickedEvent = EventHandler<>;
    using DrawCardEvent = EventHandler<>;
    using DiscardedCardEvent = EventHandler<>;

    ButtonView(
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);

    void Show(Round& round);
    bool IsInsideDiscardPile(const QPointF& pos) const;

    void OnEntityPressed(std::shared_ptr<IDrawingEntity> entity);
    void OnEntityReleased(std::shared_ptr<IDrawingEntity> entity);

    EndTurnClickedEvent::Subscriber& GetEndTurnClickedEvent()
    {
        return _endTurnClickedEvent.GetSubscriber();
    }

    DrawCardEvent::Subscriber& GetDrawCardEvent()
    {
        return _drawCardEvent.GetSubscriber();
    }

    DiscardedCardEvent::Subscriber& GetDiscardedCardEvent()
    {
        return _discardedCardEvent.GetSubscriber();
    }
private:
    DrawingWidget* _drawingWidget;
    DataPreloader& _dataPreloader;

    uint32_t _endTurnButtonId = 0;
    uint32_t _drawCardId = 0;
    uint32_t _discardedCardId = 0;

    EndTurnClickedEvent _endTurnClickedEvent;
    DrawCardEvent _drawCardEvent;
    DiscardedCardEvent _discardedCardEvent;
};

#endif // BUTTONVIEW_H
