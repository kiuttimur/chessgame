// Файл Board.hpp: описывает шахматную доску и операции с клетками.
#pragma once

#include "chess/Types.hpp"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace chess {

class Piece;

class Board {
public:
    // Создает пустую доску 8x8.
    Board();

    // Возвращает фигуру на клетке или nullptr, если клетка пустая/некорректная.
    std::shared_ptr<Piece> get(Position position) const;
    // Ставит фигуру на указанную клетку.
    void set(Position position, std::shared_ptr<Piece> piece);
    // Очищает указанную клетку.
    void clear(Position position);
    // Перемещает фигуру и отмечает, что она уже ходила.
    void movePiece(Position from, Position to);

    // Проверяет, пустая ли клетка.
    bool isEmpty(Position position) const;
    // Проверяет, занята ли клетка фигурой указанного цвета.
    bool isOccupiedByColor(Position position, Color color) const;
    // Проверяет, свободен ли путь между двумя клетками.
    bool hasClearPath(Position from, Position to) const;

    // Находит короля указанного цвета.
    std::optional<Position> findKing(Color color) const;
    // Возвращает все фигуры, при необходимости только одного цвета.
    std::vector<std::pair<Position, std::shared_ptr<Piece>>> allPieces(std::optional<Color> color = std::nullopt) const;

    // Создает копию доски вместе с копиями фигур.
    Board clone() const;
    // Возвращает строковое представление доски для консоли.
    std::string render() const;

private:
    std::array<std::array<std::shared_ptr<Piece>, 8>, 8> squares_;
};

} // конец namespace chess
