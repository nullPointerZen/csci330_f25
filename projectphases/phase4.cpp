#include <iostream>
#include <deque>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <limits>

struct Position {
    int x, y;
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    bool operator<(const Position& other) const {
        return std::tie(x, y) < std::tie(other.x, other.y);
    }
};

class SnakeGame {
    std::deque<Position> snake;
    std::set<Position> snakeSet;
    std::vector<char> moveHistory;
    Position food;
    int width, height;
    int score = 0;
    char lastDirection = 'd';

    std::map<char, Position> directions = {
        {'w', {0, -1}}, {'s', {0, 1}},
        {'a', {-1, 0}}, {'d', {1, 0}}
    };

public:
    SnakeGame(int w, int h) : width(w), height(h) {
        std::srand(std::time(nullptr));
        // Snake starts as a single block at a random location
        Position start = {std::rand() % width, std::rand() % height};
        snake.push_back(start);
        snakeSet.insert(start);
        spawnFood();
    }

    void spawnFood() {
        do {
            food = {std::rand() % width, std::rand() % height};
        } while (snakeSet.count(food));
    }

    bool move(char direction) {
        std::map<char, char> opposite = {{'w','s'}, {'s','w'}, {'a','d'}, {'d','a'}};
        if (direction == opposite[lastDirection]) {
            std::cout << "Can't reverse direction!\n";
            return true;
        }

        if (!directions.count(direction)) {
            std::cout << "Invalid direction. Use w/a/s/d.\n";
            return true;
        }

        Position delta = directions[direction];
        Position head = {snake.front().x + delta.x, snake.front().y + delta.y};

        if (head.x < 0 || head.x >= width || head.y < 0 || head.y >= height) {
            std::cout << "You hit a wall!\n";
            return false;
        }

        if (snakeSet.count(head)) {
            std::cout << "You ran into yourself!\n";
            return false;
        }

        snake.push_front(head);
        snakeSet.insert(head);
        moveHistory.push_back(direction);
        lastDirection = direction;

        if (head == food) {
            score++;
            spawnFood();
        } else {
            Position tail = snake.back();
            snake.pop_back();
            snakeSet.erase(tail);
        }

        return true;
    }

    void printState() const {
        std::cout << "Score: " << score << "\n";
        std::cout << "Snake head: (" << snake.front().x << ", " << snake.front().y << ")\n";
        std::cout << "Food: (" << food.x << ", " << food.y << ")\n";
        checkWallProximity();
    }

    void printHistory() const {
        std::cout << "Moves: ";
        for (char c : moveHistory) std::cout << c << ' ';
        std::cout << "\n";
    }

    // Countdown system: tells how many blocks until wall in each direction
    void checkWallProximity() const {
        Position head = snake.front();

        int leftDist = head.x;
        int rightDist = width - 1 - head.x;
        int upDist = head.y;
        int downDist = height - 1 - head.y;

        if (leftDist <= 3) {
            std::cout << leftDist << " blocks to your left until wall\n";
        }
        if (rightDist <= 3) {
            std::cout << rightDist << " blocks to your right until wall\n";
        }
        if (upDist <= 3) {
            std::cout << upDist << " blocks above until wall\n";
        }
        if (downDist <= 3) {
            std::cout << downDist << " blocks below until wall\n";
        }
    }
};

int main() {
    std::unique_ptr<SnakeGame> game = std::make_unique<SnakeGame>(10, 10);

    while (true) {
        game->printState();
        std::cout << "Move (w/a/s/d, q to quit): ";

        char input;
        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Input error. Please enter w/a/s/d or q.\n";
            continue;
        }

        if (input == 'q') {
            std::cout << "Quitting game.\n";
            break;
        }

        if (!game->move(input)) {
            std::cout << "Game Over!\n";
            game->printHistory();
            break;
        }
    }

    return 0;
}