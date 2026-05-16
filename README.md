# chessgame

Консольные шахматы на C++17 с демонстрацией паттернов проектирования:

- Abstract Factory
- Builder
- Composite
- Interpreter
- Observer

Игра запускается в терминале, печатает ASCII-доску и принимает простые команды ходов:

```text
e2e4
g1f3
e7e8Q
O-O
O-O-O
```

## Как собрать и запустить

Нужны CMake и компилятор C++17.

```bash
cmake -S . -B build
cmake --build build
./build/chessgame
```

Во время игры доступны команды:

```text
e2e4       сделать ход
e7e8Q      превратить пешку в ферзя, ладью, слона или коня
O-O        короткая рокировка
O-O-O      длинная рокировка
board      показать доску
history    показать историю ходов
help       показать справку
quit       выйти
```

## Пример: детский мат

В игре используется координатная нотация, поэтому детский мат можно ввести так:

```text
e2e4
e7e5
d1h5
b8c6
f1c4
g8f6
h5f7
```

Последний ход `h5f7` означает, что белый ферзь берет пешку на `f7` и ставит мат.

Белые фигуры отображаются заглавными буквами, черные - строчными:

```text
K Q R B N P
k q r b n p
```

## Архитектура

Проект разделен на несколько частей:

```text
include/chess/
  Board.hpp         доска и работа с клетками
  Piece.hpp         фигура и ее правило движения
  Rules.hpp         правила ходов
  Factory.hpp       фабрики шахматных вариантов
  Game.hpp          игра, builder и director
  Interpreter.hpp   разбор пользовательских команд
  Observer.hpp      Subject, Observer и события игры
  Observers.hpp     готовые наблюдатели
  Types.hpp         общие типы: Color, Position, Move

src/
  main.cpp          простой консольный интерфейс
  *.cpp             реализации классов
```

## Где используются паттерны

### Abstract Factory

Файл: `include/chess/Factory.hpp`

`ChessFactory` описывает создание семейства объектов для шахматного варианта:

- доска;
- фигуры;
- начальная расстановка.

Сейчас реализована фабрика `ClassicChessFactory`, которая создает обычные классические шахматы. Если понадобится другой вариант, например шахматы Фишера, можно добавить новую фабрику с тем же интерфейсом.

### Builder

Файл: `include/chess/Game.hpp`

В проекте Builder сделан в классической форме с участниками:

- `GameDirector` - Director, распорядитель сборки;
- `GameBuilder` - Builder, абстрактный интерфейс сборки;
- `ClassicGameBuilder` - ConcreteBuilder, конкретный строитель;
- `ChessGame` - Product, готовая партия.

`GameDirector` задает порядок сборки:

- выбрать фабрику классических шахмат;
- добавить наблюдателей;
- попросить builder создать готовый `ChessGame`.

Пример из `src/main.cpp`:

```cpp
std::vector<std::shared_ptr<Observer>> observers{history, console};

ClassicGameBuilder builder;
GameDirector director;
auto game = director.constructConsoleGame(builder, observers);
```

### Composite

Файл: `include/chess/Rules.hpp`

Структура соответствует классическому Composite:

- `MoveRule` - Component, общий интерфейс `matches`, `add`, `remove`;
- `LineMoveRule`, `KnightMoveRule`, `KingStepMoveRule`, `CastlingMoveRule`, `PawnMoveRule` - Primitive/Leaf;
- `CompositeMoveRule` - Composite, хранит дочерние правила `children`;
- `ClassicChessFactory` - Client, собирает составные правила для фигур.

`CompositeMoveRule` объединяет несколько правил движения в одно. Это удобно для фигур, которые ходят несколькими способами.

Например ферзь ходит как ладья и как слон:

```cpp
auto rule = std::make_shared<CompositeMoveRule>();
rule->add(std::make_shared<LineMoveRule>(LineKind::Straight));
rule->add(std::make_shared<LineMoveRule>(LineKind::Diagonal));
```

Король тоже использует композицию: обычный шаг короля + рокировка.
White Queen
└── CompositeMoveRule
    ├── LineMoveRule(Straight)
    └── LineMoveRule(Diagonal)

White King
└── CompositeMoveRule
    ├── KingStepMoveRule
    └── CastlingMoveRule

White Rook
└── LineMoveRule(Straight)

White Bishop
└── LineMoveRule(Diagonal)

White Knight
└── KnightMoveRule

White Pawn
└── PawnMoveRule
### Interpreter

Файл: `include/chess/Interpreter.hpp`

`AlgebraicNotationInterpreter` разбирает строковую команду пользователя и превращает ее в объект `Move`.

Поддерживаются:

- координатные ходы: `e2e4`, `g1f3`;
- взятия в координатной форме: `e4xd5`;
- превращение пешки: `e7e8Q`, `e7e8=Q`;
- рокировка: `O-O`, `O-O-O`.

Структура соответствует классическому Interpreter:

- `ChessGame` - Client, вызывает интерпретатор перед проверкой хода;
- `InterpreterContext` - Context, хранит входную строку, доску, активный цвет и результат;
- `AbstractExpression` - общий интерфейс выражений;
- `TerminalExpression` - базовый класс для конкретных команд;
- `CastleTerminalExpression` - терминальное выражение для рокировки;
- `CoordinateTerminalExpression` - терминальное выражение для координатного хода;
- `MoveCommandExpression` - CompoundExpression, хранит `elements` и по очереди делегирует им разбор.

### Observer

Файлы: `include/chess/Observer.hpp`, `include/chess/Observers.hpp`

Структура соответствует классическому Observer:

- `Subject` - хранит список наблюдателей и методы `attach`, `detach`, `notify`;
- `Observer` - общий интерфейс с методом `update`;
- `ChessGame` - ConcreteSubject, хранит последнее событие как `subjectState`;
- `MoveHistoryObserver` и `ConsoleEventObserver` - ConcreteObserver;
- `GameEvent` - состояние, которое наблюдатели получают через `subject->getState()`.

`ChessGame` меняет состояние и вызывает `notify()` при событиях:

- ход сделан;
- шах;
- партия завершена;
- ошибка хода.

Сейчас есть два конкретных наблюдателя:

- `MoveHistoryObserver` в `update()` читает `subject->getState()` и сохраняет историю ходов;
- `ConsoleEventObserver` в `update()` читает `subject->getState()` и печатает важные события в консоль.

## Что уже реализовано

- начальная расстановка классических шахмат;
- ходы всех фигур;
- взятия;
- превращение пешки;
- короткая и длинная рокировка;
- запрет ходов, оставляющих своего короля под шахом;
- определение шаха;
- определение мата и пата;
- история ходов;
- консольный интерфейс.

Упрощение: взятие на проходе (`en passant`) пока не реализовано.
