// Файл Interpreter.hpp: описывает интерпретатор пользовательских команд хода.
#pragma once

#include "chess/Types.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace chess {

class Board;

// Context: хранит входные данные интерпретатора и результат разбора.
class InterpreterContext {
public:
    InterpreterContext(std::string input, const Board& board, Color activeColor);

    const std::string& input() const noexcept;
    const Board& board() const noexcept;
    Color activeColor() const noexcept;

    bool hasResult() const noexcept;
    const std::optional<Move>& result() const noexcept;
    void setResult(Move move);
    void clearResult() noexcept;

private:
    std::string input_;
    const Board& board_;
    Color activeColor_;
    std::optional<Move> result_;
};

// AbstractExpression: общий интерфейс всех выражений интерпретатора.
class AbstractExpression {
public:
    virtual ~AbstractExpression() = default;
    virtual void interpret(InterpreterContext& context) const = 0;
};

// TerminalExpression: базовый класс для выражений, которые разбирают конкретную команду.
class TerminalExpression : public AbstractExpression {
public:
    ~TerminalExpression() override = default;
};

// CompoundExpression: составное выражение, которое хранит дочерние elements.
class CompoundExpression : public AbstractExpression {
public:
    void add(std::unique_ptr<AbstractExpression> expression);

protected:
    std::vector<std::unique_ptr<AbstractExpression>> elements_;
};

class MoveInterpreter {
public:
    virtual ~MoveInterpreter() = default;
    // Разбирает пользовательскую строку и возвращает объект Move.
    virtual std::optional<Move> parse(const std::string& input, const Board& board, Color activeColor) const = 0;
};

// Конкретный интерпретатор простой шахматной нотации проекта.
class AlgebraicNotationInterpreter : public MoveInterpreter {
public:
    std::optional<Move> parse(const std::string& input, const Board& board, Color activeColor) const override;
};

} // конец namespace chess
