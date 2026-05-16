// Файл Observers.hpp: содержит готовых наблюдателей для консоли и истории ходов.
#pragma once

#include "chess/Observer.hpp"

#include <string>
#include <vector>

namespace chess {

// Наблюдатель, который сохраняет историю успешных ходов и завершения игры.
class MoveHistoryObserver : public Observer {
public:
    // Update(): берет последнее состояние Subject и добавляет нужные сообщения в историю.
    void update() override;
    // Возвращает накопленную историю ходов.
    const std::vector<std::string>& history() const noexcept;

private:
    std::optional<GameEvent> observerState_;
    std::vector<std::string> history_;
};

// Наблюдатель, который печатает важные события прямо в консоль.
class ConsoleEventObserver : public Observer {
public:
    // Update(): берет последнее состояние Subject и выводит ход, шах или завершение партии.
    void update() override;

private:
    std::optional<GameEvent> observerState_;
};

} // конец namespace chess
