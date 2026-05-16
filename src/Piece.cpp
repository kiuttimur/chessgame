// Файл Piece.cpp: реализует поведение шахматной фигуры.
#include "chess/Piece.hpp"

#include "chess/Rules.hpp"

#include <cctype>

namespace chess {

// Фигура хранит не наследника под каждый тип, а тип и объект правила движения.
Piece::Piece(Color color, PieceType type, std::shared_ptr<MoveRule> rule)
    : color_(color), type_(type), rule_(std::move(rule)) {
}

// Возвращает цвет владельца фигуры.
Color Piece::color() const noexcept {
    return color_;
}

// Возвращает тип фигуры: король, ферзь, пешка и т.д.
PieceType Piece::type() const noexcept {
    return type_;
}

// Флаг нужен для правил, зависящих от первого хода.
bool Piece::hasMoved() const noexcept {
    return moved_;
}

// Белые выводятся заглавными буквами, черные - строчными.
char Piece::symbol() const {
    const char symbol = pieceTypeSymbol(type_);
    if (color_ == Color::White) {
        return symbol;
    }

    return static_cast<char>(std::tolower(static_cast<unsigned char>(symbol)));
}

// Вызывается после физического перемещения фигуры на доске.
void Piece::markMoved() noexcept {
    moved_ = true;
}

// Используется при клонировании доски, чтобы сохранить историю движения фигуры.
void Piece::setMoved(bool value) noexcept {
    moved_ = value;
}

// Фигура сама не знает математику хода, а делегирует ее правилу MoveRule.
bool Piece::canMove(const Board& board, const Move& move) const {
    return rule_ && rule_->matches(board, move, *this);
}

// Копия нужна для симуляции ходов при проверке шаха и мата.
std::shared_ptr<Piece> Piece::clone() const {
    auto copy = std::make_shared<Piece>(color_, type_, rule_);
    copy->setMoved(moved_);
    return copy;
}

} // конец namespace chess
