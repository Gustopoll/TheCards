#include "playerview.h"

#include "src/Drawing/Widgets/drawingwidget.h"
#include "src/Drawing/Entities/IDrawingEntity.h"
#include "src/Utils/datapreloader.h"
#include "src/Utils/assets.h"
#include <_mingw_mac.h>

PlayerView::PlayerView(
    DrawingWidget* drawingWidget,
    DataPreloader& dataPreloader)
    : _drawingWidget(drawingWidget)
    , _dataPreloader(dataPreloader)
    , _cardImages(_dataPreloader.GetPreloadedImages(Assets::Cards::kGroup))
{
    if (_drawingWidget)
    {
        _drawingWidget->GetEntityReleasedEvent().Subscribe(
            [this](std::shared_ptr<IDrawingEntity> entity)
            {
                OnEntityReleased(entity);
            });
    }
}

PlayerView::~PlayerView()
{
    ClearCards();
}

void PlayerView::Show(const Player& player)
{
    ClearCards();

    if (!_drawingWidget || _cardImages.empty())
        return;

    const auto& cards = player.GetCards();
    if (cards.empty())
        return;

    std::vector<std::shared_ptr<QImage>> images;
    images.reserve(cards.size());
    for (const auto& card : cards)
    {
        const int index = card.GetImageIndex();
        if (index >= 0 && index < static_cast<int>(_cardImages.size()))
            images.push_back(_cardImages[index]);
    }

    if (images.empty())
        return;

    const auto blockCount = _drawingWidget->GetBlockCount();

    const uint32_t countCards = static_cast<uint32_t>(images.size());
    const float cardWidth = 2.0f;
    const float cardHeight = 3.0f;
    const float spacing = -1.2f;
    const float centerX = blockCount.first / 2.0f;

    const float step = cardWidth + spacing;
    const float totalWidth = countCards * step - spacing;

    const float startX = centerX + totalWidth / 2.0f - cardWidth;
    const float startY = blockCount.second - 4;

    ShowCards(images, startX, startY, cardWidth, cardHeight, step);
}

void PlayerView::OnEntityReleased(const std::shared_ptr<IDrawingEntity>& entity)
{
    if (!entity)
        return;

    for (std::size_t i = 0; i < _cardEntities.size(); ++i)
    {
        if (_cardEntities[i] && _cardEntities[i]->GetId() == entity->GetId())
        {
            // _cardEntities is populated 1:1 from the player's hand in Show(),
            // so index `i` matches the card index in Round/Player.
            _cardReleasedEvent.Fire(static_cast<int>(i), entity->GetCenterPosition());
            return;
        }
    }
}

void PlayerView::ClearCards()
{
    if (!_drawingWidget)
    {
        _cardEntities.clear();
        return;
    }

    for (const auto& entity : _cardEntities)
        _drawingWidget->RemoveEntity(entity);

    _cardEntities.clear();
}

void PlayerView::ShowCards(
    const std::vector<std::shared_ptr<QImage>>& cards,
    const float startPosX,
    const float startPosY,
    const float cardWidth,
    const float cardHeight,
    const float step)
{
    if (!_drawingWidget)
        return;

    for (uint32_t i = 0; i < cards.size(); ++i)
    {
        float x = startPosX - i * step;
        const auto card = _drawingWidget->CreateImageEntity(cards[i], x, startPosY, cardWidth, cardHeight);
        if (card)
        {
            card->SetMovable(true);
            _cardEntities.push_back(card);
        }
    }
}
