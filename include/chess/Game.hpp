// Файл Game.hpp: описывает основной класс партии и строитель игры.
#pragma once

#include "chess/Board.hpp"
#include "chess/Factory.hpp"
#include "chess/Interpreter.hpp"
#include "chess/Observer.hpp"
#include "chess/Types.hpp"

#include <memory>
#include <string>
#include <vector>

namespace chess {

// Основная модель партии: хранит доску, очередь хода, статус и наблюдателей.
class ChessGame {
public:
    // Получает уже созданные зависимости от GameBuilder.
    ChessGame(
        std::unique_ptr<Board> board,
        std::shared_ptr<const ChessFactory> factory,
        std::unique_ptr<MoveInterpreter> interpreter,
        std::string variantName
    );

    // Главная точка входа: принять команду игрока и попробовать выполнить ход.
    MoveResult submitMove(Color player, const std::string& command);
    // Возвращает текущее состояние доски для отображения.
    const Board& board() const;
    // Возвращает цвет игрока, который должен ходить сейчас.
    Color activeColor() const;
    // Возвращает состояние партии: идет, победа или ничья.
    GameStatus status() const;

    // Подписывает наблюдателя на события игры.
    void addObserver(std::shared_ptr<GameObserver> observer);
    // Название шахматного варианта, созданного фабрикой.
    const std::string& variantName() const noexcept;

private:
    // Проверяет один ход без изменения настоящей доски.
    MoveResult validateMove(const Board& board, const Move& move, Color color) const;
    // Применяет уже проверенный ход к доске.
    void applyMove(Board& board, const Move& move) const;
    // Проверяет, находится ли король указанного цвета под шахом.
    bool isKingInCheck(const Board& board, Color color) const;
    // Проверяет, атакована ли клетка фигурами указанного цвета.
    bool isSquareAttacked(const Board& board, Position position, Color byColor) const;
    // Проверяет, есть ли у стороны хотя бы один легальный ход.
    bool hasAnyLegalMove(Color color) const;
    // Рассылает событие всем наблюдателям.
    void notify(const GameEvent& event);

    std::unique_ptr<Board> board_;
    std::shared_ptr<const ChessFactory> factory_;
    std::unique_ptr<MoveInterpreter> interpreter_;
    std::vector<std::shared_ptr<GameObserver>> observers_;
    Color activeColor_ = Color::White;
    GameStatus status_ = GameStatus::InProgress;
    std::string variantName_;
};

// Builder: абстрактный интерфейс для пошаговой сборки продукта ChessGame.
class GameBuilder {
public:
    virtual ~GameBuilder() = default;

    // Строитель: позволяет расширять настройку игры без огромного конструктора.
    virtual GameBuilder& withFactory(std::shared_ptr<const ChessFactory> factory) = 0;
    virtual GameBuilder& addObserver(std::shared_ptr<GameObserver> observer) = 0;

    virtual std::shared_ptr<ChessGame> build() const = 0;
};

// ConcreteBuilder: конкретный строитель обычной шахматной партии.
class ClassicGameBuilder : public GameBuilder {
public:
    ClassicGameBuilder();

    GameBuilder& withFactory(std::shared_ptr<const ChessFactory> factory) override;
    GameBuilder& addObserver(std::shared_ptr<GameObserver> observer) override;

    std::shared_ptr<ChessGame> build() const override;

private:
    std::shared_ptr<const ChessFactory> factory_;
    std::vector<std::shared_ptr<GameObserver>> observers_;
};

// Director: задает порядок сборки игры через интерфейс GameBuilder.
class GameDirector {
public:
    std::shared_ptr<ChessGame> constructConsoleGame(
        GameBuilder& builder,
        const std::vector<std::shared_ptr<GameObserver>>& observers
    ) const;
};

} // конец namespace chess
