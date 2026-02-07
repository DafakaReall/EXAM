#include <iostream>
#include <conio.h> // Для роботи з клавіатурою (_kbhit, _getch)
#include <windows.h>
#include <deque> // Для зберігання тіла змійки

class Point {
public:
	int x, y; 

	Point(int x = 0, int y = 0) : x(x), y(y) {} 
    
	bool operator==(const Point& other) const { 
		return x == other.x && y == other.y; // Порівнюємо координати двох точок
    }
};

class Snake {
private:
	std::deque<Point> body; // Використовуємо deque для зберігання тіла змійки, де перший елемент - голова
    char direction;

public:
    Snake(int startX, int startY) {
        body.push_back(Point(startX, startY));
        body.push_back(Point(startX - 1, startY));
        body.push_back(Point(startX - 2, startY));
		direction = 'R'; // Початковий напрямок - вправо
    }

    void setDirection(char dir) {
		// Забороняємо змінювати напрямок на протилежний
        if (direction == 'U' && dir == 'D') return;
        if (direction == 'D' && dir == 'U') return;
        if (direction == 'L' && dir == 'R') return;
        if (direction == 'R' && dir == 'L') return;
        direction = dir;
    }

    char getDirection() const {
        return direction;
    }

    Point getHead() const {
        return body.front();
    }

    bool checkSelfCollision() const {
		// Перевіряємо, чи голова змійки не співпадає з будь-якою іншою частиною тіла
        Point head = body.front();
        for (size_t i = 1; i < body.size(); i++) {
            if (body[i] == head) {
                return true;
            }
        }
        return false;
    }

    void move(bool ateFood) {
        Point head = body.front();
        Point newHead = head;
		// Рухаємо голову в залежності від напрямку
        switch (direction) {
        case 'U': newHead.y--; break;
        case 'D': newHead.y++; break;
        case 'L': newHead.x--; break;
        case 'R': newHead.x++; break;
        }

        body.push_front(newHead);

        if (!ateFood) {
            body.pop_back();
        }
    }

    const std::deque<Point>& getBody() const {
        return body;
    }
};

class Food {
private:
	Point position; // Позиція їжі

public:
    Food() {
        spawn();
    }
	// Генеруємо випадкову позицію для їжі в межах ігрового поля
    void spawn() {
        position.x = rand() % 38 + 1;
        position.y = rand() % 18 + 1;
    }
	// Повертаємо поточну позицію їжі
    Point getPosition() const {
        return position;
    }
};

class Game {
private:
    const int width = 40;
    const int height = 20;
    Snake snake;
    Food food;
    bool gameOver;
    int score;

    void setCursorPosition(int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }
	// Ховаємо курсор, щоб він не заважав під час гри
    void hideCursor() {
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
		cursorInfo.bVisible = false;// Ховаємо курсор
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    }

public:
    Game() : snake(width / 2, height / 2), gameOver(false), score(0) {
		hideCursor(); // Ховаємо курсор при створенні гри
    }

    void processInput() {
		if (_kbhit()) { // Перевіряємо, чи була натиснута клавіша
			char key = _getch(); // Отримуємо код натиснутої клавіші
            switch (key) {
            case 'w': case 'W': snake.setDirection('U'); break;
            case 's': case 'S': snake.setDirection('D'); break;
            case 'a': case 'A': snake.setDirection('L'); break;
            case 'd': case 'D': snake.setDirection('R'); break;
            case 'x': case 'X': gameOver = true; break;
            }
        }
    }

    void update() {
        Point head = snake.getHead();
        bool ateFood = (head == food.getPosition());

        snake.move(ateFood);

        if (ateFood) {
            score += 1;
            food.spawn();
        }

        head = snake.getHead();
		// Перевіряємо, чи голова змійки не вийшла за межі ігрового поля
        if (head.x <= 0 || head.x >= width - 1 || head.y <= 0 || head.y >= height - 1) {
            gameOver = true;
        }
		// Перевіряємо, чи змійка не зіткнулася сама з собою
        if (snake.checkSelfCollision()) {
            gameOver = true;
        }
    }

    void draw() {
        setCursorPosition(0, 0);
		// Малюємо ігрове поле, змійку та їжу (Ігрове поле 40х20, де # - стіни, O - голова змійки, o - тіло змійки, + - їжа)
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                    std::cout << "#";
                }
                else {
                    bool isSnake = false;
                    const std::deque<Point>& body = snake.getBody();

                    for (size_t i = 0; i < body.size(); i++) {
                        if (body[i].x == x && body[i].y == y) {
                            if (i == 0) {
                                std::cout << "O";
                            }
                            else {
                                std::cout << "o";
                            }
                            isSnake = true;
                            break;
                        }
                    }

                    if (!isSnake) {
                        Point foodPos = food.getPosition();
                        if (foodPos.x == x && foodPos.y == y) {
                            std::cout << "+";
                        }
                        else {
                            std::cout << " ";
                        }
                    }
                }
            }
            std::cout << std::endl;
        }

        std::cout << "Score: " << score << "  ";
        std::cout << "Control: W/A/S/D, Exit: X" << std::endl;
    }

    void run() {
        while (!gameOver) {
            processInput();
            update();
            draw();
            Sleep(100);
        }

        setCursorPosition(0, height + 2);
        std::cout << "\nGame Over! Your score: " << score << std::endl;
    }
};

int main() {
	srand(time(0));// Ініціалізуємо генератор випадкових чисел

    std::cout << " == = SNAKE == = " << std::endl;
    std::cout << "Controls: W(up), S(down), A(left), D(right)" << std::endl;
    std::cout << "Press any key to start..." << std::endl;
	_getch();// Чекаємо на натискання будь-якої клавіші для початку гри

    system("cls");

    Game game;
    game.run();

    return 0;
}
