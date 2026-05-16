// Файл main.cpp: содержит простой консольный интерфейс для игры.
#include "chess/Game.hpp"
#include "chess/Observers.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

// Нормализует служебные команды интерфейса: help, board, history, quit.
std::string normalizedCommand(std::string value) {
    value.erase(value.begin(), std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch);
    }));
    value.erase(std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base(), value.end());

    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });

    return value;
}

// Печатает краткую справку по консольным командам.
void printHelp() {
    std::cout
        << "Commands:\n"
        << "  e2e4       move a piece\n"
        << "  e7e8Q      promote a pawn to queen, rook, bishop or knight\n"
        << "  O-O        short castling\n"
        << "  O-O-O      long castling\n"
        << "  board      print board\n"
        << "  history    print move history\n"
        << "  help       print this help\n"
        << "  quit       exit\n";
}

} // конец анонимного namespace

int main() {
    using namespace chess;

    // Наблюдатели подключаются через Builder и получают события от ChessGame.
    auto history = std::make_shared<MoveHistoryObserver>();
    auto console = std::make_shared<ConsoleEventObserver>();
    std::vector<std::shared_ptr<GameObserver>> observers{history, console};

    // Director задает порядок сборки, а ConcreteBuilder создает конкретную игру.
    ClassicGameBuilder builder;
    GameDirector director;
    auto game = director.constructConsoleGame(builder, observers);

    std::cout << "Chessgame - classic chess in console\n";
    printHelp();
    std::cout << '\n' << game->board().render() << '\n';

    std::string input;
    while (game->status() == GameStatus::InProgress) {
        std::cout << colorName(game->activeColor()) << "> ";
        if (!std::getline(std::cin, input)) {
            break;
        }

        const auto command = normalizedCommand(input);
        if (command.empty()) {
            continue;
        }

        if (command == "quit" || command == "exit") {
            break;
        }

        if (command == "help") {
            printHelp();
            continue;
        }

        if (command == "board") {
            std::cout << game->board().render() << '\n';
            continue;
        }

        if (command == "history") {
            const auto& moves = history->history();
            if (moves.empty()) {
                std::cout << "History is empty.\n";
            } else {
                for (std::size_t index = 0; index < moves.size(); ++index) {
                    std::cout << index + 1 << ". " << moves[index] << '\n';
                }
            }
            continue;
        }

        // Все, что не является служебной командой интерфейса, считаем шахматным ходом.
        const auto result = game->submitMove(game->activeColor(), input);
        if (!result.success) {
            std::cout << "Error: " << result.message << "\n\n";
            continue;
        }

        std::cout << '\n' << game->board().render() << '\n';
    }

    std::cout << "Goodbye.\n";
    return 0;
}
