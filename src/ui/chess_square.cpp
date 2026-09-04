#include "chess_square.h"

ChessSquare::ChessSquare(Rectangle bounds, Position position) : UIComponent(bounds), position(position)
{
}

ChessSquare::~ChessSquare()
{
}
void ChessSquare::draw()
{
    Color fill_color = ((position.row + position.column) % 2 == 0) ? light_color : dark_color;
    DrawRectangleRec(bounds, fill_color);

    // Draw FILE labels (a-h) on the bottom row squares
    if (position.row == 7)
    {
        char file[2] = {(char)('a' + position.column), '\0'};
        writeFileLabel(file);
    }

    // Draw RANK labels (1-8) on the left most column squares
    if (position.column == 0)
    {
        char rank[2] = {(char)('8' - position.row), '\0'};
        writeRankLabel(rank);
    }

    if (getDrawHighlightFlag())
    {
        drawPieceLegalMove();
    }
}

void ChessSquare::update()
{
    setSquareClicked();
}

void ChessSquare::drawPieceLegalMove()
{
    Vector2 center = {
        bounds.x + (bounds.width / 2.0f),
        bounds.y + (bounds.height / 2.0f)};

    DrawCircleV(center, circle_radius, LIGHTGRAY);
}

void ChessSquare::writeRankLabel(const char *label)
{
    // Write (1-8)
    Color text_color = ((position.row + position.column) % 2 == 0) ? dark_color : light_color;
    int pos_x = position.column * square_size + 5;
    int pos_y = position.row * square_size + 5;
    DrawText(label, pos_x, pos_y, font_size, text_color);
}

void ChessSquare::writeFileLabel(const char *label)
{
    // Write (a-h)
    Color text_color = ((position.row + position.column) % 2 == 0) ? dark_color : light_color;
    int pos_x = position.column * square_size + square_size - offset_x;
    int pos_y = position.row * square_size + square_size - offset_y;
    DrawText(label, pos_x, pos_y, font_size, text_color);
}

bool ChessSquare::isSquareClicked() const { return is_clicked; }
bool ChessSquare::isError() const { return error; }
void ChessSquare::setSquareClicked()
{
    if (isMouseClicked())
        is_clicked = !is_clicked;
}
void ChessSquare::resetSquareClicked() { is_clicked = false; }
void ChessSquare::setError(bool state) { error = state; }

void ChessSquare::setDrawHighlightFlag(bool flag)
{
    draw_highlight_flag = flag;
}

bool ChessSquare::getDrawHighlightFlag() const
{
    return draw_highlight_flag;
}

Position ChessSquare::getPosition() const
{
    return position;
}
