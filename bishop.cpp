#include "Chess.h"
#include "Bishop.h"
#include "Square.h"
#include <iostream>

// constructor

Bishop::Bishop(char symbol, char file, int rank) : ChessPiece (symbol, file, rank) {}

// check if move is legal

bool Bishop::isMoveLegal(char file, int rank)
{

    // check if move is on the board
    if (file < 'a' || file > 'h' || rank < 1 || rank > 8)
    {
        return false;
    }

    // get current position
    char currentFile = location->getFile();
    int currentRank = location->getRank();

    int fileDifference = file - currentFile;
    int rankDifference = rank - currentRank;

    // make sure moving
    if (fileDifference == 0 && rankDifference == 0)
    {
        return false;
    }

    // makse sure moving diagnolly
    if (abs(fileDifference) != abs(rankDifference))
    {
        return false;
    }

    // make sure nothing is in the way
    int fStep = 0;
    int rStep = 0;
    fStep = fileDifference < 0 ? -1 : 1;
    rStep = rankDifference < 0 ? -1 : 1;
    int r = currentRank + rStep;
    int f = currentFile + fStep;

    while (r != rank && f != file)
    {
        // increment over the squares in a diagnol
        if (Chess::chessboard[r - 1][f - 'a'].isOccupied())
        {
            return false;
        }
        r += rStep;
        f += fStep;
    }

    // captureing

    // make sure goal is occupied
    if (Chess::chessboard[rank - 1][file - 'a'].isOccupied())
    {
        // get collor of the rook and the color of the occupied square
        bool captureWhiteBlack = Chess::chessboard[rank - 1][file - 'a'].isOccupiedByWhite();
        bool bishopWhtieBlack = Chess::chessboard[currentRank - 1][currentFile - 'a'].isOccupiedByWhite();

        // make sure rook and goal are on oppsite teams
        if (captureWhiteBlack == bishopWhtieBlack)
        {
            return false;
        }
    }

    return true;
}
