#include "hudview.h"

#include "src/Drawing/Widgets/drawingwidget.h"

#include <QColor>

HudView::HudView(DrawingWidget* drawingWidget)
    : _drawingWidget(drawingWidget)
{
}

HudView::~HudView()
{
    Clear();
}

void HudView::Clear()
{
    if (_drawingWidget && _currentPlayerLabel)
        _drawingWidget->RemoveEntity(_currentPlayerLabel);

    _currentPlayerLabel.reset();
}

void HudView::Show(std::string_view currentPlayerName)
{
    if (!_drawingWidget)
        return;

    const QString labelText = QString::fromStdString(std::format("Turn: {}", currentPlayerName));
    constexpr float kFontSize = 0.4f;
    constexpr float kTopMargin = 0.2f;

    if (!_currentPlayerLabel)
    {
        _currentPlayerLabel = _drawingWidget->CreateTextEntity(labelText, 0.0f, kTopMargin, kFontSize, Qt::black);
    }
    else
    {
        _currentPlayerLabel->SetText(labelText);
    }

    if (_currentPlayerLabel)
    {
        const auto blockCount = _drawingWidget->GetBlockCount();
        const float centerX = (static_cast<float>(blockCount.first) - _currentPlayerLabel->GetSizeX()) * 0.5f;
        _currentPlayerLabel->SetPos(centerX, kTopMargin);
    }
}
