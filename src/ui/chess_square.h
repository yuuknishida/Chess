#ifndef CHESSSQUARE_H
#define CHESSSQUARE_H

#include "ui_component.h"

const int square_size = 100;
const int font_size = 20;
const int offset_x = 20;
const int offset_y = 20;
const float circle_radius = 5.0;

struct Position {
    int column;
    int row;
};

class ChessSquare : public UIComponent
{
public:
    ChessSquare() = default;
    ChessSquare(Rectangle bounds, Position position);
    ~ChessSquare();
    void draw() override;
    void update() override;
    void drawPieceLegalMove();
    void writeRankLabel(const char *label);
    void writeFileLabel(const char *label);
    bool isSquareClicked() const;
    bool isError() const;
    void setSquareClicked();
    void resetSquareClicked();
    void setError(bool state);
    void setDrawHighlightFlag(bool flag);
    bool getDrawHighlightFlag() const;
    Position getPosition() const;

protected:
    Color light_color = {234, 221, 202, 255};
    Color dark_color = {181, 136, 99, 255};
    Position position{-1, -1};

private:
    bool is_clicked{false};
    bool error{false};
    bool draw_highlight_flag{false};
};
#endif