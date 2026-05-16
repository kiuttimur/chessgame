// Файл Factory.hpp: описывает абстрактную фабрику шахматных вариантов.
#pragma once

#include "chess/Board.hpp"
#include "chess/Piece.hpp"
#include "chess/Types.hpp"

#include <memory>
#include <string>
#include <vector>

namespace chess {

struct InitialPiece {
    // Пара "позиция + фигура" нужна для начальной расстановки на доске.
    Position position;
    std::shared_ptr<Piece> piece;
};

class ChessFactory {
public:
    virtual ~ChessFactory() = default;

    // Абстрактная фабрика: одна реализация создает целый вариант шахмат.
    virtual std::string variantName() const = 0;
    // Создает доску нужного типа.
    virtual std::unique_ptr<Board> createBoard() const = 0;
    // Создает фигуру вместе с правилом ее движения.
    virtual std::shared_ptr<Piece> createPiece(PieceType type, Color color) const = 0;
    // Возвращает стартовый набор фигур с их позициями.
    virtual std::vector<InitialPiece> createInitialPieces() const = 0;
};

// Конкретная фабрика для обычных классических шахмат.
class ClassicChessFactory : public ChessFactory {
public:
    std::string variantName() const override;
    std::unique_ptr<Board> createBoard() const override;
    std::shared_ptr<Piece> createPiece(PieceType type, Color color) const override;
    std::vector<InitialPiece> createInitialPieces() const override;
};

/* class FisherChessFactory : public ChessFactory {
public:
    std::string variantName() const override;
    std::unique_ptr<Board> createBoard() const override;
    std::shared_ptr<Piece> createPiece(PieceType type, Color color) const override;
    std::vector<InitialPiece> createInitialPieces() const override;
}; */

} // конец namespace chess
