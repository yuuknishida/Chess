#include "chess_piece.h"
#include <iostream>

ChessPiece::ChessPiece(Rectangle bounds, const char *texture_path) : UIComponent(bounds), original_bounds(bounds)
{
    texture = LoadTexture(texture_path);
}

ChessPiece::~ChessPiece()
{
}

void ChessPiece::draw()
{

    if (!isComponentVisible())
        return;
    Rectangle source =
        {
            0.0f,
            0.0f,
            (float)texture.width,
            (float)texture.height
        };

    DrawTexturePro(texture, source, bounds, origin, 0.0f, RAYWHITE);
    DrawRectangleLinesEx(bounds, 2.0f, RED);
}

void ChessPiece::update()
{
    if (state == State::Moving && is_dragging)
    {
        Vector2 mouse_pos = GetMousePosition();

        bounds.x = mouse_pos.x - (bounds.width/2.0f);
        bounds.y = mouse_pos.y - (bounds.height/2.0f);
    }
}

void ChessPiece::startDrag(Vector2 mouse_pos)
{
    state = State::Moving;
    is_dragging = true;
}

void ChessPiece::snapBackToSquare(Rectangle new_bounds)
{
    state = State::Idle;
    is_dragging = false;

    bounds.x = new_bounds.x;
    bounds.y = new_bounds.y;

    original_bounds.x = new_bounds.x;
    original_bounds.y = new_bounds.y;
}

void ChessPiece::unloadTexture()
{
    UnloadTexture(texture);
}

State ChessPiece::getState() const
{
    return state;
}

void ChessPiece::setState(State change)
{
    state = change;
}

Rectangle ChessPiece::getOriginalBounds() const
{
    return original_bounds;
}
