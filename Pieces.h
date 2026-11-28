#ifndef PIECES_H
#define PIECES_H

#include "Piece.h"

class King : public Piece
{
public:
    King(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
};

class Queen : public Piece
{
public:
    Queen(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
};

class Rook : public Piece
{
public:
    Rook(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
};

class Bishop : public Piece
{
public:
    Bishop(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
};

class Knight : public Piece
{
public:
    Knight(Color color);
    PieceType getType() const override;
    std::vector<Move> pseudoMoves(const Board &board, Position from) const override;
};

#endif