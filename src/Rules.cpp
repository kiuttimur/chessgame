// Файл Rules.cpp: реализует правила движения фигур.
#include "chess/Rules.hpp"

#include "chess/Board.hpp"
#include "chess/Piece.hpp"

#include <algorithm>
#include <cstdlib>

namespace chess {

namespace {

// Общая проверка для большинства фигур: клетка существует и не занята своей фигурой.
bool destinationIsAllowed(const Board& board, const Move& move, const Piece& piece) {
    return move.to.isValid() && !board.isOccupiedByColor(move.to, piece.color());
}

} // конец анонимного namespace

// Листовые правила ничего не добавляют: add/remove нужны, чтобы клиент работал через Component.
void MoveRule::add(std::shared_ptr<MoveRule>) {
}

void MoveRule::remove(const std::shared_ptr<MoveRule>&) {
}

bool CompositeMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    // Первого подходящего вложенного правила достаточно для составных фигур вроде ферзя.
    for (const auto& rule : children_) {
        if (rule && rule->matches(board, move, piece)) {
            return true;
        }
    }

    return false;
}

void CompositeMoveRule::add(std::shared_ptr<MoveRule> rule) {
    if (rule) {
        children_.push_back(std::move(rule));
    }
}

void CompositeMoveRule::remove(const std::shared_ptr<MoveRule>& rule) {
    children_.erase(
        std::remove(children_.begin(), children_.end(), rule),
        children_.end()
    );
}

std::string CompositeMoveRule::name() const {
    return "composite";
}

// kind определяет, какую линию проверяет правило: прямую или диагональ.
LineMoveRule::LineMoveRule(LineKind kind) : kind_(kind) {
}

// Проверяет линейный ход и свободный путь между начальной и конечной клеткой.
bool LineMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    if (move.from == move.to || !destinationIsAllowed(board, move, piece)) {
        return false;
    }

    const int rowDelta = move.to.row - move.from.row;
    const int colDelta = move.to.col - move.from.col;
    const bool straight = rowDelta == 0 || colDelta == 0;
    const bool diagonal = std::abs(rowDelta) == std::abs(colDelta);

    if (kind_ == LineKind::Straight && !straight) {
        return false;
    }
    if (kind_ == LineKind::Diagonal && !diagonal) {
        return false;
    }

    return board.hasClearPath(move.from, move.to);
}

// Имя правила удобно для отладки и объяснения архитектуры.
std::string LineMoveRule::name() const {
    return kind_ == LineKind::Straight ? "straight line" : "diagonal line";
}

// Конь может перепрыгивать фигуры, поэтому путь не проверяется.
bool KnightMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    if (!destinationIsAllowed(board, move, piece)) {
        return false;
    }

    const int rowDelta = std::abs(move.to.row - move.from.row);
    const int colDelta = std::abs(move.to.col - move.from.col);
    return (rowDelta == 2 && colDelta == 1) || (rowDelta == 1 && colDelta == 2);
}

std::string KnightMoveRule::name() const {
    return "knight";
}

// Король ходит на одну соседнюю клетку по любой из восьми сторон.
bool KingStepMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    if (!destinationIsAllowed(board, move, piece)) {
        return false;
    }

    const int rowDelta = std::abs(move.to.row - move.from.row);
    const int colDelta = std::abs(move.to.col - move.from.col);
    return rowDelta <= 1 && colDelta <= 1 && (rowDelta + colDelta > 0);
}

std::string KingStepMoveRule::name() const {
    return "king step";
}

// Проверяет базовую возможность рокировки без анализа шаха.
bool CastlingMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    // Это правило проверяет форму рокировки, наличие ладьи и свободный путь.
    // Атакованные клетки проверяет ChessGame, потому что это часть безопасности короля.
    if (piece.type() != PieceType::King || piece.hasMoved()) {
        return false;
    }
    if (move.from.row != move.to.row || std::abs(move.to.col - move.from.col) != 2) {
        return false;
    }

    const int rookCol = move.to.col > move.from.col ? 7 : 0;
    const auto rook = board.get(Position{move.from.row, rookCol});
    if (!rook || rook->type() != PieceType::Rook || rook->color() != piece.color() || rook->hasMoved()) {
        return false;
    }

    const int step = move.to.col > move.from.col ? 1 : -1;
    for (int col = move.from.col + step; col != rookCol; col += step) {
        if (!board.isEmpty(Position{move.from.row, col})) {
            return false;
        }
    }

    return true;
}

std::string CastlingMoveRule::name() const {
    return "castling";
}

// Пешка имеет отдельную логику для движения вперед и взятия по диагонали.
bool PawnMoveRule::matches(const Board& board, const Move& move, const Piece& piece) const {
    if (!move.to.isValid() || board.isOccupiedByColor(move.to, piece.color())) {
        return false;
    }

    // Белые идут к меньшим индексам row, черные - к большим.
    const int direction = piece.color() == Color::White ? -1 : 1;
    const int startRow = piece.color() == Color::White ? 6 : 1;
    const int rowDelta = move.to.row - move.from.row;
    const int colDelta = move.to.col - move.from.col;

    if (colDelta == 0) {
        if (rowDelta == direction && board.isEmpty(move.to)) {
            return true;
        }

        const Position middle{move.from.row + direction, move.from.col};
        return rowDelta == 2 * direction
            && move.from.row == startRow
            && !piece.hasMoved()
            && board.isEmpty(middle)
            && board.isEmpty(move.to);
    }

    if (std::abs(colDelta) == 1 && rowDelta == direction) {
        const auto target = board.get(move.to);
        return target && target->color() != piece.color();
    }

    return false;
}

std::string PawnMoveRule::name() const {
    return "pawn";
}

} // конец namespace chess
