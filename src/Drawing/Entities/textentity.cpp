#include "textentity.h"

#include <QFont>
#include <QFontMetricsF>
#include <QPen>

#include <algorithm>
#include <cmath>
#include <utility>

namespace
{

constexpr float kReferencePixelSize = 100.0f;
constexpr int kTextAlignment = Qt::AlignLeft | Qt::AlignVCenter;

}

TextEntity::TextEntity(
    QString text,
    const float x,
    const float y,
    const float fontSize,
    QColor color)
    : IDrawingEntity(x, y, 0.0f, 0.0f)
    , _text(std::move(text))
    , _fontSize(fontSize)
    , _color(std::move(color))
{
    UpdateBounds();
}

void TextEntity::Draw(QPainter& painter, const QRectF& targetRect, const float blockSize) const
{
    if (_text.isEmpty())
        return;

    QFont font;
    const int pixelSize = std::max(1, static_cast<int>(std::lround(_fontSize * blockSize)));
    font.setPixelSize(pixelSize);
    painter.setFont(font);
    painter.setPen(QPen(_color));

    painter.drawText(targetRect, kTextAlignment, _text);
}

void TextEntity::SetText(const QString& text)
{
    if (_text == text)
        return;

    _text = text;
    UpdateBounds();
    NotifyChanged(false);
}

void TextEntity::SetFontSize(const float fontSize)
{
    if (_fontSize == fontSize)
        return;

    _fontSize = fontSize;
    UpdateBounds();
    NotifyChanged(false);
}

void TextEntity::SetColor(const QColor& color)
{
    if (_color == color)
        return;

    _color = color;
    NotifyChanged(false);
}

void TextEntity::UpdateBounds()
{
    if (_text.isEmpty() || _fontSize <= 0.0f)
    {
        _sizeX = 0.0f;
        _sizeY = 0.0f;
        return;
    }

    QFont font;
    font.setPixelSize(static_cast<int>(kReferencePixelSize));
    const QFontMetricsF metrics(font);
    const QRectF bounds = metrics.boundingRect(QRectF(), kTextAlignment, _text);

    const float scale = _fontSize / kReferencePixelSize;
    const float widthPx = std::max(static_cast<float>(bounds.width()), static_cast<float>(metrics.horizontalAdvance(_text)));
    const float heightPx = std::max(static_cast<float>(bounds.height()), static_cast<float>(metrics.height()));

    // Small safety margin prevents clipping when font.setPixelSize rounds up at small block sizes.
    _sizeX = widthPx * scale * 1.05f;
    _sizeY = heightPx * scale;
}
