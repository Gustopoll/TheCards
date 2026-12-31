#include "enemyview.h"

#include "src/Drawing/Entities/IDrawingEntity.h"
#include "src/Drawing/Widgets/drawingwidget.h"
#include "src/Utils/datapreloader.h"
#include "src/Utils/assets.h"

EnemyView::EnemyView(
    DrawingWidget* drawingWidget,
    DataPreloader& dataPreloader)
    : _drawingWidget(drawingWidget)
    , _dataPreloader(dataPreloader)
{
}

EnemyView::~EnemyView()
{
    Clear();
}

void EnemyView::Clear()
{
    if (!_drawingWidget)
    {
        _entities.clear();
        return;
    }

    for (const auto& entity : _entities)
        _drawingWidget->RemoveEntity(entity);

    _entities.clear();
}

void EnemyView::Show(const std::vector<Enemy>& enemies)
{
    Clear();

    if (!_drawingWidget)
        return;

    const size_t count = std::min(enemies.size(), _slots.size());
    if (count == 0)
        return;

    const auto buttonsImages = _dataPreloader.GetPreloadedImages(Assets::Buttons::kGroup);
    if (buttonsImages.empty())
        return;

    const auto& backCardImage = buttonsImages[Assets::Buttons::kBackCard];

    for (size_t i = 0; i < count; ++i)
    {
        const auto& slot = _slots[i];
        const auto& enemy = enemies[i];
        ShowEnemy(slot, enemy, backCardImage);
    }
}

void EnemyView::ShowEnemy(
    const Slot& slot,
    const Enemy& enemy,
    const std::shared_ptr<QImage>& backCardImage)
{
    if (!_drawingWidget)
        return;

    const float slotWidth = 4;
    const auto backgrounds = _dataPreloader.GetPreloadedImages(Assets::Backgrounds::kGroup);
    if (!backgrounds.empty())
    {
        float posX = slot.reverseDirection
            ? slot.x - slotWidth - 0.3
            : slot.x - 0.6;
        float posY = slot.reverseDirection
            ? slot.y - 0.75
            : slot.y - 0.75;

        if (auto bg = _drawingWidget->CreateImageEntity(backgrounds[Assets::Backgrounds::kEnemyBackground], posX, posY, 5, 2))
        {
            if (enemy.highlight)
                bg->HighlightBorders(Qt::yellow);

            if (enemy.finished)
                bg->SetOpacity(0.4f);

            _entities.push_back(std::move(bg));
        }
    }

    float cardWidth = 0.5f;
    float cardHeight = 0.75f;
    float spacing = 0.25f;
    float rowSpacing = 0.37f;

    float step = slot.reverseDirection
         ? (cardWidth - spacing) * -1.0f
         : spacing;

    const uint32_t cardsPerRow = 16;

    for (uint32_t i = 0; i < enemy.countCards; ++i)
    {
        uint32_t row = i / cardsPerRow;
        uint32_t col = i % cardsPerRow;

        float x = slot.x + col * step;
        float y = slot.y + row * rowSpacing;

        if (auto card = _drawingWidget->CreateImageEntity(
            backCardImage,
            x,
            y,
            cardWidth,
            cardHeight))
        {
            _entities.push_back(std::move(card));
        }
    }

    float textPosX = slot.reverseDirection
        ? slot.x - slotWidth + 0.3
        : slot.x;

    if (auto nameText = _drawingWidget->CreateTextEntity(enemy.name, textPosX, slot.y - 0.35, 0.25, enemy.finished ? Qt::gray : Qt::blue))
        _entities.push_back(std::move(nameText));
}
