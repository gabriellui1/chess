#ifndef PAWN_H
#define PAWN_H

#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
    std::vector<Position> attackSquare(const Board &board, Position from) const override;
};

#endif