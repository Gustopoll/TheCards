#include "buttonview.h"

#include "src/Drawing/Widgets/drawingwidget.h"
#include "src/Drawing/Entities/IDrawingEntity.h"
#include "src/Utils/datapreloader.h"
#include "src/Utils/assets.h"

#include <QDebug>

ButtonView::ButtonView(
    DrawingWidget* drawingWidget,
    DataPreloader& dataPreloader)
    : _drawingWidget(drawingWidget)
    , _dataPreloader(dataPreloader)
{
}

void ButtonView::Show()
{
    const auto buttonsImages = _dataPreloader.GetPreloadedImages(Assets::Buttons::kGroup);
    if (buttonsImages.empty())
        return;

    const auto endTurnImage = buttonsImages[Assets::Buttons::kEndTurn];
    const auto noCardsImage = buttonsImages[Assets::Buttons::kNoCards];
    const auto backCardImage = buttonsImages[Assets::Buttons::kBackCard];

    auto endTurnButton = _drawingWidget->CreateImageEntity(endTurnImage, 0, 5, 1, 1);
    if (endTurnButton)
        endTurnButton->SetClickable(true);

    auto noCardsButton = _drawingWidget->CreateImageEntity(noCardsImage, 8.5, 1, 2, 3);
    if (noCardsButton)
        noCardsButton->SetClickable(true);

    auto backCardButton = _drawingWidget->CreateImageEntity(backCardImage, 5.5, 1, 2, 3);
    if (backCardButton)
        backCardButton->SetClickable(true);
}

void ButtonView::OnEntityPressed(std::shared_ptr<IDrawingEntity> entity)
{
    qDebug() << entity->GetId() << " is pressed";
    entity->HighlightBorders(Qt::yellow);
}

void ButtonView::OnEntityReleased(std::shared_ptr<IDrawingEntity> entity)
{
    qDebug() << entity->GetId() << " is released";
    entity->ResetHighlightedBorders();
}
