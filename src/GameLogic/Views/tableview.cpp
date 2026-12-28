#include "tableview.h"

#include "src/Drawing/Widgets/drawingwidget.h"
#include "src/Drawing/Entities/IDrawingEntity.h"
#include "src/Utils/datapreloader.h"
#include "src/Utils/assets.h"

#include <QDebug>
#include <QRectF>

TableView::TableView(
    DrawingWidget* drawingWidget,
    DataPreloader& dataPreloader)
    : _drawingWidget(drawingWidget)
    , _dataPreloader(dataPreloader)
{
    if (_drawingWidget)
    {
        _drawingWidget->GetEntityPressedEvent().Subscribe(
            [this](std::shared_ptr<IDrawingEntity> entity)
            {
                OnEntityPressed(entity);
            });

        _drawingWidget->GetEntityReleasedEvent().Subscribe(
            [this](std::shared_ptr<IDrawingEntity> entity)
            {
                OnEntityReleased(entity);
            });
    }
}

TableView::~TableView()
{
    Clear();
}

void TableView::Clear()
{
    if (_drawingWidget)
    {
        for (const auto& entity : _entities)
            _drawingWidget->RemoveEntity(entity);
    }

    _entities.clear();
    _endTurnButtonId = 0;
    _drawCardId = 0;
    _discardedCardId = 0;
}

void TableView::Show(Round& round)
{
    Clear();

    if (!_drawingWidget)
        return;

    const auto buttonsImages = _dataPreloader.GetPreloadedImages(Assets::Buttons::kGroup);
    if (buttonsImages.empty())
        return;

    const auto endTurnImage = buttonsImages[Assets::Buttons::kEndTurn];
    const auto noCardsImage = buttonsImages[Assets::Buttons::kNoCards];
    const auto backCardImage = buttonsImages[Assets::Buttons::kBackCard];

    auto endTurnButton = _drawingWidget->CreateImageEntity(endTurnImage, 0, 5, 1, 1);
    if (endTurnButton)
    {
        endTurnButton->SetClickable(true);
        _endTurnButtonId = endTurnButton->GetId();
        _entities.push_back(std::move(endTurnButton));
    }

    const auto cardImages = _dataPreloader.GetPreloadedImages(Assets::Cards::kGroup);
    if (cardImages.empty())
        return;

    int discardIndex = round.GetTopDiscardCardIndex();
    auto discardImage = discardIndex == -1
        ? noCardsImage
        : cardImages[discardIndex];

    auto discardButton = _drawingWidget->CreateImageEntity(discardImage, 8.5, 1, 2, 3);
    if (discardButton)
    {
        discardButton->SetClickable(true);
        _discardedCardId = discardButton->GetId();
        _entities.push_back(std::move(discardButton));
    }

    auto drawImages = round.GetTopDrawCardIndex() == -1
        ? noCardsImage
        : backCardImage;

    auto drawButton = _drawingWidget->CreateImageEntity(drawImages, 5.5, 1, 2, 3);
    if (drawButton)
    {
        drawButton->SetClickable(true);
        _drawCardId = drawButton->GetId();
        _entities.push_back(std::move(drawButton));
    }
}

bool TableView::IsInsideDiscardPile(const QPointF& pos) const
{
    if (!_drawingWidget || _discardedCardId == 0)
        return false;

    const auto discardEntity = _drawingWidget->GetEntity(_discardedCardId);
    if (!discardEntity)
        return false;

    const QRectF discardRect(
        discardEntity->GetPosX(),
        discardEntity->GetPosY(),
        discardEntity->GetSizeX(),
        discardEntity->GetSizeY());

    return discardRect.contains(pos);
}

void TableView::OnEntityPressed(std::shared_ptr<IDrawingEntity> entity)
{
    qDebug() << entity->GetId() << " is pressed";
    entity->HighlightBorders(Qt::yellow);
}

void TableView::OnEntityReleased(std::shared_ptr<IDrawingEntity> entity)
{
    qDebug() << entity->GetId() << " is released";
    entity->ResetHighlightedBorders();

    const auto clickedId = entity->GetId();

    if (_endTurnButtonId == clickedId)
    {
        qDebug() << "end button clicked";
        _endTurnClickedEvent.Fire();
    }

    if (_drawCardId == clickedId)
    {
        qDebug() << "draw card clicked";
        _drawCardEvent.Fire();
    }

    if (_discardedCardId == clickedId)
    {
        qDebug() << "discarded clicked";
        _discardedCardEvent.Fire();
    }
}
