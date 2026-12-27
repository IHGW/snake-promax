#ifndef _MAIN_h_
#define _MAIN_h_

#define GRID_COLS 600
#define GRID_ROWS 600
#define MOVE 20
#define SIZE 60
#define boundary(x,y) ((x)<10||(x)>590||(y)<10||(y)>590)

/* ===== 全局变量：整个程序共享 ===== */
//通用蛇模板 
typedef struct snake
{
	int length;						/* 贪吃蛇身体的长度 */					
	int snakeX[600],snakeY[600];	/* 贪吃蛇身体的最大长度/位置 */
	int step[2];					/* 贪吃蛇每次移动的步长（速度）*/
	int step_ture;					/* 可以移动的标志*/ 
	int score[2]; 					/* [0]显示得分,[1]3次增加生命 */
	int highscore;					/* 最高得分 */
	int life;						/* 生命 */
	int flash;						/* 扣血闪光 */
	int time[2];					/* 神秘物品加速/减速 */
}snake;  
typedef enum status
{
	st_begin,					/* 游戏开始 */
	st_over,           			/* 游戏结束 */
	st_playing,					/* 游戏进行 */
	st_pause,					/* 暂停 */
	st_select,					/* 选择难度 */
	st_pattern,					/* 选择模式*/
	st_prop,					/* 选择道具*/
}status; 
//公共变量	 
extern status state;
extern snake p1,p2,ai;         
extern int foodX,foodY;		    
extern int tamp;
extern int tamp_j;					
extern int tick;					
extern int speed_x;
extern int speed; 
extern int speed_j;
extern int select_i;
extern int pattern_i;
extern int vox;
extern int spe;
//道具 
extern int prop_i[10];
extern int wallX[20],wallY[20];
extern int wall;
extern int wall_j;
extern int door;
extern int door_j;
extern int doorX[20][2];			
extern int doorY[20][2];
extern int mysX[10][4],mysY[10][4];	
extern int mys;					
extern int mys_m;				
extern int mys_j;						
//函数			              
void keyEvent(int key, int event);
void timerEvent(int id);
void food_ceate();
void reset(int speed_dz);
void reset_t(int speed_dz); 
void ai_reset();
void ai_move();
void ai_i(int speed_i);
void player1(int speed_i);
void player2(int speed_i);
int gen_ins(int x,int y);
void crash(int x1,int y1,int *x2,int *y2,int *life1,int *life2,int length2,int *flash1);
void door_prop(int *x,int *y);
void mys_prop(int x,int y,int *life,int *time,int *time_f,int *flash_j);
void wall_prop(int x,int y,int *life,int *flash);
void music(int t);
// 音乐

#endif
