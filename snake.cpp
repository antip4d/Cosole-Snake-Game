#include <iostream>
#include <vector>
#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

double currentTime = 0;
int currentScore = 0;
bool gameLose = false;
bool gamePause = false;
enum Direction {UP, DOWN, LEFT, RIGHT};
Direction currentDirection = RIGHT;
Direction newDirection = RIGHT;
const int width = 100;
const int height = 25;

void handleInput();
void logicGame();
void setup();
void draw();
void gameOverScreen();

int main()
{
	setup();
	clock_t startTime = clock();
	while (!gameLose)
	{
		handleInput();
		logicGame();
		draw();
		currentTime = (double)(clock() - startTime) / CLOCKS_PER_SEC;
		Sleep(150);
	}
	gameOverScreen();
}

void handleInput()
{
	if (_kbhit())
	{
		char key = _getch();
		switch (key)
		{
			case 'w': case 'W': 
				if (currentDirection != DOWN) newDirection = UP;
				break;
			case 's': case 'S':
				if (currentDirection != UP) newDirection = DOWN;
				break;
			case 'a': case 'A':
				if (currentDirection != RIGHT) newDirection = LEFT;
				break;
			case 'd': case 'D':
				if (currentDirection != LEFT) newDirection = RIGHT;
				break;


		}
	}
}
struct Position
{
	int x;
	int y;
	char symbol;
};
Position food;
std::vector<Position> snake;
std::vector<Position> prevSnake;
void logicGame()
{
	if (snake.back().x == food.x && snake.back().y == food.y)
	{
		currentScore += 1;
		Position newSegment = snake[snake.size() - 2];
		snake.insert(snake.end() - 1, newSegment);
		food.x = rand() % (width - 1);
		food.y = rand() % (height - 1);
		return;
	}
	int x = snake.back().x;
	int y = snake.back().y;
	snake.back().symbol = '@';
	currentDirection = newDirection;
	if (currentDirection == RIGHT)
	{
		snake.push_back({ x + 1,y ,'>'});
	}
	else if (currentDirection == UP)
	{
		snake.push_back({x,y-1,'^'});
	}
	else if (currentDirection == DOWN)
	{
		snake.push_back({x,y+1,'V'});
	}
	else if (currentDirection == LEFT)
	{
		snake.push_back({x-1,y,'<'});
	}
	
	
	snake.erase(snake.begin());
	if (snake.back().x == 0 || snake.back().x == width || snake.back().y == height || snake.back().y == 0)
	{
		gameLose = true;
	}


}

void setup() 
{
	using namespace std;
	
	snake.push_back({ 20,1, '@'});
	snake.push_back({ 21,1, '@'});
	snake.push_back({ 22,2, '>'});
	food = { 30,10,'$' };

	
	for (size_t i = 0; i < width; i++)
	{
		cout << '-';
	}
	cout << '\n';
	for (size_t i = 0; i < height; i++)
	{
		cout << '|';
		for (size_t j = 0; j < width; j++)
		{
			cout << ' ';
		}
		cout << '|' << '\n';
	}
	cout << '\n';
	for (size_t i = 0; i < width; i++)
	{
		cout << '-';
	}

}

void draw()
{
	using namespace std;
	static HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
	for (auto& segment : prevSnake)
	{
		COORD coord = { (SHORT)segment.x, (SHORT)segment.y };
		SetConsoleCursorPosition(hconsole, coord);
		cout << ' ';
	}
	for (auto& segment : snake)
	{
		COORD coord = { (SHORT)segment.x, (SHORT)segment.y };
		SetConsoleCursorPosition(hconsole, coord);
		cout << segment.symbol;
	}
	COORD coord = { (SHORT)food.x, (SHORT)food.y };
	SetConsoleCursorPosition(hconsole, coord);
	cout << food.symbol;
	COORD infoCOORD = { 0 , (SHORT)(height + 3) };
	SetConsoleCursorPosition(hconsole,infoCOORD);
	cout << "Time:" << currentTime << "   Score:" << currentScore;
	prevSnake = snake;
}


double time()
{
	return 0;
}

double score()
{
	return 0;
}

void showMenu()
{

}

void gameOverScreen()
{

}

