#ifndef CHESSAPPLICATION_H
#define CHESSAPPLICATION_H

#include "chess_square.h"
#include "chess_piece.h"
#include <vector>
const int screen_height = 1000;
const int screen_width = 1000;
const int board_size = 8;
const int board_origin_x = 0;
const int board_origin_y = 0;
const int board_max_x = 800;
const int board_max_y = 800;

class ChessApplication
{
public:
    ChessApplication();
    ~ChessApplication();

    void init();
    void run();

private:
    ChessSquare squares[8][8];
    ChessSquare *clicked_square{nullptr};
    ChessPiece white_pieces[16];
    ChessPiece black_pieces[16];
    ChessPiece *moving_piece{nullptr};
    void draw();
    void update();
    void unloadTextures();
    bool withinPixelBoard(Vector2 pos);
    bool isSquareOccupied(Rectangle square_bounds);
    ChessSquare& getSquare(int column, int row);
    bool withinBoardLimits(int column, int row);
    void resetBoard();
};

#endif