#ifndef DRAWINGWIDGET_H
#define DRAWINGWIDGET_H

#include "src/Drawing/Entities/IDrawingEntity.h"
#include "src/Drawing/Entities/imageentity.h"
#include "src/Drawing/Entities/textentity.h"
#include "src/Utils/eventhandler.h"

#include <QMouseEvent>
#include <QPointF>
#include <QWidget>

#include <map>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

struct ClickedData
{
    //! X distance (block coordinates) between top-left point and clicked point.
    float clickedOffsetX = 0;

    //! Y distance (block coordinates) between top-left point and clicked point.
    float clickedOffsetY = 0;

    //! Clicked entity.
    std::shared_ptr<IDrawingEntity> entity;
};

class DrawingWidget : public QWidget
{
    Q_OBJECT
public:
    using EntityPressedEvent = EventHandler<std::shared_ptr<IDrawingEntity>>;
    using EntityReleasedEvent = EventHandler<std::shared_ptr<IDrawingEntity>>;

    explicit DrawingWidget(QWidget* parent = nullptr);

    //! Initialize the screen for drawing entities.
    //! This method sets up the drawing area with a coordinate system
    //! that is independent of the screen resolution. The coordinate system
    //! will map the values from the range [0, maxSizeX] and [0, maxSizeY] to
    //! the actual pixel values, maintaining the aspect ratio.
    //! @param maxSizeX maximum X value.
    //! @param maxSizeY maximum Y value.
    void Initialize(uint32_t maxSizeX, uint32_t maxSizeY);

    //! Creates an image entity.
    //! @param image Image of the entity.
    //! @param x X position of entity in range [0, maxSizeX].
    //! @param y Y position of entity in range [0, maxSizeY].
    //! @param sizeX X size of entity (block coordinates).
    //! @param sizeY Y size of entity (block coordinates).
    //! @return Pointer to the created ImageEntity.
    std::shared_ptr<ImageEntity> CreateImageEntity(
        std::shared_ptr<QImage> image,
        float x,
        float y,
        float sizeX,
        float sizeY);

    //! Creates a text entity.
    //! @param text Text to show.
    //! @param x X position of text in range [0, maxSizeX].
    //! @param y Y position of text in range [0, maxSizeY].
    //! @param fontSize Font size in block coordinates.
    //! @param color Color of text.
    //! @return Pointer to the created TextEntity.
    std::shared_ptr<TextEntity> CreateTextEntity(
        const QString& text,
        float x,
        float y,
        float fontSize,
        const QColor& color);

    //! Removes an entity by ID.
    bool RemoveEntity(uint32_t id);
    bool RemoveEntity(const std::shared_ptr<IDrawingEntity>& entity);

    //! Clears all entities.
    void ClearEntities();

    std::shared_ptr<IDrawingEntity> GetEntity(uint32_t id) const;

    //! Z-Index and Layering methods.
    void BringEntityToFront(uint32_t id);
    void BringEntityToFront(const std::shared_ptr<IDrawingEntity>& entity);
    void SendEntityToBack(uint32_t id);
    void SendEntityToBack(const std::shared_ptr<IDrawingEntity>& entity);

    //! Shows grid inside drawing area.
    void ShowGrid(bool enable);

    void SetBackgroundImage(std::shared_ptr<QImage> image) { _background = image; }

    //! Gets the X and Y position of initialized max block size.
    std::pair<uint32_t, uint32_t> GetBlockCount() const { return std::make_pair(_maxSizeX, _maxSizeY); }

    EntityPressedEvent::Subscriber& GetEntityPressedEvent()
    {
        return _entityPressedEvent.GetSubscriber();
    }

    EntityReleasedEvent::Subscriber& GetEntityReleasedEvent()
    {
        return _entityReleasedEvent.GetSubscriber();
    }

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    template<typename EntityT, typename... Args>
    std::shared_ptr<EntityT> CreateAndRegisterEntity(Args&&... args);

    void RegisterEntity(const std::shared_ptr<IDrawingEntity>& entity);

    //! Recalculates block pixel size and centering offsets based on widget size.
    void RecalculateLayout();

    //! Ensures entities in _orderedEntities are sorted by Z-index.
    void EnsureEntitiesSorted();

    //! Gets the entity based on position.
    //! Checks visible clickable/movable entities from top to bottom (highest Z to lowest Z).
    //! @param position Pixel position.
    //! @return Entity or nullptr.
    std::shared_ptr<IDrawingEntity> GetEntityByPosition(const QPoint& position);

    //! True when given position is inside the entity, otherwise false.
    bool IsPositionInsideEntity(const std::shared_ptr<IDrawingEntity>& entity, const QPoint& position) const;

    //! Converts position (in block coordinates) to pixel coordinates.
    QPointF ConvertBlockToPixels(float x, float y) const;

    //! Converts position (in pixel coordinates) to block coordinates.
    std::pair<float, float> ConvertPixelsToBlock(const QPoint& position) const;

    bool _isInitialized = false;
    bool _showGrid = false;
    bool _isOrderDirty = false;

    //! Size of drawing area.
    uint32_t _maxSizeX = 0;
    uint32_t _maxSizeY = 0;

    //! Current size of one block of drawing area (in pixels).
    float _currentSizeX = 0;
    float _currentSizeY = 0;

    //! Offset of the drawing area X/Y (in pixels).
    //! Because we want to have drawing area in the middle of the screen.
    float _currentOffsetX = 0;
    float _currentOffsetY = 0;

    std::shared_ptr<QImage> _background = nullptr;

    //! Holds data for clicked entities.
    std::map<Qt::MouseButton, ClickedData> _clickedEntities;

    //! Fast lookup by ID.
    std::unordered_map<uint32_t, std::shared_ptr<IDrawingEntity>> _entities;

    //! Render and hit-test order (sorted by Z-index).
    std::vector<std::shared_ptr<IDrawingEntity>> _orderedEntities;

    EntityPressedEvent _entityPressedEvent;
    EntityReleasedEvent _entityReleasedEvent;
};

#endif // DRAWINGWIDGET_H
