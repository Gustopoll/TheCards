#ifndef IMAGEENTITY_H
#define IMAGEENTITY_H

#include "src/Drawing/Entities/IDrawingEntity.h"

#include <QImage>
#include <memory>

class ImageEntity : public IDrawingEntity
{
public:
    ImageEntity(
        std::shared_ptr<QImage> image,
        float x,
        float y,
        float sizeX,
        float sizeY);

    ~ImageEntity() override = default;

    void Draw(QPainter& painter, const QRectF& targetRect, float blockSize) const override;

    //! Gets the image.
    std::shared_ptr<QImage> GetImage() const { return _image; }
    //! Sets the image.
    void SetImage(std::shared_ptr<QImage> image);

private:
    //! Image of the entity.
    std::shared_ptr<QImage> _image = nullptr;
};

#endif // IMAGEENTITY_H
