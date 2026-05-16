// Файл Piece.hpp: описывает шахматную фигуру и связь фигуры с правилом хода.
#pragma once

#include "chess/Types.hpp"

#include <memory>

namespace chess {

class Board;
class MoveRule;

class Piece {
public:
    // Создает фигуру указанного цвета, типа и с правилом движения.
    Piece(Color color, PieceType type, std::shared_ptr<MoveRule> rule);

    // Возвращает цвет фигуры.
    Color color() const noexcept;
    // Возвращает тип фигуры.
    PieceType type() const noexcept;
    // Нужно для рокировки и первого двойного хода пешки.
    bool hasMoved() const noexcept;
    // Возвращает символ для вывода на доске.
    char symbol() const;

    // Помечает фигуру как уже сделавшую ход.
    void markMoved() noexcept;
    // Устанавливает флаг хода вручную, используется при копировании доски.
    void setMoved(bool value) noexcept;

    // Делегирует проверку движения объекту MoveRule.
    bool canMove(const Board& board, const Move& move) const;
    // Создает копию фигуры с тем же правилом и состоянием.
    std::shared_ptr<Piece> clone() const;

private:
    Color color_;
    PieceType type_;
    std::shared_ptr<MoveRule> rule_;
    bool moved_ = false;
};

} // конец namespace chess
