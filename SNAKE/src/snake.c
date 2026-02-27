#define _CRT_SECURE_NO_WARNINGS

// 核心逻辑文件 / Core gameplay file:
// 初始化、渲染、输入处理、碰撞检测、移动与计分。
// Initialization, rendering, input handling, collision, movement, and scoring.

#include "snake.h"

// 全局状态定义 / Global state definitions.
// 这些变量在 snake.h 里用 extern 声明，在这里真正分配内存。
// Declared as extern in snake.h; defined here to allocate storage once.
struct SNAKE snake;
struct FOOD food;
int score = 0;
int kx = 0;
int ky = 0;
int lastX = 0;
int lastY = 0;
int sleepSecond = 300;

// 显示游戏结束与成绩 / Print game-over and final score.
void showscore(void)
{
	COORD coord;
	coord.X = 0;
	coord.Y = HIGH + 2;

	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	printf("Game Over!!!\n");
	printf("成绩为：%d\n", score);
}

// 初始化蛇到地图中央 / Initialize snake near map center.
void initSnake(void)
{
	snake.size = 2;

	snake.body[0].X = WIDE / 2;
	snake.body[0].Y = HIGH / 2;

	snake.body[1].X = WIDE / 2 - 1;
	snake.body[1].Y = HIGH / 2;
}

// 渲染一帧（局部刷新）/ Render one frame (partial redraw).
// 只更新变化区域，避免整屏清空导致闪烁。
// Update only changed parts to avoid full-screen flicker.
void initUI(void)
{
	COORD coord = { 0 };

	// 画蛇：头'@'，身'*' / Draw snake: head '@', body '*'.
	for (size_t i = 0; i < snake.size; i++)
	{
		coord.X = snake.body[i].X;
		coord.Y = snake.body[i].Y;
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

		if (i == 0)
			putchar('@');
		else
			putchar('*');
	}

	// 擦掉上一帧尾巴 / Erase last-frame tail.
	coord.X = lastX;
	coord.Y = lastY;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	putchar(' ');

	// 画食物 / Draw food.
	coord.X = food.X;
	coord.Y = food.Y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	putchar('#');
}

// 随机生成食物坐标 / Spawn food at random coordinate.
void initFood(void)
{
	food.X = rand() % WIDE;
	food.Y = rand() % HIGH;
}

// 绘制地图边界 / Draw map border.
void initWall(void)
{
	for (size_t i = 0; i <= HIGH; i++)
	{
		for (size_t j = 0; j <= WIDE; j++)
		{
			if (j == WIDE)
			{
				printf("|");
			}
			else if (i == HIGH)
			{
				printf("_");
			}
			else
			{
				printf(" ");
			}
		}
		printf("\n");
	}
}

// 主循环 / Main loop.
// 每帧流程：渲染 -> 输入 -> 碰撞检测 -> 移动 -> 延时。
// Per-frame flow: render -> input -> collision checks -> move -> sleep.
void playGame(void)
{
	char key = 'd';

	// 蛇头越界时结束 / End when head is out of map bounds.
	while (snake.body[0].X >= 0 && snake.body[0].X < WIDE
		&& snake.body[0].Y >= 0 && snake.body[0].Y < HIGH)
	{
		initUI();

		// 非阻塞读取按键 / Non-blocking key read.
		if (_kbhit())
		{
			key = _getch();
		}

		// 按键映射到方向增量 / Map key to direction delta.
		switch (key)
		{
		case 'w': kx = 0;  ky = -1; break;
		case 's': kx = 0;  ky = 1;  break;
		case 'd': kx = 1;  ky = 0;  break;
		case 'a': kx = -1; ky = 0;  break;
		default:
			break;
		}

		// 自撞检测 / Self-collision check.
		for (size_t i = 1; i < snake.size; i++)
		{
			if (snake.body[0].X == snake.body[i].X
				&& snake.body[0].Y == snake.body[i].Y)
			{
				return;
			}
		}

		// 吃到食物：刷新、增长、加分、加速。
		// Food hit: respawn, grow, score up, speed up.
		if (snake.body[0].X == food.X && snake.body[0].Y == food.Y)
		{
			initFood();
			snake.size++;
			score += 10;
			sleepSecond -= 20;
		}

		// 记录尾巴位置，供下一帧擦除。
		// Save tail position for next-frame erase.
		lastX = snake.body[snake.size - 1].X;
		lastY = snake.body[snake.size - 1].Y;

		// 蛇身从尾到头移动，避免覆盖未读取的数据。
		// Shift body tail-to-head to avoid overwriting needed values.
		for (size_t i = snake.size - 1; i > 0; i--)
		{
			snake.body[i].X = snake.body[i - 1].X;
			snake.body[i].Y = snake.body[i - 1].Y;
		}

		// 蛇头前进一步 / Move head one step.
		snake.body[0].X += kx;
		snake.body[0].Y += ky;

		// 控制帧率 / Control frame rate.
		Sleep(sleepSecond);
	}
}
