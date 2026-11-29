#ifndef BOARD_H
#define BOARD_H

#include "Types.h"
#include "BoardObserver.h"
#include <vector>
#include <memory>
#include "Piece.h"
#include "PieceFactory.h"

class Board
{
private:
    struct UndoRecord;
    std::vector<std::vector<std::unique_ptr<Piece>>> squares_;
    std::vector<UndoRecord> history_;
    std::vector<std::weak_ptr<BoardObserver>> observers_; // it should be non-owning, maybe using weak ptr?
    void notifyObservers();
    void applyMove(const Move &move);
    void undoMove();
    void removeSquare(Position pos);
    void emptySquares();
    bool castlingRights(Color color, bool kingside) const;
    std::string getKey() const;
    std::string generateMoveSan(const Move &move, PieceType piece, Color color, bool isCapture) const;

public:
    Board();
    ~Board();

    static inline const std::unique_ptr<Piece> outOfBoundsPtr_{};
    bool isOnBoard(Position pos) const; // funcction chekcing whether a square is on board given its position
    const std::unique_ptr<Piece> &at(Position pos) const;
    void place(Position pos, std::unique_ptr<Piece> &piece);
    void remove(Position pos);
    void clear();
    void loadStandardPosition();
    std::vector<Move> lastMove() const;
    std::vector<Position> kingSquares(Color color) const; // extacly 1 king per side
    void apply(const Move &move);
    void undo();                       // notify observer
    void applyTrial(const Move &move); // without notifying observer
    void undoTrial();
    void attach(const std::shared_ptr<BoardObserver> &observer);
    void detach(const std::shared_ptr<BoardObserver> &observer);
    bool canUndo() const;
    std::string getPGN() const;
    std::string boardFEN() const;
    int repeatCount() const;
    int fiftyMoveCount() const;
    void appendSanSuffix(char suffix);
};

#endif
