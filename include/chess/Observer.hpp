// Файл Observer.hpp: описывает события игры и интерфейс наблюдателя.
#pragma once

#include "chess/Types.hpp"

#include <optional>
#include <string>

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

class GameObserver {
public:
    virtual ~GameObserver() = default;
    // Наблюдатель: ChessGame публикует события, не зная код интерфейса или истории.
    virtual void onEvent(const GameEvent& event) = 0;
};

} // конец namespace chess
