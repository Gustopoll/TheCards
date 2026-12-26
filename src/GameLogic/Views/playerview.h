#ifndef PLAYERVIEW_H
#define PLAYERVIEW_H

#include "src/GameLogic/Models/card.h"

#include <QImage>

#include <memory>
#include <span>
#include <vector>

class DrawingWidget;
class DataPreloader;
class IDrawingEntity;

class PlayerView
{
public:
    PlayerView(
        DrawingWidget* drawingWidget,
        DataPreloader& dataPreloader);
    ~PlayerView();

    void Show(std::span<const Card> cards);

private:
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
};

#endif // PLAYERVIEW_H
