#include "chess_application.h"

ChessApplication::ChessApplication() {}

ChessApplication::~ChessApplication() {}

void ChessApplication::init()
{
    const char *white_pawn_path = "../assets/wP.png";
    const char *white_rook_path = "../assets/wR.png";
    const char *white_bishop_path = "../assets/wB.png";
    const char *white_knight_path = "../assets/wN.png";
    const char *white_king_path = "../assets/wK.png";
    const char *white_queen_path = "../assets/wQ.png";

    const char *black_pawn_path = "../assets/bP.png";
    const char *black_rook_path = "../assets/bR.png";
    const char *black_bishop_path = "../assets/bB.png";
    const char *black_knight_path = "../assets/bN.png";
    const char *black_king_path = "../assets/bK.png";
    const char *black_queen_path = "../assets/bQ.png";

    const char *white_back_rank[] = {
        white_rook_path, white_knight_path, white_bishop_path, white_queen_path, white_king_path, white_bishop_path, white_knight_path, white_rook_path};

    const char *black_back_rank[] = {
        black_rook_path, black_knight_path, black_bishop_path, black_queen_path, black_king_path, black_bishop_path, black_knight_path, black_rook_path};

    InitWindow(screen_width, screen_height, "Chess");
    SetTargetFPS(60);

    for (int row = 0; row < board_size; row++)
    {
        for (int column = 0; column < board_size; column++)
        {
            // Initializing board
            Rectangle bounds = {(float)(column * square_size), (float)(row * square_size), (float)(square_size), (float)(square_size)};
            squares[row][column] = ChessSquare(bounds, Position{column, row});

            // Initializing Pieces onto board
            if (row == 0)
                black_pieces[column] = ChessPiece(bounds, black_back_rank[column]);
            else if (row == 1)
                black_pieces[8 + column] = ChessPiece(bounds, black_pawn_path);
            else if (row == 6)
                white_pieces[8 + column] = ChessPiece(bounds, white_pawn_path);
            else if (row == 7)
                white_pieces[column] = ChessPiece(bounds, white_back_rank[column]);
        }
    }
}

void ChessApplication::run()
{

    while (!WindowShouldClose())
    {
        update();

        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw();
        EndDrawing();
    }
    unloadTextures();
    CloseWindow();
}

void ChessApplication::draw()
{
    for (auto &row : squares)
    {
        for (auto &square : row)
        {
            square.draw();
        }
    }

    for (auto &piece : white_pieces)
    {
        piece.draw();
    }

    for (auto &piece : black_pieces)
    {
        piece.draw();
    }
}
void ChessApplication::update()
{
    for (auto &row : squares)
    {
        for (auto &square : row)
        {
            square.update();
        }
    }

    Vector2 mouse_pos = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        bool pieceDragged = false;

        for (int i = 15; i >= 0; i--)
        {
            if (CheckCollisionPointRec(mouse_pos, white_pieces[i].getBounds()))
            {
                int piece_column = (int)(white_pieces[i].getBounds().x / square_size);
                int piece_row = (int)(white_pieces[i].getBounds().y / square_size);

                white_pieces[i].startDrag(mouse_pos);
                moving_piece = &white_pieces[i];
                pieceDragged = true;

                if (withinBoardLimits(piece_column + 1, piece_row))
                {
                    ChessSquare *square = &getSquare(piece_column + 1, piece_row);
                    square->setDrawHighlightFlag(true);
                }
                break;
            }
        }

        if (!pieceDragged)
        {
            for (int i = 15; i >= 0; i--)
            {
                if (CheckCollisionPointRec(mouse_pos, black_pieces[i].getBounds()))
                {
                    int piece_column = (int)(black_pieces[i].getBounds().x / square_size);
                    int piece_row = (int)(black_pieces[i].getBounds().y / square_size);

                    black_pieces[i].startDrag(mouse_pos);
                    moving_piece = &black_pieces[i];

                    if (withinBoardLimits(piece_column + 1, piece_row))
                    {
                        ChessSquare *square = &getSquare(piece_column + 1, piece_row);
                        square->setDrawHighlightFlag(true);
                    }
                    break;
                }
            }
        }
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && moving_piece != nullptr)
    {
        clicked_square = nullptr;
        for (auto &row : squares)
        {
            for (auto &square : row)
            {
                if (CheckCollisionPointRec(mouse_pos, square.getBounds()))
                {
                    clicked_square = &square;
                }
            }
        }

        if (withinPixelBoard(mouse_pos) && clicked_square != nullptr)
        {
            if (isSquareOccupied(clicked_square->getBounds()))
            {
                moving_piece->snapBackToSquare(moving_piece->getOriginalBounds());
            }
            else
            {
                moving_piece->snapBackToSquare(clicked_square->getBounds());
            }
        }
        else
        {
            moving_piece->snapBackToSquare(moving_piece->getOriginalBounds());
        }
        moving_piece = nullptr;
        resetBoard();
    }

    for (auto &piece : white_pieces)
    {
        piece.update();
    }

    for (auto &piece : black_pieces)
    {
        piece.update();
    }
}

void ChessApplication::unloadTextures()
{
    for (auto &piece : black_pieces)
    {
        piece.unloadTexture();
    }
    for (auto &piece : white_pieces)
    {
        piece.unloadTexture();
    }
}

bool ChessApplication::withinPixelBoard(Vector2 pos)
{
    if (board_origin_x <= pos.x && pos.x <= board_max_x &&
        board_origin_y <= pos.y && pos.y <= board_max_y)
        return true;
    return false;
}

bool ChessApplication::isSquareOccupied(Rectangle square_bounds)
{
    for (auto &piece : white_pieces)
    {
        if (&piece == moving_piece)
            continue;
        if (piece.getBounds().x == square_bounds.x && piece.getBounds().y == square_bounds.y)
            return true;
    }

    for (auto &piece : black_pieces)
    {
        if (&piece == moving_piece)
            continue;
        if (piece.getBounds().x == square_bounds.x && piece.getBounds().y == square_bounds.y)
            return true;
    }
    return false;
}

ChessSquare &ChessApplication::getSquare(int column, int row)
{
    return squares[row][column];
}

bool ChessApplication::withinBoardLimits(int column, int row)
{
    if (0 <= column && column < 8 && 0 <= row && row < 8)
        return true;
    return false;
}

void ChessApplication::resetBoard()
{
    for (auto &row : squares)
    {
        for (auto &square : row)
        {
            square.setDrawHighlightFlag(false);
        }
    }
}
