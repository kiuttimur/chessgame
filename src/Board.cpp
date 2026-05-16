// Файл Board.cpp: реализует хранение доски, доступ к клеткам и вывод доски.
#include "chess/Board.hpp"

#include "chess/Piece.hpp"

#include <cstdlib>
#include <sstream>

namespace chess {

namespace {

int sign(int value) {
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

} // конец анонимного namespace

// Создает пустую доску 8x8.
Board::Board() : squares_{} {
}

// Возвращает фигуру на позиции или nullptr, если позиция вне доски.
std::shared_ptr<Piece> Board::get(Position position) const {
    if (!position.isValid()) {
        return nullptr;
    }

    return squares_[position.row][position.col];
}

// Ставит фигуру на позицию, если позиция корректна.
void Board::set(Position position, std::shared_ptr<Piece> piece) {
    if (!position.isValid()) {
        return;
    }

    squares_[position.row][position.col] = std::move(piece);
}

// Удаляет фигуру с позиции, если позиция корректна.
void Board::clear(Position position) {
    if (!position.isValid()) {
        return;
    }

    squares_[position.row][position.col].reset();
}

// Перемещает фигуру с одной клетки на другую и помечает фигуру как уже ходившую.
void Board::movePiece(Position from, Position to) {
    auto piece = get(from);
    if (!piece || !to.isValid()) {
        return;
    }

    squares_[to.row][to.col] = piece;
    squares_[from.row][from.col].reset();
    piece->markMoved();
}

// Проверяет, пуста ли указанная клетка.
bool Board::isEmpty(Position position) const {
    return !get(position);
}

// Проверяет, стоит ли на клетке фигура указанного цвета.
bool Board::isOccupiedByColor(Position position, Color color) const {
    const auto piece = get(position);
    return piece && piece->color() == color;
}

// Проверяет, нет ли фигур между начальной и конечной клеткой.
bool Board::hasClearPath(Position from, Position to) const {
    // Используется слонами, ладьями и ферзями; сами конечные клетки проверяют правила хода.
    const int rowStep = sign(to.row - from.row);
    const int colStep = sign(to.col - from.col);

    Position current{from.row + rowStep, from.col + colStep};
    while (current != to) {
        if (!current.isValid() || !isEmpty(current)) {
            return false;
        }
        current.row += rowStep;
        current.col += colStep;
    }

    return true;
}

// Ищет короля указанного цвета и возвращает его позицию.
std::optional<Position> Board::findKing(Color color) const {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto piece = squares_[row][col];
            if (piece && piece->color() == color && piece->type() == PieceType::King) {
                return Position{row, col};
            }
        }
    }

    return std::nullopt;
}

// Возвращает список фигур на доске; если color задан, фильтрует по цвету.
std::vector<std::pair<Position, std::shared_ptr<Piece>>> Board::allPieces(std::optional<Color> color) const {
    std::vector<std::pair<Position, std::shared_ptr<Piece>>> pieces;

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto piece = squares_[row][col];
            if (!piece) {
                continue;
            }
            if (color && piece->color() != *color) {
                continue;
            }

            pieces.push_back({Position{row, col}, piece});
        }
    }

    return pieces;
}

// Создает глубокую копию доски вместе с копиями всех фигур.
Board Board::clone() const {
    // Проверка ходов симулирует изменения на копии, чтобы не трогать настоящую партию.
    Board copy;

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (squares_[row][col]) {
                copy.squares_[row][col] = squares_[row][col]->clone();
            }
        }
    }

    return copy;
}

// Формирует ASCII-представление доски для вывода в консоль.
std::string Board::render() const {
    std::ostringstream out;

    out << "  +-----------------+\n";
    for (int row = 0; row < 8; ++row) {
        out << (8 - row) << " | ";
        for (int col = 0; col < 8; ++col) {
            const auto piece = squares_[row][col];
            out << (piece ? piece->symbol() : '.');
            if (col != 7) {
                out << ' ';
            }
        }
        out << " |\n";
    }
    out << "  +-----------------+\n";
    out << "    a b c d e f g h\n";

    return out.str();
}

} // конец namespace chess
