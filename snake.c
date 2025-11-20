#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>  // 用于sleep()函数
#include <termios.h>  // 用于终端控制
#include <fcntl.h>    // 用于非阻塞输入

#define WIDTH 20
#define HEIGHT 20
#define INITIAL_LENGTH 3

// 方向枚举
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

// 坐标结构体
typedef struct {
    int x;
    int y;
} Position;

// 游戏状态
Position snake[100];  // 蛇身
Position food;        // 食物位置
int snakeLength;      // 蛇的长度
Direction direction;  // 当前方向
int score;            // 得分
bool gameOver;        // 游戏结束标志

// 设置终端为非阻塞模式
void set_nonblocking_mode() {
    struct termios ttystate;
    tcgetattr(STDIN_FILENO, &ttystate);
    ttystate.c_lflag &= ~(ICANON | ECHO);
    ttystate.c_cc[VMIN] = 1;
    tcsetattr(STDIN_FILENO, TCSANOW, &ttystate);
}

// 恢复终端设置
void reset_terminal_mode() {
    struct termios ttystate;
    tcgetattr(STDIN_FILENO, &ttystate);
    ttystate.c_lflag |= ICANON | ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &ttystate);
}

// 检查是否有按键输入
int kbhit() {
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
}

// 初始化游戏
void init() {
    // 初始化蛇的位置
    snakeLength = INITIAL_LENGTH;
    for (int i = 0; i < snakeLength; i++) {
        snake[i].x = WIDTH / 2 - i;
        snake[i].y = HEIGHT / 2;
    }
    
    // 初始方向向右
    direction = RIGHT;
    
    // 初始化分数
    score = 0;
    
    // 生成第一个食物
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
    
    // 游戏未结束
    gameOver = false;
    
    // 设置终端模式
    set_nonblocking_mode();
}

// 绘制游戏界面
void draw() {
    system("clear");  // Linux下的清屏命令
    
    // 绘制上边界
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // 绘制游戏区域
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");  // 左边界
        for (int x = 0; x < WIDTH; x++) {
            // 检查是否是蛇头
            if (x == snake[0].x && y == snake[0].y) {
                printf("O");
            }
            // 检查是否是蛇身
            else {
                bool isSnakeBody = false;
                for (int i = 1; i < snakeLength; i++) {
                    if (x == snake[i].x && y == snake[i].y) {
                        printf("o");
                        isSnakeBody = true;
                        break;
                    }
                }
                // 检查是否是食物
                if (!isSnakeBody && x == food.x && y == food.y) {
                    printf("*");
                }
                // 空白区域
                else if (!isSnakeBody) {
                    printf(" ");
                }
            }
        }
        printf("#\n");  // 右边界
    }
    
    // 绘制下边界
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // 显示分数
    printf("得分: %d\n", score);
    printf("控制: W(上) S(下) A(左) D(右) X(退出)\n");
}

// 处理输入
void input() {
    if (kbhit()) {  // 检查是否有按键
        char c = getchar();
        switch (c) {
            case 'w':
            case 'W':
                if (direction != DOWN) direction = UP;
                break;
            case 's':
            case 'S':
                if (direction != UP) direction = DOWN;
                break;
            case 'a':
            case 'A':
                if (direction != RIGHT) direction = LEFT;
                break;
            case 'd':
            case 'D':
                if (direction != LEFT) direction = RIGHT;
                break;
            case 'x':
            case 'X':
                gameOver = true;
                break;
        }
    }
}

// 更新游戏状态
void update() {
    // 保存蛇头当前位置
    Position prevHead = snake[0];
    
    // 移动蛇头
    switch (direction) {
        case UP:
            snake[0].y--;
            break;
        case DOWN:
            snake[0].y++;
            break;
        case LEFT:
            snake[0].x--;
            break;
        case RIGHT:
            snake[0].x++;
            break;
    }
    
    // 检查是否撞墙
    if (snake[0].x < 0 || snake[0].x >= WIDTH || 
        snake[0].y < 0 || snake[0].y >= HEIGHT) {
        gameOver = true;
        return;
    }
    
    // 检查是否撞到自己
    for (int i = 1; i < snakeLength; i++) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            gameOver = true;
            return;
        }
    }
    
    // 检查是否吃到食物
    if (snake[0].x == food.x && snake[0].y == food.y) {
        score++;
        // 生成新的食物
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;
        
        // 增加蛇的长度
        snake[snakeLength] = snake[snakeLength - 1];
        snakeLength++;
    } else {
        // 移动蛇身
        for (int i = snakeLength - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
    }
}

int main() {
    // 初始化随机数种子
    srand(time(NULL));
    
    init();
    
    while (!gameOver) {
        draw();
        input();
        update();
        usleep(200000);  // 控制游戏速度（200毫秒）
    }
    
    // 恢复终端设置
    reset_terminal_mode();
    
    printf("\n游戏结束！最终得分: %d\n", score);
    
    return 0;
}
