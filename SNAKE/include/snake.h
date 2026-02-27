#pragma once

// 头文件定位 / Header purpose:
// 放共享定义：结构体、常量、全局变量声明、函数声明。
// Shared definitions: structs, constants, global declarations, function declarations.

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <conio.h>
#include <Windows.h>

// 地图尺寸常量 / Map dimensions.
#define WIDE 60
#define HIGH 20

// 身体节点坐标 / One snake body segment coordinate.
struct BODY {
	int X;
	int Y;
};

// 蛇对象 / Snake object:
// body[] 保存每一节坐标，size 是当前长度。
// body[] stores all segment coordinates; size is active length.
struct SNAKE {
	struct BODY body[WIDE * HIGH];
	int size;
};

// 食物对象 / Food object coordinate.
struct FOOD {
	int X;
	int Y;
};

// 全局变量声明 / Global declarations:
// 头文件只声明（extern），真正定义在 snake.c 中。
// Header declares only (extern); real definitions are in snake.c.
extern struct SNAKE snake;
extern struct FOOD food;

// 分数 / Score.
extern int score;

// 方向增量 / Direction delta:
// 例如 kx=1,ky=0 表示向右。
// Example: kx=1, ky=0 means move right.
extern int kx;
extern int ky;

// 上一帧尾巴位置，用于擦除残影。
// Last-frame tail position used to erase trail.
extern int lastX;
extern int lastY;

// 帧间隔毫秒，越小越快。
// Frame delay in ms; smaller means faster.
extern int sleepSecond;

// 函数声明 / Function declarations.
void initSnake(void);
void initFood(void);
void initUI(void);
void playGame(void);
void initWall(void);
void showscore(void);
