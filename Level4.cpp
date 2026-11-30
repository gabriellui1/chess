#include "Level4.h"
#include "Board.h"
#include "Piece.h"
#include "Rules.h"
#include <algorithm>
#include <cstdlib>
#include <vector>

namespace {
int pieceValue(PieceType piece) {
    if (piece == PieceType::Pawn) return 10;
    if (piece == PieceType::Bishop) return 32;
    if (piece == PieceType::Knight) return 31;
    if (piece == PieceType::Rook) return 50;
    if (piece == PieceType::King) return 40;
    if (piece == PieceType::Queen) return 90;
    return 0;
}

int moveScore(const Board& board, const Move& m) {
    int score = 0;

    if (m.kind == MoveKind::Promotion && !m.promoteTo.empty()) {
        score += pieceValue(m.promoteTo[0]) * 10;
    }

    // special case for en passant
    if (m.kind == MoveKind::EnPassant) {
        score += pieceValue(PieceType::Pawn) * 10 - pieceValue(PieceType::Pawn) * 1;
        return score;
    }

    const auto& target = board.at(m.to);
    if (target != nullptr) {
        const auto& attacker = board.at(m.from);
        int attackedValue = pieceValue(target->getType());
        int attackerValue = 0;
        if (attacker != nullptr) {
            attackerValue += pieceValue(attacker->getType());
        }
        score += attackedValue * 10 - attackerValue;
    }

    return score;
}

void orderMoves(const Board& board, std::vector<Move>& moves) {
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
        return moveScore(board, a) > moveScore(board, b);
    });
}
}

int Level4::evaluateBoard(const Board& board) const {
    int eval = 0;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Position pos{r, c};
            const std::unique_ptr<Piece>& piece = board.at(pos);
            if (piece == nullptr || piece == Board::outOfBoundsPtr_) continue;

            bool isWhite = (piece->getColor() == Color::White);
            int sign = isWhite ? 1 : -1;
            PieceType type = piece->getType();
            int advance = isWhite ? r : (7 - r);
            eval += pieceValue(type) * 70 * sign;

            int attacks = 0;
            int centerControl = 0;
            for (const Position& p : piece->attackSquare(board, pos)) {
                if (p.row < 0 || p.row >= 8 || p.col < 0 || p.col >= 8) continue;
                attacks++;
                if ((p.row == 3 || p.row == 4) && (p.col == 3 || p.col == 4)) {
                    centerControl++;
                }
            }

            int activity = centerControl;
            if (type == PieceType::Pawn) {
                activity += advance * 2;
            } else if (type == PieceType::Knight || type == PieceType::Bishop) {
                if (advance == 0) {
                    activity -= 5;
                } else {
                    activity += 10 + attacks;
                }
            } else if (type == PieceType::Rook) {
                activity += attacks * 1;
            } else if (type == PieceType::Queen) {
                activity += attacks * 1;
            }

            eval += activity * sign;
        }
    }

    return eval;
}

int Level4::alphaBeta(Board& board, int depth, int alpha, int beta, Color currentColor) const {
    if (rules_.isFiftyMoves(board) || rules_.isThreefoldRepetition(board)) {
        return 0;
    }

    if (depth == 0) {
        return evaluateBoard(board);
    }

    std::vector<Move> legals = rules_.legalMoves(board, currentColor);
    if (legals.empty()) {
        if (rules_.isInCheck(board, currentColor)) {
            return (currentColor == Color::White) ? (-90000 - depth) : (90000 + depth);
        }
        return 0;
    }

    orderMoves(board, legals);

    if (currentColor == Color::White) {
        int bestScore = -99999;
        for (const Move& m : legals) {
            board.applyTrial(m);
            int score = alphaBeta(board, depth - 1, alpha, beta, !currentColor);
            board.undoTrial();

            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) {
                break;
            }
        }
        return bestScore;
    } else {
        int bestScore = 99999;
        for (const Move& m : legals) {
            board.applyTrial(m);
            int score = alphaBeta(board, depth - 1, alpha, beta, !currentColor);
            board.undoTrial();

            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) {
                break;
            }
        }
        return bestScore;
    }
}

std::vector<Move> Level4::choose(const Command& cmd, const Board& board, const std::vector<Move>& legal) {
    (void)cmd;
    if (legal.empty()) return {};

    Board& mutableBoard = const_cast<Board&>(board);
    Color color = getColor();

    std::vector<Move> orderedMoves = legal;
    orderMoves(mutableBoard, orderedMoves);

    int depth = 4;
    int alpha = -99999;
    int beta = 99999;
    Move bestMove = orderedMoves[0];

    if (color == Color::White) {
        int bestScore = -99999;
        for (const Move& m : orderedMoves) {
            mutableBoard.applyTrial(m);
            int score = alphaBeta(mutableBoard, depth - 1, alpha, beta, !color);
            mutableBoard.undoTrial();

            if (score > bestScore) {
                bestScore = score;
                alpha = std::max(alpha, score);
                bestMove = m;
            }
        }
    } else {
        int bestScore = 99999;
        for (const Move& m : orderedMoves) {
            mutableBoard.applyTrial(m);
            int score = alphaBeta(mutableBoard, depth - 1, alpha, beta, !color);
            mutableBoard.undoTrial();

            if (score < bestScore) {
                bestScore = score;
                beta = std::min(beta, score);
                bestMove = m;
            }
        }
    }

    return { bestMove };
}
