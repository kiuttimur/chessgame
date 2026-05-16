// Файл Observer.hpp: описывает события игры и интерфейс наблюдателя.
#pragma once

#include "chess/Types.hpp"

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace chess {

// Тип события, которое ChessGame отправляет наблюдателям.
enum class EventType {
    MoveMade,
    Check,
    GameOver,
    InvalidMove
};

// Данные события: тип, активный игрок, текст и ход, если он есть.
struct GameEvent {
    EventType type;
    Color actor;
    std::string message;
    std::optional<Move> move;
};

class Subject;

// Observer: общий интерфейс наблюдателя с методом Update().
class Observer {
public:
    virtual ~Observer() = default;

    // Subject вызывает update(), когда его состояние изменилось.
    virtual void update() = 0;

    // Связь с Subject нужна, чтобы ConcreteObserver мог получить состояние через getState().
    void setSubject(const Subject* subject) noexcept {
        subject_ = subject;
    }

protected:
    const Subject* subject() const noexcept {
        return subject_;
    }

private:
    const Subject* subject_ = nullptr;
};

// Subject: хранит список наблюдателей и рассылает им уведомления.
class Subject {
public:
    virtual ~Subject() = default;

    // Attach(Observer): подписывает наблюдателя.
    void attach(std::shared_ptr<Observer> observer) {
        if (!observer) {
            return;
        }

        observer->setSubject(this);
        observers_.push_back(std::move(observer));
    }

    // Detach(Observer): отписывает наблюдателя.
    void detach(const std::shared_ptr<Observer>& observer) {
        if (!observer) {
            return;
        }

        observer->setSubject(nullptr);
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), observer),
            observers_.end()
        );
    }

    // Notify(): вызывает Update() у всех наблюдателей.
    void notify() const {
        for (const auto& observer : observers_) {
            if (observer) {
                observer->update();
            }
        }
    }

    // ConcreteObserver читает состояние Subject через этот метод.
    virtual const std::optional<GameEvent>& getState() const noexcept = 0;

private:
    std::vector<std::shared_ptr<Observer>> observers_;
};

} // конец namespace chess
