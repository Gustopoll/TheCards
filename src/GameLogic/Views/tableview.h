#ifndef TABLEVIEW_H
#define TABLEVIEW_H

#include "src/Utils/eventhandler.h"
#include "src/GameLogic/Core/round.h"

#include <QPointF>

#include <memory>
#include <vector>

class DrawingWidget;
class IDrawingEntity;
class DataPreloader;

class TableView
{
public:
    using EndTurnClickedEvent = EventHandler<>;
    using DrawCardEvent = EventHandler<>;
    using DiscardedCardEvent = EventHandler<>;

    TableView(
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);
    ~TableView();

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
    void Clear();

    DrawingWidget* _drawingWidget;
    DataPreloader& _dataPreloader;

    uint32_t _endTurnButtonId = 0;
    uint32_t _drawCardId = 0;
    uint32_t _discardedCardId = 0;
    std::vector<std::shared_ptr<IDrawingEntity>> _entities;

    EndTurnClickedEvent _endTurnClickedEvent;
    DrawCardEvent _drawCardEvent;
    DiscardedCardEvent _discardedCardEvent;
};

#endif // TABLEVIEW_H
