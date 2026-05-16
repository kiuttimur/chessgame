// Файл Observers.hpp: содержит готовых наблюдателей для консоли и истории ходов.
#pragma once

#include "chess/Observer.hpp"

#include <string>
#include <vector>

namespace chess {

// Наблюдатель, который сохраняет историю успешных ходов и завершения игры.
class MoveHistoryObserver : public GameObserver {
public:
    // Реагирует на события ChessGame и добавляет нужные сообщения в историю.
    void onEvent(const GameEvent& event) override;
    // Возвращает накопленную историю ходов.
    const std::vector<std::string>& history() const noexcept;

private:
    std::vector<std::string> history_;
};

// Наблюдатель, который печатает важные события прямо в консоль.
class ConsoleEventObserver : public GameObserver {
public:
    // Выводит ход, шах или завершение партии.
    void onEvent(const GameEvent& event) override;
};

} // конец namespace chess
