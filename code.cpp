#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

constexpr int Width = 25;
constexpr int Height = 10;
constexpr int FinalTurn = 45;

struct Object {
    int row;
    int column;
    char symbol;
};

class Game {
public:
    explicit Game(unsigned seed) : random(seed) {}

    void draw() const {
        std::vector<std::string> board(Height, std::string(Width, ' '));
        for (const auto& object : objects) {
            board[object.row][object.column] = object.symbol;
        }
        board.back()[ship] = crashed ? 'X' : 'A';

        std::cout << "\nORBIT ZERO\n"
                  << "Level " << level() << "/3    Score " << score
                  << "    Turn " << turn << '/' << FinalTurn << '\n'
                  << '+' << std::string(Width, '-') << "+\n";
        for (const auto& row : board) {
            std::cout << '|' << row << "|\n";
        }
        std::cout << '+' << std::string(Width, '-') << "+\n"
                  << "A ship   O meteorite   * crystal\n";
    }

    void advance(int direction) {
        ++turn;
        ship = std::clamp(ship + direction, 0, Width - 1);
        for (auto& object : objects) {
            ++object.row;
        }

        for (const auto& object : objects) {
            if (object.row == Height - 1 && object.column == ship) {
                if (object.symbol == 'O') {
                    crashed = true;
                } else {
                    score += 25;
                }
            }
        }
        objects.erase(std::remove_if(objects.begin(), objects.end(),
            [this](const Object& object) {
                return object.row >= Height ||
                    (object.row == Height - 1 && object.column == ship &&
                     object.symbol == '*');
            }), objects.end());

        if (crashed) {
            return;
        }

        score += 10;
        spawn('O');
        if (level() >= 2) {
            spawn('O');
        }
        if (level() == 3) {
            spawn('O');
        }
        if (turn % 3 == 1) {
            spawn('*');
        }
    }

    bool finished() const { return crashed || turn == FinalTurn; }

    void result() const {
        std::cout << (crashed ? "Your ship hit a meteorite."
                              : "Mission complete! You crossed the meteorite field.")
                  << "\nFinal score: " << score << '\n';
    }

private:
    int level() const { return std::min(3, 1 + turn / 15); }

    void spawn(char symbol) {
        std::uniform_int_distribution<int> lane(0, Width - 1);
        int column;
        do {
            column = lane(random);
        } while (std::any_of(objects.begin(), objects.end(),
            [column](const Object& object) {
                return object.row == 0 && object.column == column;
            }));
        objects.push_back({0, column, symbol});
    }

    std::mt19937 random;
    std::vector<Object> objects;
    int ship = Width / 2;
    int turn = 0;
    int score = 0;
    bool crashed = false;
};

int main() {
    std::random_device seed;
    std::string command;

    do {
        Game game(seed());
        game.draw();
        while (!game.finished()) {
            std::cout << "[a] left  [d] right  [Enter] wait  [q] quit\n"
                      << "> " << std::flush;
            if (!std::getline(std::cin, command) || command == "q" || command == "Q") {
                return EXIT_SUCCESS;
            }

            int direction = 0;
            if (command == "a" || command == "A") {
                direction = -1;
            } else if (command == "d" || command == "D") {
                direction = 1;
            } else if (!command.empty()) {
                std::cout << "Use a, d, Enter, or q.\n";
                continue;
            }
            game.advance(direction);
            game.draw();
        }
        game.result();
        std::cout << "Play again? [y/N] " << std::flush;
    } while (std::getline(std::cin, command) && (command == "y" || command == "Y"));

    return EXIT_SUCCESS;
}
