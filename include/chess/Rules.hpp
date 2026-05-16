// Файл Rules.hpp: описывает правила движения фигур и их композицию.
#pragma once

#include "chess/Types.hpp"

#include <memory>
#include <string>
#include <vector>

namespace chess {

class Board;
class Piece;

class MoveRule {
public:
    virtual ~MoveRule() = default;
    // Объект правила проверяет форму хода конкретной фигуры.
    virtual bool matches(const Board& board, const Move& move, const Piece& piece) const = 0;
    // Component: общий интерфейс добавления дочернего правила.
    virtual void add(std::shared_ptr<MoveRule> rule);
    // Component: общий интерфейс удаления дочернего правила.
    virtual void remove(const std::shared_ptr<MoveRule>& rule);
    virtual std::string name() const = 0;
};

class CompositeMoveRule : public MoveRule {
public:
    // Компоновщик: ход допустим, если его приняло хотя бы одно вложенное правило.
    CompositeMoveRule() = default;

    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    void add(std::shared_ptr<MoveRule> rule) override;
    void remove(const std::shared_ptr<MoveRule>& rule) override;
    std::string name() const override;

private:
    std::vector<std::shared_ptr<MoveRule>> children_;
};

// Вид линейного движения: по прямой или по диагонали.
enum class LineKind {
    Straight,
    Diagonal
};

// Правило для фигур, которые ходят по линии: ладья, слон, часть хода ферзя.
class LineMoveRule : public MoveRule {
public:
    explicit LineMoveRule(LineKind kind);

    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    std::string name() const override;

private:
    LineKind kind_;
};

// Правило Г-образного хода коня.
class KnightMoveRule : public MoveRule {
public:
    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    std::string name() const override;
};

// Правило обычного хода короля на одну клетку.
class KingStepMoveRule : public MoveRule {
public:
    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    std::string name() const override;
};

// Правило формы рокировки; проверка шаха выполняется отдельно в ChessGame.
class CastlingMoveRule : public MoveRule {
public:
    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    std::string name() const override;
};

// Правило хода пешки: вперед, двойной стартовый ход и взятие по диагонали.
class PawnMoveRule : public MoveRule {
public:
    bool matches(const Board& board, const Move& move, const Piece& piece) const override;
    std::string name() const override;
};

} // конец namespace chess
