#ifndef HUDVIEW_H
#define HUDVIEW_H

#include <string>
#include <memory>

class DrawingWidget;
class TextEntity;

class HudView
{
public:
    explicit HudView(DrawingWidget* drawingWidget);
    ~HudView();

    void Show(std::string_view currentPlayerName);

private:
    void Clear();

    DrawingWidget* _drawingWidget;
    std::shared_ptr<TextEntity> _currentPlayerLabel;
};

#endif // HUDVIEW_H
