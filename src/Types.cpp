// Файл Types.cpp: реализует общие функции и преобразования шахматных типов.
#include "chess/Types.hpp"

#include <cctype>
#include <cstdlib>

namespace chess {

// Проверяет, что координаты не выходят за границы массива 8x8.
bool Position::isValid() const noexcept {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

// Преобразует внутренние индексы в привычную запись шахматной клетки.
std::string Position::toAlgebraic() const {
    if (!isValid()) {
        return "??";
    }

    std::string value;
    value.push_back(static_cast<char>('a' + col));
    value.push_back(static_cast<char>('8' - row));
    return value;
}

// Преобразует шахматную запись клетки во внутренние координаты доски.
std::optional<Position> Position::fromAlgebraic(const std::string& value) {
    if (value.size() != 2) {
        return std::nullopt;
    }

    const char file = static_cast<char>(std::tolower(static_cast<unsigned char>(value[0])));
    const char rank = value[1];

    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
        return std::nullopt;
    }

    return Position{8 - (rank - '0'), file - 'a'};
}

// Сравнивает две позиции по строке и столбцу.
bool Position::operator==(const Position& other) const noexcept {
    return row == other.row && col == other.col;
}

// Удобная обратная проверка для циклов и условий.
bool Position::operator!=(const Position& other) const noexcept {
    return !(*this == other);
}

// Возвращает сторону соперника.
Color opposite(Color color) {
    return color == Color::White ? Color::Black : Color::White;
}

// Текстовое имя цвета используется в сообщениях интерфейса.
std::string colorName(Color color) {
    return color == Color::White ? "White" : "Black";
}

// Буква фигуры используется и для доски, и для превращения пешки.
char pieceTypeSymbol(PieceType type) {
    switch (type) {
        case PieceType::King:
            return 'K';
        case PieceType::Queen:
            return 'Q';
        case PieceType::Rook:
            return 'R';
        case PieceType::Bishop:
            return 'B';
        case PieceType::Knight:
            return 'N';
        case PieceType::Pawn:
            return 'P';
    }

    return '?';
}

// Название фигуры используется в сообщениях о ходах и ошибках.
std::string pieceTypeName(PieceType type) {
    switch (type) {
        case PieceType::King:
            return "king";
        case PieceType::Queen:
            return "queen";
        case PieceType::Rook:
            return "rook";
        case PieceType::Bishop:
            return "bishop";
        case PieceType::Knight:
            return "knight";
        case PieceType::Pawn:
            return "pawn";
    }

    return "unknown";
}

// Разбирает символ после хода пешки на последнюю горизонталь.
std::optional<PieceType> promotionTypeFromChar(char value) {
    switch (static_cast<char>(std::tolower(static_cast<unsigned char>(value)))) {
        case 'q':
            return PieceType::Queen;
        case 'r':
            return PieceType::Rook;
        case 'b':
            return PieceType::Bishop;
        case 'n':
            return PieceType::Knight;
        default:
            return std::nullopt;
    }
}

} // конец namespace chess
