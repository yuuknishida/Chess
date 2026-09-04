#include "ui_component.h"

UIComponent::UIComponent(Rectangle bounds) : bounds(bounds){}

UIComponent::~UIComponent() {}

bool UIComponent::isMouseOver()
{
    return CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool UIComponent::isMouseClicked()
{
    return isMouseOver() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool UIComponent::isComponentVisible()
{
    return is_visible;
}

bool UIComponent::isComponentEnabled()
{
    return is_enabled;
}

void UIComponent::setComponentVisible(bool state)
{
    is_visible = state;
}

void UIComponent::setComponentEnabled(bool state)
{
    is_enabled = state;
}

Rectangle UIComponent::getBounds() const
{
    return bounds;
}
