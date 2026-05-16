// Файл Observers.cpp: реализует наблюдателей для истории ходов и консольных событий.
#include "chess/Observers.hpp"

#include <iostream>

namespace chess {

// Сохраняет только события, которые должны быть видны в истории партии.
void MoveHistoryObserver::onEvent(const GameEvent& event) {
    if (event.type == EventType::MoveMade || event.type == EventType::GameOver) {
        history_.push_back(event.message);
    }
}

// Дает интерфейсу доступ к истории без копирования вектора.
const std::vector<std::string>& MoveHistoryObserver::history() const noexcept {
    return history_;
}

// Печатает только важные игровые события, ошибки показывает main.cpp.
void ConsoleEventObserver::onEvent(const GameEvent& event) {
    if (event.type == EventType::MoveMade || event.type == EventType::Check || event.type == EventType::GameOver) {
        std::cout << event.message << '\n';
    }
}

} // конец namespace chess
