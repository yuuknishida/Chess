#ifndef CHESSPIECE_H
#define CHESSPIECE_H

#include "ui_component.h"
#include "raylib.h"

enum class State
{
    Idle,
    Moving
};

class ChessPiece : public UIComponent
{
public:
    ChessPiece() = default;
    ChessPiece(Rectangle bounds, const char *texture_path);
    ~ChessPiece();

    void draw() override;
    void update() override;
    void startDrag(Vector2 mouse_pos);
    void snapBackToSquare(Rectangle new_bounds);

    void unloadTexture();

    State getState() const;
    void setState(State change);
    Rectangle getOriginalBounds() const;

private:
    Texture2D texture;
    State state{State::Idle};
    bool is_dragging{false};
    Vector2 origin{0.0f, 0.0f};
    Rectangle original_bounds;
};

#endif