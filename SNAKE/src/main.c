#define _CRT_SECURE_NO_WARNINGS

//引入自定义头文件

#include"SNAKE/snake.h"


int main(void)
{
	//去除光标
	CONSOLE_CURSOR_INFO cci;
	cci.dwSize = sizeof(cci);
	cci.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cci);
   //函数引用
	srand(time(NULL));
	initSnake();
	initFood();
	initWall();
	initUI();
	playGame();       //启动游戏
	showscore();
	system("pause");
	return EXIT_SUCCESS;
}