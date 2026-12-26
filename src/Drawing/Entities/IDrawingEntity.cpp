#include "IDrawingEntity.h"

#include <algorithm>
#include <atomic>

namespace {
std::atomic<uint32_t> GlobalID{1};
}

IDrawingEntity::IDrawingEntity(
    const float x,
    const float y,
    const float sizeX,
    const float sizeY)
    : _posX(x)
    , _posY(y)
    , _sizeX(sizeX)
    , _sizeY(sizeY)
    , _id(GlobalID++)
{
}

void IDrawingEntity::SetPosX(const float posX)
{
    if (_posX == posX)
        return;

    _posX = posX;
    NotifyChanged(false);
}

void IDrawingEntity::SetPosY(const float posY)
{
    if (_posY == posY)
        return;

    _posY = posY;
    NotifyChanged(false);
}

void IDrawingEntity::SetPos(const float posX, const float posY)
{
    if (_posX == posX && _posY == posY)
        return;

    _posX = posX;
    _posY = posY;
    NotifyChanged(false);
}

void IDrawingEntity::SetSizeX(const float sizeX)
{
    if (_sizeX == sizeX)
        return;

    _sizeX = sizeX;
    NotifyChanged(false);
}

void IDrawingEntity::SetSizeY(const float sizeY)
{
    if (_sizeY == sizeY)
        return;

    _sizeY = sizeY;
    NotifyChanged(false);
}

QPointF IDrawingEntity::GetCenterPosition() const
{
    return QPointF(_posX + _sizeX * 0.5f, _posY + _sizeY * 0.5f);
}

void IDrawingEntity::SetSize(const float sizeX, const float sizeY)
{
    if (_sizeX == sizeX && _sizeY == sizeY)
        return;

    _sizeX = sizeX;
    _sizeY = sizeY;
    NotifyChanged(false);
}

void IDrawingEntity::HighlightBorders(const QColor& color)
{
    if (_highlight && _highlightColor == color)
        return;

    _highlight = true;
    _highlightColor = color;
    NotifyChanged(false);
}

void IDrawingEntity::ResetHighlightedBorders()
{
    if (!_highlight)
        return;

    _highlight = false;
    NotifyChanged(false);
}

void IDrawingEntity::SetMovable(const bool movable)
{
    _isMovable = movable;
}

void IDrawingEntity::SetClickable(const bool clickable)
{
    _isClickable = clickable;
}

void IDrawingEntity::SetVisible(const bool visible)
{
    if (_isVisible == visible)
        return;

    _isVisible = visible;
    NotifyChanged(false);
}

void IDrawingEntity::SetZIndex(const int zIndex)
{
    if (_zIndex == zIndex)
        return;

    _zIndex = zIndex;
    NotifyChanged(true);
}

void IDrawingEntity::SetOpacity(const float opacity)
{
    const float clamped = std::clamp(opacity, 0.0f, 1.0f);
    if (_opacity == clamped)
        return;

    _opacity = clamped;
    NotifyChanged(false);
}

void IDrawingEntity::NotifyChanged(const bool affectsOrder)
{
    _changedEvent.Fire(this, affectsOrder);
}
