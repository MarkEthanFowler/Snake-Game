#include <iostream>
#include <conio.h> //For _kbhit() and _getch() for windows only
#include <Windows.h> //for Sleep()

using namespace std;

//Create the game constants
const int WIDTH = 20;
const int HEIGHT = 10;

//Structs
struct Node {
    int x;
    int y;
    Node* next; 
};

struct Food {
    int x;
    int y;
};

//Enums
enum Direction {
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

//Global Games state
Node* snakeHead = nullptr;
Food food;
Direction dir;
bool gameOver = false;
int score = 0;

//add a new segment at the head position
void addSegment(int x, int y)
{
    Node* newNode = new Node;//dynamic allocation
    newNode->x = x;
    newNode->y = y;
    newNode->next = snakeHead; //point to the old snake head
    snakeHead = newNode;//new node becomes the head
}

//remove the last segment of the snake
void removeTails()
{
    if (snakeHead == nullptr)
    {
        return;
    }

    if (snakeHead->next == nullptr)
    {
        return;
    }

    //walk until current->next is the last node
    Node* current = snakeHead;
    while (current->next->next != nullptr)
    {
        current = current->next;
    }

    Node* tail = current->next;//last node
    current->next = nullptr;//second to last is now last
    delete tail;//free
}

//check if any body segment is at x,y
bool isBodyAt(int x, int y)
{
    Node* current = snakeHead->next;
    while (current != nullptr)
    {
        if (current->x == x && current->y == y)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

//free all snake nods at the end of the game
void freeSnake()
{
    while (snakeHead != nullptr)
    {
        Node* temp = snakeHead;
        snakeHead = snakeHead->next;
        delete temp;
    }
}

bool checkSelfCollision()
{
    return isBodyAt(snakeHead->x, snakeHead->y);
}

void placeFoodRandom()
{
    while (true)
    {
        int fx = rand() % WIDTH;
        int fy = rand() % HEIGHT;

        //check the position is on the snake
        bool onSnake = false;
        Node* current = snakeHead;
        while (current != nullptr)
        {
            if (current->x == fx && current->y == fy)
            {
                onSnake = true;
                break;
            }
            current = current->next;
        }

        //if not on the snake place the food here
        if (!onSnake)
        {
            food.x = fx;
            food.y = fy;
            return;
        }
    }
}

void initGame()
{
    srand(static_cast<unsigned int>(time(nullptr))); //seed RNG once

    gameOver = false;
    dir = STOP;
    score = 0;

    //Create the snakes head dynamically (ptr + structs)
    snakeHead = new Node;
    snakeHead->x = WIDTH / 2;
    snakeHead->y = HEIGHT / 2;
    snakeHead->next = nullptr;

    placeFoodRandom();
}

void draw()
{
    system("cls");//clears the screen

    //Top border
    for (int i = 0; i < WIDTH + 2; i++)
    {
        cout << "#";
    }
    cout << endl;

    //left border
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (x == 0)
            {
                cout << "#";
            }

            //Draw sname head (using pointer to struct)
            if (snakeHead->x == x && snakeHead->y == y)
            {
                cout << "O";//head
            }
            else if (isBodyAt(x, y))
            {
                cout << "o";//body segment
            }
            //draw food
            else if (food.x == x && food.y == y)
            {
                cout << "F";
            }
            else
            {
                cout << " ";
            }

            if (x == WIDTH - 1)
            {
                cout << "#";
            }
        }
        cout << endl;
    }

    for (int i = 0; i < WIDTH + 2; i++)
    {
        cout << "#";
    }
    cout << endl;

    cout << "Score: " << score << endl;
    cout << "Use WASD to move. ESC to quit." << endl;
}

void input()
{
    if (_kbhit())//non-blocking key check
    {
        int ch = _getch();
        switch (ch)
        {
            case 'a':
            case 'A':
                dir = LEFT;
                break;
            case 'd':
            case 'D':
                dir = RIGHT;
                break;
            case 'w':
            case 'W':
                dir = UP;
                break;
            case 's':
            case 'S':
                dir = DOWN;
                break;
            case 27://escape key
                gameOver = true;
                break;
            default:
                break;
        }
    }
}

void logic()
{
    if (dir == STOP)
    {
        return;
    }

    //move snake one step
    int newX = snakeHead->x;
    int newY = snakeHead->y;

    switch (dir)
    {
        case LEFT : newX--; break;
        case RIGHT: newX++; break;
        case UP: newY--; break;
        case DOWN: newY++; break;
    }

    //check for wall collision
    if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT)
    {
        gameOver = true;
        return;
    }

    //add bew head segment at the new position
    addSegment(newX, newY);

    //check if head reaches food
    if (snakeHead->x == food.x && snakeHead->y == food.y)
    {
        score += 10;

        placeFoodRandom();
    }
    else
    {
        removeTails();
    }

    if (checkSelfCollision())
    {
        gameOver = true;
    }

    //update head poition
    snakeHead->x = newX;
    snakeHead->y = newY;

    //check if head reaches food(make snake grow later)
    if (snakeHead->x == food.x && snakeHead->y == food.y)
    {
        score += 10;

        placeFoodRandom();

    }
}

int main()
{
    initGame();

    while (!gameOver)
    {
        draw();
        input();
        logic();
        Sleep(150);//control speed
    }

    cout << "Game Over! Final Score: " << score << endl;

    freeSnake();//clean linked list

    system("pause");
    return 0;
}

