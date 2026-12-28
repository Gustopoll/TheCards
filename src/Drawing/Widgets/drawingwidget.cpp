#include "drawingwidget.h"

#include <QPaintEvent>
#include <QPainter>

#include <algorithm>
#include <cassert>
#include <utility>

DrawingWidget::DrawingWidget(QWidget* parent)
    : QWidget(parent)
{
}

void DrawingWidget::Initialize(const uint32_t maxSizeX, const uint32_t maxSizeY)
{
    _maxSizeX = maxSizeX;
    _maxSizeY = maxSizeY;
    _isInitialized = true;
    RecalculateLayout();
}

template<typename EntityT, typename... Args>
std::shared_ptr<EntityT> DrawingWidget::CreateAndRegisterEntity(Args&&... args)
{
    if (!_isInitialized)
    {
        assert(false && "Entity is created before the widget is initialized.");
        return nullptr;
    }

    auto entity = std::make_shared<EntityT>(std::forward<Args>(args)...);
    RegisterEntity(entity);
    return entity;
}

void DrawingWidget::RegisterEntity(const std::shared_ptr<IDrawingEntity>& entity)
{
    entity->GetChangedEvent().Subscribe(
        [this](IDrawingEntity* /*entity*/, const bool affectsOrder)
        {
            if (affectsOrder)
                _isOrderDirty = true;
            update();
        });

    const auto id = entity->GetId();
    _entities[id] = entity;
    _orderedEntities.push_back(entity);
    _isOrderDirty = true;
    update();
}

std::shared_ptr<ImageEntity> DrawingWidget::CreateImageEntity(
    std::shared_ptr<QImage> image,
    const float x,
    const float y,
    const float sizeX,
    const float sizeY)
{
    return CreateAndRegisterEntity<ImageEntity>(std::move(image), x, y, sizeX, sizeY);
}

std::shared_ptr<TextEntity> DrawingWidget::CreateTextEntity(
    const QString& text,
    const float x,
    const float y,
    const float fontSize,
    const QColor& color)
{
    return CreateAndRegisterEntity<TextEntity>(text, x, y, fontSize, color);
}

bool DrawingWidget::RemoveEntity(const std::shared_ptr<IDrawingEntity>& entity)
{
    return entity ? RemoveEntity(entity->GetId()) : false;
}

bool DrawingWidget::RemoveEntity(const uint32_t id)
{
    auto it = _entities.find(id);
    if (it == _entities.end())
        return false;

    for (auto clickedIt = _clickedEntities.begin(); clickedIt != _clickedEntities.end();)
    {
        if (clickedIt->second.entity && clickedIt->second.entity->GetId() == id)
            clickedIt = _clickedEntities.erase(clickedIt);
        else
            ++clickedIt;
    }

    _entities.erase(it);

    std::erase_if(
        _orderedEntities,
        [id](const auto& entity)
        {
            return entity->GetId() == id;
        });

    update();
    return true;
}

void DrawingWidget::ClearEntities()
{
    if (!_isInitialized)
        return;

    _clickedEntities.clear();
    _entities.clear();
    _orderedEntities.clear();
    _isOrderDirty = false;
    update();
}

std::shared_ptr<IDrawingEntity> DrawingWidget::GetEntity(const uint32_t id) const
{
    const auto it = _entities.find(id);
    if (it == _entities.end())
        return nullptr;

    return it->second;
}

void DrawingWidget::BringEntityToFront(const std::shared_ptr<IDrawingEntity>& entity)
{
    if (!entity || _orderedEntities.empty())
        return;

    int maxZ = 0;
    for (const auto& item : _orderedEntities)
    {
        maxZ = std::max(maxZ, item->GetZIndex());
    }

    entity->SetZIndex(maxZ + 1);
}

void DrawingWidget::BringEntityToFront(const uint32_t id)
{
    BringEntityToFront(GetEntity(id));
}

void DrawingWidget::SendEntityToBack(const std::shared_ptr<IDrawingEntity>& entity)
{
    if (!entity || _orderedEntities.empty())
        return;

    int minZ = 0;
    for (const auto& item : _orderedEntities)
    {
        minZ = std::min(minZ, item->GetZIndex());
    }

    entity->SetZIndex(minZ - 1);
}

void DrawingWidget::SendEntityToBack(const uint32_t id)
{
    SendEntityToBack(GetEntity(id));
}

void DrawingWidget::RecalculateLayout()
{
    if (!_isInitialized || _maxSizeX == 0 || _maxSizeY == 0)
        return;

    const float x = width() / static_cast<float>(_maxSizeX);
    const float y = height() / static_cast<float>(_maxSizeY);

    const auto oneBlock = std::min(x, y);
    _currentSizeX = oneBlock;
    _currentSizeY = oneBlock;

    _currentOffsetX = (width() - oneBlock * _maxSizeX) * 0.5f;
    _currentOffsetY = (height() - oneBlock * _maxSizeY) * 0.5f;
}

void DrawingWidget::EnsureEntitiesSorted()
{
    if (!_isOrderDirty)
        return;

    std::ranges::stable_sort(
        _orderedEntities,
        [](const auto& a, const auto& b)
        {
            return a->GetZIndex() < b->GetZIndex();
        });

    _isOrderDirty = false;
}

void DrawingWidget::ShowGrid(const bool enable)
{
    if (!_isInitialized)
        return;

    _showGrid = enable;
    update();
}

