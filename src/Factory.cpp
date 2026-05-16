// Файл Factory.cpp: реализует фабрику классических шахмат.
#include "chess/Factory.hpp"

#include "chess/Rules.hpp"

#include <array>

namespace chess {

std::string ClassicChessFactory::variantName() const {
    // Название варианта можно показать в интерфейсе или логах.
    return "Classic chess";
}

std::unique_ptr<Board> ClassicChessFactory::createBoard() const {
    // В классических шахматах используется обычная доска 8x8.
    return std::make_unique<Board>();
}

std::shared_ptr<Piece> ClassicChessFactory::createPiece(PieceType type, Color color) const {
    // Фабрика не только создает фигуру, но и назначает ей правило движения.
    // Так вся логика комплектации фигур хранится в одном месте.
    std::shared_ptr<MoveRule> rule;

    switch (type) {
        case PieceType::King:
            // Король умеет ходить на одну клетку и рокироваться.
            rule = std::make_shared<CompositeMoveRule>();
            rule->add(std::make_shared<KingStepMoveRule>());
            rule->add(std::make_shared<CastlingMoveRule>());
            break;
        case PieceType::Queen:
            // Ферзь объединяет движение ладьи и слона, поэтому используется Composite.
            rule = std::make_shared<CompositeMoveRule>();
            rule->add(std::make_shared<LineMoveRule>(LineKind::Straight));
            rule->add(std::make_shared<LineMoveRule>(LineKind::Diagonal));
            break;
        case PieceType::Rook:
            rule = std::make_shared<LineMoveRule>(LineKind::Straight);
            break;
        case PieceType::Bishop:
            rule = std::make_shared<LineMoveRule>(LineKind::Diagonal);
            break;
        case PieceType::Knight:
            rule = std::make_shared<KnightMoveRule>();
            break;
        case PieceType::Pawn:
            rule = std::make_shared<PawnMoveRule>();
            break;
    }

    return std::make_shared<Piece>(color, type, rule);
}

std::vector<InitialPiece> ClassicChessFactory::createInitialPieces() const {
    std::vector<InitialPiece> pieces;
    // Порядок фигур на первой и восьмой горизонталях в классических шахматах.
    const std::array<PieceType, 8> backRank{
        PieceType::Rook,
        PieceType::Knight,
        PieceType::Bishop,
        PieceType::Queen,
        PieceType::King,
        PieceType::Bishop,
        PieceType::Knight,
        PieceType::Rook
    };

    for (int col = 0; col < 8; ++col) {
        // row 7 и row 6 соответствуют белым 1-й и 2-й горизонталям.
        pieces.push_back({Position{7, col}, createPiece(backRank[col], Color::White)});
        pieces.push_back({Position{6, col}, createPiece(PieceType::Pawn, Color::White)});
        // row 0 и row 1 соответствуют черным 8-й и 7-й горизонталям.
        pieces.push_back({Position{0, col}, createPiece(backRank[col], Color::Black)});
        pieces.push_back({Position{1, col}, createPiece(PieceType::Pawn, Color::Black)});
    }

    return pieces;
}

} // конец namespace chess
