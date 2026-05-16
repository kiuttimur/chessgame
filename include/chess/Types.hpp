// Файл Types.hpp: содержит общие типы шахматной модели.
#pragma once

#include <optional>
#include <string>

namespace chess {

// Цвет стороны, которая владеет фигурой или делает ход.
enum class Color {
    White,
    Black
};

// Тип фигуры без привязки к цвету.
enum class PieceType {
    King,
    Queen,
    Rook,
    Bishop,
    Knight,
    Pawn
};

// Состояние партии после очередного хода.
enum class GameStatus {
    InProgress,
    WhiteWon,
    BlackWon,
    Draw
};

// Позиция клетки на внутренней доске 8x8.
struct Position {
    // Внутренние координаты доски: row 0 - это 8-я горизонталь, col 0 - вертикаль "a".
    int row = 0;
    int col = 0;

    // Проверяет, попадает ли позиция в границы доски.
    bool isValid() const noexcept;
    // Переводит внутренние координаты в шахматную запись, например e4.
    std::string toAlgebraic() const;

    // Создает позицию из шахматной записи, например e4.
    static std::optional<Position> fromAlgebraic(const std::string& value);

    bool operator==(const Position& other) const noexcept;
    bool operator!=(const Position& other) const noexcept;
};

// Нормализованное представление хода после работы интерпретатора.
struct Move {
    Position from;
    Position to;
    // Пустое promotion означает превращение в ферзя, если пешка дошла до последней горизонтали.
    std::optional<PieceType> promotion;
    bool castleKingSide = false;
    bool castleQueenSide = false;
    std::string raw;
};

// Результат попытки сделать ход: успех и сообщение для пользователя.
struct MoveResult {
    bool success = false;
    std::string message;
};

// Возвращает противоположный цвет.
Color opposite(Color color);
// Возвращает текстовое название цвета.
std::string colorName(Color color);
// Возвращает символ фигуры в шахматной записи.
char pieceTypeSymbol(PieceType type);
// Возвращает текстовое название фигуры.
std::string pieceTypeName(PieceType type);
// Разбирает символ превращения пешки: Q, R, B или N.
std::optional<PieceType> promotionTypeFromChar(char value);

} // конец namespace chess
