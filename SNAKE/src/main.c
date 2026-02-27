#define _CRT_SECURE_NO_WARNINGS

ss// main.c 作用说明 / main.c purpose:
// 这个文件只负责启动流程编排，不放具体游戏规则。
// This file only orchestrates startup flow and does not contain game mechanics.

#include "snake.h"

int main(void)
{
	// 隐藏控制台光标，避免闪烁干扰观感。
	// Hide the console cursor to reduce visual distraction.
	CONSOLE_CURSOR_INFO cci;

	// 沿用原写法以保持行为一致。
	// Keep original behavior as-is.
	cci.dwSize = sizeof(cci);
	cci.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cci);

	// 用当前时间初始化随机种子，避免每次食物位置都相同。
	// Seed random generator with current time for non-repeating food positions.
	srand(time(NULL));

	// 初始化顺序（先数据后画面）。
	// Initialization order (state first, then visuals).
	initSnake();
	initFood();
	initWall();
	initUI();

	// 进入主循环，直到撞墙或自撞结束。
	// Enter game loop until wall/self collision ends the game.
	playGame();

	// 统一结算并显示成绩。
	// Show final score after loop exits.
	showscore();

	// 防止窗口一闪而过，方便查看结果。
	// Prevent console window from closing immediately.
	system("pause");

	// 正常退出。
	// Exit successfully.
	return EXIT_SUCCESS;
}
