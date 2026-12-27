//完结从8号到18号 历时10天  
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "acllib.h"
#include "main.h"

/* ===== 全局变量：整个程序共享 ===== */

snake p1={3,{0},{0},{MOVE,0},1,{0,0},0,1,0,{0,0}};				
snake p2={3,{0},{0},{MOVE,0},1,{0,0},0,1,0,{0,0}};
snake ai={3,{0},{0},{MOVE,0},1,{0,0},0,1,0,{0,0}};
status state=st_pattern;
int foodX,foodY;				/* 小零食 */
int tamp;						/* 循环的工具 */
int tamp_j;						/* 循环的工具 */
int tick=1;						/* 记录"现在过了多少帧" */
int speed_x=0;					/* 每三个影响一次speed */
int speed=10;					/* 蛇的速度 */
int speed_j=10;					/* 蛇的初始速度 */
int select_i=0;					/* 保存难度 */
int pattern_i=0;				/* 模式保存 */
int vox=0;						/* 声音 */
int spe=0;						/* 说明书 */

int prop_i[10];		  			/* 保存道具 */
int wallX[20],wallY[20];		/* 障碍物坐标 */
int wall;						/* 障碍物数量 */
int wall_j=0;					/* 障碍物的生成标志 */
int door=1;						/* 门的数量 */
int door_j=0;					/* 门的生成标志 */
int doorX[20][2];				/* 门0的坐标 */
int doorY[20][2];				/* 门1的坐标 */
int mysX[10][4],mysY[10][4];	/* 神秘物品坐标 */
int mys=3;						/* 神秘物品数量 */
int mys_m=-1;					/* 神秘物品编号(0-3) */
int mys_j;						/* 神秘物品的生成标志 */

int Setup()
{
	
	FILE *fp1=fopen("highscore.txt","r");
	if (fp1!=NULL)          /* 文件可能不存在 → 必须检查 */
	{
 	   fscanf(fp1,"%d",&p1.highscore);
 	   fclose(fp1);
	}
	FILE *fp2=fopen("highscore_t.txt","r");
	if (fp2!=NULL)          /* 文件可能不存在 → 必须检查 */
	{
 	   fscanf(fp2,"%d",&p2.highscore);
 	   fclose(fp2);
	}
	srand((unsigned)time(NULL));
	initWindow("贪吃蛇",100,100,GRID_COLS,GRID_ROWS);
	food_ceate();
    registerKeyboardEvent(keyEvent);/*接收键盘消息*/
    registerTimerEvent(timerEvent);/*到点时 →调 timerEvent(id)*/
	startTimer(1,10);/*每 10 毫秒触发一次*/
	return 0;
}
