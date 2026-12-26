#ifndef IDRAWINGENTITY_H
#define IDRAWINGENTITY_H

#include "src/Utils/eventhandler.h"

#include <QColor>
#include <QPainter>
#include <QPointF>
#include <QRectF>

#include <cstdint>

class IDrawingEntity
{
public:
    using EntityChangedEvent = EventHandler<IDrawingEntity*, bool /* affectsOrder */>;

    IDrawingEntity(
        float x,
        float y,
        float sizeX,
        float sizeY);

    virtual ~IDrawingEntity() = default;

    IDrawingEntity(const IDrawingEntity&) = delete;
    IDrawingEntity& operator=(const IDrawingEntity&) = delete;

    //! Renders the entity using the given painter and pixel target rectangle.
    virtual void Draw(QPainter& painter, const QRectF& targetRect, float blockSize) const = 0;

    //! Event fired when entity properties change.
    EntityChangedEvent::Subscriber& GetChangedEvent()
    {
        return _changedEvent.GetSubscriber();
    }

    //! Gets the position X (block coordinates).
    float GetPosX() const { return _posX; }
    //! Sets the position X (block coordinates).
    void SetPosX(float posX);

    //! Gets the position Y (block coordinates).
    float GetPosY() const { return _posY; }
    //! Sets the position Y (block coordinates).
    void SetPosY(float posY);

    //! Sets the position (block coordinates).
    void SetPos(float posX, float posY);
    void MoveTo(float posX, float posY) { SetPos(posX, posY); }

    //! Gets the size X (block coordinates).
    float GetSizeX() const { return _sizeX; }
    //! Sets the size X (block coordinates).
    void SetSizeX(float size);

    //! Gets the size Y (block coordinates).
    float GetSizeY() const { return _sizeY; }
    //! Sets the size Y (block coordinates).
    void SetSizeY(float size);

    //! Gets the center position (block coordinates).
    QPointF GetCenterPosition() const;

    //! Sets the size (block coordinates).
    void SetSize(float sizeX, float sizeY);

    //! Gets the unique ID.
    uint32_t GetId() const { return _id; }

    //! Sets the highlight.
    //! @param color Color of the borders.
    void HighlightBorders(const QColor& color);

    //! Resets the highlighted border.
    void ResetHighlightedBorders();

    //! Gets the highlighted color of borders.
    const QColor& GetHighlightColor() const { return _highlightColor; }
    bool IsHighlighted() const { return _highlight; }

    //! Movable property.
    bool IsMovable() const { return _isMovable; }
    void SetMovable(bool movable);

    //! Clickable property.
    bool IsClickable() const { return _isClickable; }
    void SetClickable(bool clickable);

    //! Visibility property.
    bool IsVisible() const { return _isVisible; }
    void SetVisible(bool visible);

    //! Returns true when the entity is visible and responds to click or drag interaction.
    bool IsInteractive() const { return _isVisible && (_isClickable || _isMovable); }

    //! Z-Index (rendering order, higher = on top).
    int GetZIndex() const { return _zIndex; }
    void SetZIndex(int zIndex);

    //! Gets opacity (0.0f transparent to 1.0f fully opaque).
    float GetOpacity() const { return _opacity; }
    //! Sets opacity (clamped between 0.0f and 1.0f).
    void SetOpacity(float opacity);

protected:
    void NotifyChanged(bool affectsOrder = false);

    EntityChangedEvent _changedEvent;

    //! True if entity has highlighted borders.
    bool _highlight = false;

    //! Color of highlighted borders of entity.
    QColor _highlightColor;

    //! Position X (block coordinates).
    float _posX = 0.0f;
    //! Position Y (block coordinates).
    float _posY = 0.0f;

    //! Size X of the entity (block coordinates).
    float _sizeX = 1.0f;
    //! Size Y of the entity (block coordinates).
    float _sizeY = 1.0f;

    //! Unique entity ID.
    uint32_t _id = 0;

    //! Whether this entity can be dragged with mouse.
    bool _isMovable = false;
    //! Whether this entity responds to click events.
    bool _isClickable = false;
    //! Whether this entity is rendered and interactive.
    bool _isVisible = true;

    //! Rendering layer index (higher values drawn on top).
    int _zIndex = 0;

    //! Opacity of entity in range [0.0f, 1.0f].
    float _opacity = 1.0f;
};

#endif // IDRAWINGENTITY_H
