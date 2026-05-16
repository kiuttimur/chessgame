// Файл Game.cpp: реализует ход партии, проверку правил, шах, мат и пат.
#include "chess/Game.hpp"

#include <cstdlib>
#include <sstream>
#include <utility>

namespace chess {

namespace {

// Быстрая проверка: ход короля на две клетки означает попытку рокировки.
bool isCastlingMove(const Board& board, const Move& move) {
    const auto piece = board.get(move.from);
    return piece && piece->type() == PieceType::King && std::abs(move.to.col - move.from.col) == 2;
}

// Формирует короткий текст хода для истории и консоли.
std::string moveText(const Move& move) {
    std::ostringstream out;
    out << move.from.toAlgebraic() << " -> " << move.to.toAlgebraic();
    if (move.promotion) {
        out << "=" << pieceTypeSymbol(*move.promotion);
    }
    return out.str();
}

} // конец анонимного namespace

// Конструктор получает готовые зависимости, собранные GameBuilder.
ChessGame::ChessGame(
    std::unique_ptr<Board> board,
    std::shared_ptr<const ChessFactory> factory,
    std::unique_ptr<MoveInterpreter> interpreter,
    std::string variantName
) : board_(std::move(board)),
    factory_(std::move(factory)),
    interpreter_(std::move(interpreter)),
    variantName_(std::move(variantName)) {
}

// Основной сценарий хода: разобрать команду, проверить ход, применить его и разослать события.
MoveResult ChessGame::submitMove(Color player, const std::string& command) {
    if (status_ != GameStatus::InProgress) {
        return {false, "The game is already finished."};
    }

    if (player != activeColor_) {
        return {false, "It is " + colorName(activeColor_) + "'s turn."};
    }

    const auto parsed = interpreter_->parse(command, *board_, activeColor_);
    if (!parsed) {
        GameEvent event{EventType::InvalidMove, activeColor_, "Could not parse move.", std::nullopt};
        notify(event);
        return {false, "Could not parse move. Use e2e4, e7e8Q, O-O or O-O-O."};
    }

    const Move move = *parsed;
    const auto validation = validateMove(*board_, move, activeColor_);
    if (!validation.success) {
        GameEvent event{EventType::InvalidMove, activeColor_, validation.message, move};
        notify(event);
        return validation;
    }

    const auto captured = board_->get(move.to);
    applyMove(*board_, move);

    std::ostringstream message;
    message << colorName(activeColor_) << ": " << moveText(move);
    if (captured) {
        message << " captures " << colorName(captured->color()) << " " << pieceTypeName(captured->type());
    }

    notify(GameEvent{EventType::MoveMade, activeColor_, message.str(), move});

    const Color nextPlayer = opposite(activeColor_);
    const bool nextIsInCheck = isKingInCheck(*board_, nextPlayer);
    const bool nextHasLegalMove = hasAnyLegalMove(nextPlayer);

    if (nextIsInCheck && !nextHasLegalMove) {
        status_ = activeColor_ == Color::White ? GameStatus::WhiteWon : GameStatus::BlackWon;
        notify(GameEvent{EventType::GameOver, activeColor_, colorName(activeColor_) + " wins by checkmate.", move});
        return {true, message.str()};
    }

    if (!nextIsInCheck && !nextHasLegalMove) {
        status_ = GameStatus::Draw;
        notify(GameEvent{EventType::GameOver, activeColor_, "Draw by stalemate.", move});
        return {true, message.str()};
    }

    activeColor_ = nextPlayer;

    if (nextIsInCheck) {
        notify(GameEvent{EventType::Check, activeColor_, colorName(activeColor_) + " king is in check.", move});
    }

    return {true, message.str()};
}

// Возвращает доску только для чтения, чтобы интерфейс не менял состояние напрямую.
const Board& ChessGame::board() const {
    return *board_;
}

// Возвращает сторону, которая должна сделать следующий ход.
Color ChessGame::activeColor() const {
    return activeColor_;
}

// Возвращает текущее состояние партии.
GameStatus ChessGame::status() const {
    return status_;
}

// Добавляет наблюдателя, который будет получать события партии.
void ChessGame::addObserver(std::shared_ptr<GameObserver> observer) {
    if (observer) {
        observers_.push_back(std::move(observer));
    }
}

// Возвращает название варианта шахмат, созданного фабрикой.
const std::string& ChessGame::variantName() const noexcept {
    return variantName_;
}

// Проверяет ход полностью: границы, цвет, правило фигуры, рокировку и безопасность короля.
MoveResult ChessGame::validateMove(const Board& board, const Move& move, Color color) const {
    if (!move.from.isValid() || !move.to.isValid()) {
        return {false, "Move is outside the board."};
    }

    const auto piece = board.get(move.from);
    if (!piece) {
        return {false, "There is no piece on " + move.from.toAlgebraic() + "."};
    }

    if (piece->color() != color) {
        return {false, "That piece belongs to " + colorName(piece->color()) + "."};
    }

    if (board.isOccupiedByColor(move.to, color)) {
        return {false, "Destination square is occupied by your own piece."};
    }

    if (move.promotion && piece->type() != PieceType::Pawn) {
        return {false, "Only pawns can be promoted."};
    }

    if (!piece->canMove(board, move)) {
        return {false, "Illegal move for " + colorName(color) + " " + pieceTypeName(piece->type()) + "."};
    }

    if (isCastlingMove(board, move)) {
        // У рокировки есть дополнительные ограничения безопасности короля.
        if (isKingInCheck(board, color)) {
            return {false, "Castling is not allowed while the king is in check."};
        }

        const int step = move.to.col > move.from.col ? 1 : -1;
        const Position middle{move.from.row, move.from.col + step};
        if (isSquareAttacked(board, middle, opposite(color)) || isSquareAttacked(board, move.to, opposite(color))) {
            return {false, "Castling is not allowed through check."};
        }
    }

    Board candidate = board.clone();
    applyMove(candidate, move);
    // Легальный ход не должен оставлять короля ходящей стороны под шахом.
    if (isKingInCheck(candidate, color)) {
        return {false, "The move leaves your king in check."};
    }

    return {true, "Move is legal."};
}

// Применяет ход к переданной доске; используется и для настоящего хода, и для симуляции.
void ChessGame::applyMove(Board& board, const Move& move) const {
    const auto piece = board.get(move.from);
    if (!piece) {
        return;
    }

    if (isCastlingMove(board, move)) {
        const int rookFromCol = move.to.col > move.from.col ? 7 : 0;
        const int rookToCol = move.to.col > move.from.col ? move.to.col - 1 : move.to.col + 1;
        board.movePiece(move.from, move.to);
        board.movePiece(Position{move.from.row, rookFromCol}, Position{move.from.row, rookToCol});
        return;
    }

    board.movePiece(move.from, move.to);

    if (piece->type() == PieceType::Pawn && (move.to.row == 0 || move.to.row == 7)) {
        const PieceType promotedType = move.promotion.value_or(PieceType::Queen);
        auto promoted = factory_->createPiece(promotedType, piece->color());
        promoted->markMoved();
        board.set(move.to, promoted);
    }
}

// Находит короля и проверяет, атакует ли его соперник.
bool ChessGame::isKingInCheck(const Board& board, Color color) const {
    const auto king = board.findKing(color);
    if (!king) {
        return true;
    }

    return isSquareAttacked(board, *king, opposite(color));
}

// Проверяет, может ли хотя бы одна фигура указанного цвета атаковать клетку.
bool ChessGame::isSquareAttacked(const Board& board, Position position, Color byColor) const {
    // Проверка атаки не равна обычному ходу: пешки атакуют по диагонали
    // даже пустую клетку, а короли атакуют только соседние клетки.
    for (const auto& entry : board.allPieces(byColor)) {
        const Position from = entry.first;
        const auto piece = entry.second;
        const int rowDelta = position.row - from.row;
        const int colDelta = position.col - from.col;
        const int absRow = std::abs(rowDelta);
        const int absCol = std::abs(colDelta);

        switch (piece->type()) {
            case PieceType::Pawn: {
                const int direction = byColor == Color::White ? -1 : 1;
                if (rowDelta == direction && absCol == 1) {
                    return true;
                }
                break;
            }
            case PieceType::Knight:
                if ((absRow == 2 && absCol == 1) || (absRow == 1 && absCol == 2)) {
                    return true;
                }
                break;
            case PieceType::Bishop:
                if (absRow == absCol && board.hasClearPath(from, position)) {
                    return true;
                }
                break;
            case PieceType::Rook:
                if ((rowDelta == 0 || colDelta == 0) && board.hasClearPath(from, position)) {
                    return true;
                }
                break;
            case PieceType::Queen:
                if (((rowDelta == 0 || colDelta == 0) || absRow == absCol) && board.hasClearPath(from, position)) {
                    return true;
                }
                break;
            case PieceType::King:
                if (absRow <= 1 && absCol <= 1 && (absRow + absCol > 0)) {
                    return true;
                }
                break;
        }
    }

    return false;
}

// Нужен для определения мата и пата после сделанного хода.
bool ChessGame::hasAnyLegalMove(Color color) const {
    // Для небольшой консольной игры подходит полный перебор: пробуем каждую клетку назначения.
    for (const auto& entry : board_->allPieces(color)) {
        const Position from = entry.first;
        const auto piece = entry.second;

        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Move move{from, Position{row, col}};
                if (piece->type() == PieceType::Pawn && (row == 0 || row == 7)) {
                    move.promotion = PieceType::Queen;
                }

                if (validateMove(*board_, move, color).success) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Реализация Observer: все подписчики получают одно и то же событие.
void ChessGame::notify(const GameEvent& event) {
    for (const auto& observer : observers_) {
        observer->onEvent(event);
    }
}

// По умолчанию конкретный Builder собирает классические шахматы.
ClassicGameBuilder::ClassicGameBuilder() : factory_(std::make_shared<ClassicChessFactory>()) {
}

// Позволяет подменить фабрику, например на другой вариант шахмат.
GameBuilder& ClassicGameBuilder::withFactory(std::shared_ptr<const ChessFactory> factory) {
    if (factory) {
        factory_ = std::move(factory);
    }
    return *this;
}

// Добавляет наблюдателя, который будет подключен к созданной игре.
GameBuilder& ClassicGameBuilder::addObserver(std::shared_ptr<GameObserver> observer) {
    if (observer) {
        observers_.push_back(std::move(observer));
    }
    return *this;
}

// Создает доску, расставляет фигуры, подключает интерпретатор и наблюдателей.
std::shared_ptr<ChessGame> ClassicGameBuilder::build() const {
    auto board = factory_->createBoard();
    for (const auto& initial : factory_->createInitialPieces()) {
        board->set(initial.position, initial.piece);
    }

    auto game = std::make_shared<ChessGame>(
        std::move(board),
        factory_,
        std::make_unique<AlgebraicNotationInterpreter>(),
        factory_->variantName()
    );

    for (const auto& observer : observers_) {
        game->addObserver(observer);
    }

    return game;
}

// Director знает порядок сборки, но работает только через интерфейс Builder.
std::shared_ptr<ChessGame> GameDirector::constructConsoleGame(
    GameBuilder& builder,
    const std::vector<std::shared_ptr<GameObserver>>& observers
) const {
    builder.withFactory(std::make_shared<ClassicChessFactory>());

    for (const auto& observer : observers) {
        builder.addObserver(observer);
    }

    return builder.build();
}

} // конец namespace chess
