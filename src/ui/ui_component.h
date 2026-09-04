#ifndef UICOMPONENT_H
#define UICOMPONENT_H

#include "raylib.h"
class UIComponent
{
public:
    UIComponent() = default;
    UIComponent(Rectangle bounds);
    ~UIComponent();
    virtual void draw() = 0;
    virtual void update() = 0;
    bool isMouseOver();
    bool isMouseClicked();
    bool isComponentVisible();
    bool isComponentEnabled();
    void setComponentVisible(bool state);
    void setComponentEnabled(bool state);

    Rectangle getBounds() const;

protected:
    Rectangle bounds;

private:
    bool is_visible{true};
    bool is_enabled{true};

};

#endif