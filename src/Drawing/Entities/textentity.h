#ifndef TEXTENTITY_H
#define TEXTENTITY_H

#include "src/Drawing/Entities/IDrawingEntity.h"

#include <QColor>
#include <QString>

class TextEntity : public IDrawingEntity
{
public:
    TextEntity(
        QString text,
        float x,
        float y,
        float fontSize,
        QColor color);

    ~TextEntity() override = default;

    void Draw(QPainter& painter, const QRectF& targetRect, float blockSize) const override;

    //! Gets the displayed text.
    const QString& GetText() const { return _text; }
    //! Sets the displayed text and recalculates bounding size.
    void SetText(const QString& text);

    //! Gets the font size (block coordinates).
    float GetFontSize() const { return _fontSize; }
    //! Sets the font size (block coordinates) and recalculates bounding size.
    void SetFontSize(float fontSize);

    //! Gets the text color.
    const QColor& GetColor() const { return _color; }
    //! Sets the text color.
    void SetColor(const QColor& color);

private:
    //! Recalculates _sizeX and _sizeY in block coordinates from text metrics.
    void UpdateBounds();

    QString _text;
    float _fontSize = 1.0f;
    QColor _color;
};

#endif // TEXTENTITY_H