void DrawingWidget::paintEvent(QPaintEvent* event)
{
    if (!_isInitialized)
        return;

    event->accept();

    EnsureEntitiesSorted();

    const QPen defaultPen;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    if (_background)
        painter.drawImage(rect(), *_background);

    if (_showGrid)
    {
        painter.setPen(defaultPen);
        for (uint32_t y = 0; y < _maxSizeY; ++y)
        {
            for (uint32_t x = 0; x < _maxSizeX; ++x)
            {
                const QPointF pos = ConvertBlockToPixels(static_cast<float>(x), static_cast<float>(y));
                painter.drawRect(QRectF(pos.x(), pos.y(), _currentSizeX, _currentSizeY));
            }
        }
    }

    for (const auto& item : _orderedEntities)
    {
        if (!item->IsVisible())
            continue;

        const QPointF pos = ConvertBlockToPixels(item->GetPosX(), item->GetPosY());
        const QRectF targetRect(
            pos.x(),
            pos.y(),
            _currentSizeX * item->GetSizeX(),
            _currentSizeY * item->GetSizeY());

        const float opacity = item->GetOpacity();
        const bool hasCustomOpacity = (opacity < 1.0f);
        if (hasCustomOpacity)
        {
            painter.setOpacity(opacity);
        }

        item->Draw(painter, targetRect, _currentSizeX);
        painter.setPen(defaultPen);

        if (item->IsHighlighted())
        {
            QPen pen;
            pen.setColor(item->GetHighlightColor());
            pen.setWidthF(std::max(1.0f, _currentSizeX / 10.0f));
            painter.setPen(pen);
            painter.drawRect(targetRect);
            painter.setPen(defaultPen);
        }

        if (hasCustomOpacity)
        {
            painter.setOpacity(1.0f);
        }
    }
}

void DrawingWidget::resizeEvent(QResizeEvent* event)
{
    if (!_isInitialized)
        return;

    event->accept();
    RecalculateLayout();
}

void DrawingWidget::mousePressEvent(QMouseEvent* event)
{
    if (!_isInitialized)
        return;

    const auto clickedEntity = GetEntityByPosition(event->pos());
    if (!clickedEntity)
        return;

    const auto [clickedBlockX, clickedBlockY] = ConvertPixelsToBlock(event->pos());

    _clickedEntities[event->button()] = ClickedData{
        clickedBlockX - clickedEntity->GetPosX(),
        clickedBlockY - clickedEntity->GetPosY(),
        clickedEntity
    };

    if (clickedEntity->IsMovable() && event->button() == Qt::LeftButton)
    {
        BringEntityToFront(clickedEntity);
    }

    if (clickedEntity->IsClickable())
    {
        _entityPressedEvent.Fire(clickedEntity);
    }
}

void DrawingWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (!_isInitialized)
        return;

    const auto item = _clickedEntities.find(event->button());
    if (item == _clickedEntities.end())
        return;

    const auto entity = item->second.entity;
    _clickedEntities.erase(item);

    if (entity && (entity->IsClickable() || entity->IsMovable()))
    {
        _entityReleasedEvent.Fire(entity);
    }
}

void DrawingWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (!_isInitialized)
        return;

    const auto item = _clickedEntities.find(Qt::MouseButton::LeftButton);
    if (item == _clickedEntities.end())
        return;

    auto& clickedData = item->second;
    if (!clickedData.entity || !clickedData.entity->IsMovable())
        return;

    const auto [posX, posY] = ConvertPixelsToBlock(event->pos());
    clickedData.entity->SetPos(posX - clickedData.clickedOffsetX, posY - clickedData.clickedOffsetY);
}

std::shared_ptr<IDrawingEntity> DrawingWidget::GetEntityByPosition(const QPoint& position)
{
    EnsureEntitiesSorted();

    // Iterate backwards (from highest Z-index / top-most to lowest / bottom-most)
    for (auto it = _orderedEntities.rbegin(); it != _orderedEntities.rend(); ++it)
    {
        const auto& entity = *it;
        if (!entity->IsInteractive())
            continue;

        if (IsPositionInsideEntity(entity, position))
            return entity;
    }

    return nullptr;
}

bool DrawingWidget::IsPositionInsideEntity(const std::shared_ptr<IDrawingEntity>& entity, const QPoint& position) const
{
    const QPointF entityPos = ConvertBlockToPixels(entity->GetPosX(), entity->GetPosY());
    const float entityMaxX = entityPos.x() + _currentSizeX * entity->GetSizeX();
    const float entityMaxY = entityPos.y() + _currentSizeY * entity->GetSizeY();

    if (entityPos.x() > position.x() || entityMaxX < position.x())
        return false;

    if (entityPos.y() > position.y() || entityMaxY < position.y())
        return false;

    return true;
}

QPointF DrawingWidget::ConvertBlockToPixels(const float x, const float y) const
{
    const float pixelsX = x * _currentSizeX + _currentOffsetX;
    const float pixelsY = y * _currentSizeY + _currentOffsetY;
    return {pixelsX, pixelsY};
}

std::pair<float, float> DrawingWidget::ConvertPixelsToBlock(const QPoint& position) const
{
    if (_currentSizeX <= 0.0f || _currentSizeY <= 0.0f)
        return {0.0f, 0.0f};

    const float blockX = (position.x() - _currentOffsetX) / _currentSizeX;
    const float blockY = (position.y() - _currentOffsetY) / _currentSizeY;
    return {blockX, blockY};
}
