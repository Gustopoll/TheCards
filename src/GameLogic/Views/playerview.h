#ifndef PLAYERVIEW_H
#define PLAYERVIEW_H

#include "src/GameLogic/Models/card.h"
#include "src/Utils/eventhandler.h"

#include <QImage>
#include <QPointF>

#include <memory>
#include <span>
#include <vector>

class DrawingWidget;
class DataPreloader;
class IDrawingEntity;

class PlayerView
{
public:
    using CardReleasedEvent = EventHandler<int, QPointF>;

    PlayerView(
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);
    ~PlayerView();

    void Show(std::span<const Card> cards);

    CardReleasedEvent::Subscriber& GetCardReleasedEvent()
    {
        return _cardReleasedEvent.GetSubscriber();
    }

private:
    void OnEntityReleased(const std::shared_ptr<IDrawingEntity>& entity);
    void ClearCards();

    void ShowCards(
        const std::vector<std::shared_ptr<QImage>>& cards,
        float startPosX,
        float startPosY,
        float cardWidth,
        float cardHeight,
        float step);

    DrawingWidget* _drawingWidget;
    DataPreloader& _dataPreloader;
    std::vector<std::shared_ptr<QImage>> _cardImages;
    std::vector<std::shared_ptr<IDrawingEntity>> _cardEntities;

    CardReleasedEvent _cardReleasedEvent;
};

#endif // PLAYERVIEW_H
