#include "imageentity.h"

#include <utility>

ImageEntity::ImageEntity(
    std::shared_ptr<QImage> image,
    const float x,
    const float y,
    const float sizeX,
    const float sizeY)
    : IDrawingEntity(x, y, sizeX, sizeY)
    , _image(std::move(image))
{
}

void ImageEntity::Draw(QPainter& painter, const QRectF& targetRect, float /*blockSize*/) const
{
    if (_image && !_image->isNull())
    {
        painter.drawImage(targetRect, *_image);
    }
}

void ImageEntity::SetImage(std::shared_ptr<QImage> image)
{
    if (_image == image)
        return;

    _image = std::move(image);
    NotifyChanged(false);
}
