// Файл Interpreter.cpp: реализует разбор строковых команд в объект Move.
#include "chess/Interpreter.hpp"

#include "chess/Board.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <utility>

namespace chess {

InterpreterContext::InterpreterContext(std::string input, const Board& board, Color activeColor)
    : input_(std::move(input)), board_(board), activeColor_(activeColor) {
}

const std::string& InterpreterContext::input() const noexcept {
    return input_;
}

const Board& InterpreterContext::board() const noexcept {
    return board_;
}

Color InterpreterContext::activeColor() const noexcept {
    return activeColor_;
}

bool InterpreterContext::hasResult() const noexcept {
    return result_.has_value();
}

const std::optional<Move>& InterpreterContext::result() const noexcept {
    return result_;
}

void InterpreterContext::setResult(Move move) {
    result_ = std::move(move);
}

void InterpreterContext::clearResult() noexcept {
    result_.reset();
}

void CompoundExpression::add(std::unique_ptr<AbstractExpression> expression) {
    if (expression) {
        elements_.push_back(std::move(expression));
    }
}

namespace {

// Убирает пробелы по краям команды пользователя.
std::string trim(const std::string& value) {
    const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();

    if (first >= last) {
        return "";
    }

    return std::string(first, last);
}

// Удаляет разделители, чтобы разные формы координатного хода обрабатывались одинаково.
std::string compactCoordinateInput(const std::string& value) {
    std::string compact;

    // Принимаем e2e4, e2-e4 и e4xd5 как одну координатную форму.
    for (char ch : value) {
        if (std::isspace(static_cast<unsigned char>(ch)) || ch == '-' || ch == 'x' || ch == 'X') {
            continue;
        }
        compact.push_back(ch);
    }

    return compact;
}

// Проверяет короткую рокировку: буква O и цифра 0 обе допустимы.
bool isCastleShort(const std::string& value) {
    return value == "O-O" || value == "o-o" || value == "0-0";
}

// Проверяет длинную рокировку.
bool isCastleLong(const std::string& value) {
    return value == "O-O-O" || value == "o-o-o" || value == "0-0-0";
}

// TerminalExpression: разбирает обычные координатные ходы.
class CoordinateTerminalExpression : public TerminalExpression {
public:
    // Разбирает первые четыре символа как from/to и дополнительный символ как promotion.
    void interpret(InterpreterContext& context) const override {
        if (context.hasResult()) {
            return;
        }

        const auto compact = compactCoordinateInput(context.input());
        if (compact.size() < 4) {
            return;
        }

        const auto from = Position::fromAlgebraic(compact.substr(0, 2));
        const auto to = Position::fromAlgebraic(compact.substr(2, 2));
        if (!from || !to) {
            return;
        }

        Move move{*from, *to};
        move.raw = context.input();

        if (compact.size() > 4) {
            char promotionChar = compact[4];
            if (promotionChar == '=' && compact.size() > 5) {
                promotionChar = compact[5];
            }

            move.promotion = promotionTypeFromChar(promotionChar);
            if (!move.promotion) {
                return;
            }
        }

        context.setResult(move);
    }
};

// TerminalExpression: разбирает короткую или длинную рокировку.
class CastleTerminalExpression : public TerminalExpression {
public:
    explicit CastleTerminalExpression(bool kingSide) : kingSide_(kingSide) {
    }

    // Строит ход короля на две клетки в нужную сторону.
    void interpret(InterpreterContext& context) const override {
        if (context.hasResult()) {
            return;
        }

        const auto cleaned = trim(context.input());
        const bool accepted = kingSide_ ? isCastleShort(cleaned) : isCastleLong(cleaned);
        if (!accepted) {
            return;
        }

        // В команде рокировки нет исходной клетки, поэтому берем позицию короля.
        const auto king = context.board().findKing(context.activeColor());
        if (!king) {
            return;
        }

        Move move;
        move.from = *king;
        move.to = Position{king->row, king->col + (kingSide_ ? 2 : -2)};
        move.castleKingSide = kingSide_;
        move.castleQueenSide = !kingSide_;
        move.raw = context.input();

        context.setResult(move);
    }

private:
    bool kingSide_;
};

// CompoundExpression: пробует дочерние elements, пока одно из них не получит результат.
class MoveCommandExpression : public CompoundExpression {
public:
    MoveCommandExpression() {
        add(std::make_unique<CastleTerminalExpression>(true));
        add(std::make_unique<CastleTerminalExpression>(false));
        add(std::make_unique<CoordinateTerminalExpression>());
    }

    void interpret(InterpreterContext& context) const override {
        context.clearResult();

        for (const auto& expression : elements_) {
            expression->interpret(context);
            if (context.hasResult()) {
                return;
            }
        }
    }
};

} // конец анонимного namespace

std::optional<Move> AlgebraicNotationInterpreter::parse(
    const std::string& input,
    const Board& board,
    Color activeColor
) const {
    // Client создает Context, а CompoundExpression делегирует разбор дочерним TerminalExpression.
    const auto cleaned = trim(input);
    if (cleaned.empty()) {
        return std::nullopt;
    }

    InterpreterContext context(cleaned, board, activeColor);
    MoveCommandExpression expression;
    expression.interpret(context);

    return context.result();
}

} // конец namespace chess
