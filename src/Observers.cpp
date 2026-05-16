// Файл Observers.cpp: реализует наблюдателей для истории ходов и консольных событий.
#include "chess/Observers.hpp"

#include <iostream>

namespace chess {

// Update(): берет subjectState у Subject и сохраняет только события истории.
void MoveHistoryObserver::update() {
    if (!subject() || !subject()->getState()) {
        return;
    }

    observerState_ = subject()->getState();
    if (observerState_->type == EventType::MoveMade || observerState_->type == EventType::GameOver) {
        history_.push_back(observerState_->message);
    }
}

// Дает интерфейсу доступ к истории без копирования вектора.
const std::vector<std::string>& MoveHistoryObserver::history() const noexcept {
    return history_;
}

// Update(): берет subjectState у Subject и печатает важные события.
void ConsoleEventObserver::update() {
    if (!subject() || !subject()->getState()) {
        return;
    }

    observerState_ = subject()->getState();
    if (
        observerState_->type == EventType::MoveMade
        || observerState_->type == EventType::Check
        || observerState_->type == EventType::GameOver
    ) {
        std::cout << observerState_->message << '\n';
    }
}

} // конец namespace chess
