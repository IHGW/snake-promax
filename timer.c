#include <stdio.h>
#include <stdlib.h>
#include "acllib.h"
#include "main.h"
/* ===== 定时器：每 10ms 一次，负责"动"和"画" ===== */
void timerEvent(int id)
{
	/* 受伤闪光 */
	if(p1.flash>0)
	{
		p1.flash--;
	}
	if(p2.flash>0)
	{
		p2.flash--;
	}
	if(ai.flash>0)
	{
		ai.flash--;
	}
	/*背景音乐*/
	static int bgm=-1;
	int tag;
	if(vox==0)tag=0;
	else if(state==st_playing)tag=1;
	else tag=2;
	if(tag!=bgm)
	{
		if(tag==0)
		{
			PlaySound(NULL,NULL,0);
		}
		else if(tag==1)
		{
			PlaySound("bgm_game.wav",NULL,SND_FILENAME|SND_ASYNC|SND_LOOP);
		}
		else if(tag==2)
		{
			PlaySound("bgm.wav",NULL,SND_FILENAME|SND_ASYNC|SND_LOOP);
		}
		bgm=tag;
	}
	
	if(state==st_playing&&!spe)
	{
		/* 记录"现在过了多少帧" */
		tick++;
		if(p1.score[1]%3==0&&p1.score[1]!=0)
		{
			p1.life++;
			p1.score[1]=0;
		}
		if(p2.score[1]%3==0&&p2.score[1]!=0)
		{
			p2.life++;
			p2.score[1]=0;
		}
		if(ai.score[1]%3==0&&ai.score[1]!=0)
		{
			ai.life++;
			ai.score[1]=0;
		}
		while(speed_x>=3&&speed>1)
		{
			speed--;
			speed_x=speed_x-3;
			if(wall<18&&prop_i[5])
			{
				wall=wall+3;
				wall_j=0;			
			}
			if(door<4&&prop_i[6])
			{
				door=door+1;
				door_j=0;			
			}
			if(mys<9&&prop_i[7])
			{
				mys++;
				mys_j=0;			
			}
		}
		/* 生成障碍物坐标 */
		if(wall_j!=1&&prop_i[5])
		{
			for(tamp=0;tamp<wall;tamp++)
			{
				int x=(rand()%28+1)*MOVE;   
				int y=(rand()%28+1)*MOVE;
				while(!gen_ins(x,y))
				{
					x=(rand()%28+1)*MOVE;   
					y=(rand()%28+1)*MOVE;
				}
				wallX[tamp]=x;
				wallY[tamp]=y;
			}
			wall_j=1;
		}
		/* 生成神秘小道具坐标 */
		if(mys_j!=1&&prop_i[7])
		{
			int k; 
    		for(tamp_j=0;tamp_j<10;tamp_j++)
   	 		for(k=0;k<4;k++)
       			mysX[tamp_j][k]=mysY[tamp_j][k]=0;
			for(tamp=0;tamp<mys;tamp++)
			{
				mys_m=rand()%4;
				int x=(rand()%28+1)*MOVE;  
				int y=(rand()%28+1)*MOVE;
				while(!gen_ins(x,y))
				{
					x=(rand()%28+1)*MOVE;   
					y=(rand()%28+1)*MOVE;
				}
				mysX[tamp][mys_m]=x;
				mysY[tamp][mys_m]=y;
			}
			mys_j=1;
		}
		/* 生成门的坐标 */
		if(door_j!=1&&prop_i[6])
		{
			for(tamp=0;tamp<door;tamp++)
			{
				int x1=(rand()%28+1)*MOVE;   //对齐网格 
				int y1=(rand()%28+1)*MOVE;
				int x2=(rand()%28+1)*MOVE;   //对齐网格 
				int y2=(rand()%28+1)*MOVE;
				while((!gen_ins(x1,y1)||!gen_ins(x2,y2)))
				{
					x1=(rand()%28+1)*MOVE;   
					x2=(rand()%28+1)*MOVE;
					y1=(rand()%28+1)*MOVE;   
					y2=(rand()%28+1)*MOVE;
				}
				doorX[tamp][0]=x1;
				doorY[tamp][0]=y1;
				doorX[tamp][1]=x2;
				doorY[tamp][1]=y2;
			}
			door_j=1;
		}
		/* AI */
		if(pattern_i==7)
		{
			if(ai.time[0]>0)
			{
				ai.time[0]--;
				if(speed>1)
				ai_i(speed/2);
				else
				ai_i(1);
			}
			else if(ai.time[1]>0)
			{
				ai.time[1]--;
				ai_i(speed*2);
			}
			else
			{
				ai_i(speed);
			}
		}
		/* --- 只有在游戏进行中，才更新位置 --- */
		//玩家2 
		if(pattern_i==6)
		{
			if(p2.time[0]>0)
			{
				p2.time[0]--;
				if(speed>1)
				player2(speed/2);
				else
				player2(1);
			}
			else if(p2.time[1]>0)
			{
				p2.time[1]--;
				player2(speed*2);
			}
			else
			{
				player2(speed);
			}				
		}
		//玩家1 
		if(p1.time[0]>0)
		{
			p1.time[0]--;
			if(speed>1)
			player1(speed/2);
			else
			player1(1);
		}
		else if(p1.time[1]>0)
		{
			p1.time[1]--;
			player1(speed*2);
		}
		else
		{
			player1(speed);
		}
		
    }

    /* --- 不管结没结束，都要画（不然结束画面出不来）--- */
    beginPaint();
    clearDevice();               /* 先清屏（必须第一句） */
    
    if(spe)
    {
	    /* 游戏说明书 */
		setTextColor(RED);
        setTextSize(SIZE-20);
        paintText(160,80, "INSTRUCTION:");
        setTextSize(SIZE-30);
        paintText(100,130, "玩家1（红色）：WASD控制");setBrushColor(RED);
        rectangle(88-10,145-10,88+10,145+10);setBrushColor(RED);
        paintText(100,170, "玩家2（黑色）:右键盘8426控制");setBrushColor(BLACK);
        rectangle(88-10,185-10,88+10,185+10);setBrushColor(RED);
        paintText(100,210, "AI（蓝色）:代码控制");setBrushColor(BLUE);
        rectangle(88-10,225-10,88+10,225+10);setBrushColor(RED);
        paintText(100,250, "神秘小道具:加血/扣血/加速/减速，");paintText(100,290,"不记录积分");setBrushColor(MAGENTA);
        rectangle(88-10,265-10,88+10,265+10);setBrushColor(RED);
        paintText(100,330, "小零食:三次加血,每次记录积分");setBrushColor(YELLOW);
        rectangle(88-10,345-10,88+10,345+10);setBrushColor(RED);
        paintText(100,370, "障碍物:碰到扣命");setBrushColor(RGB(128,128,128));
        rectangle(88-10,385-10,88+10,385+10);setBrushColor(RED);
        paintText(100,410, "门:传送从一边到另外一边");setBrushColor(GREEN);
		ellipse(88-13,425-13,88+13,425+13);setBrushColor(RED);
        paintText(100,450, "按ESC暂停游戏/重新选择难度");
        paintText(100,490, "碰到边界直接出局");
        paintText(100,530, "按L关闭音乐");
	}
	else
	{
		/* 游戏选择模式文字 */
	    if (state==st_pattern)
	    {
	        setTextColor(RED);
	        setTextSize(SIZE-20);
	        paintText(170,170, "CHOICE MODE");
	        setTextSize(SIZE-30);
	        paintText(190,220, "请选择模式：");
	        paintText(200,260, "单人游戏(5)");
	        paintText(200,290, "双人模式(6)");
	        paintText(200,320, "AI对战(7)");
	        paintText(200,350, "说明书(M)");
	    }
	    
	    /* 游戏选择道具文字 */
	    if (state==st_prop)
	    {
	        setTextColor(RED);
	        setTextSize(SIZE-20);
	        paintText(170,170, "SELECT PROP");
	        setTextSize(SIZE-30);
	        paintText(190,220, "请选择道具：");
	        paintText(200,250, "障碍物(C)");
	        paintText(200,280, "传送门(V)");
	        paintText(200,310, "神秘小道具(B)");
	        paintText(200,340, "开始(N)");
	        if(prop_i[5])
	        {
	        	paintText(180,250, "O");
			}
			else
			{
				paintText(180,250, "X");
			}
			
			if(prop_i[6])
	        {
	        	paintText(180,280, "O");
			}
			else
			{
				paintText(180,280, "X");
			}
			
			if(prop_i[7])
	        {
	        	paintText(180,310, "O");
			}
			else
			{
				paintText(180,310, "X");
			}
	    }
	    
	    /* 游戏选择难度文字 */
	    if (state==st_select)
	    {
	        setTextColor(RED);
	        setTextSize(SIZE-20);
	        paintText(120,170, "SELECT DIFFICULTY");
	        setTextSize(SIZE-30);
	        paintText(140,220, "请按下对应难度的数字：");
	        paintText(230,250, "难度1");
	        paintText(230,280, "难度2");
	        paintText(230,310, "难度3");
	    }
	    
		/* 游戏开始文字 */
	    if (state==st_begin)
	    {
	        setTextColor(RED);
	        setTextSize(SIZE);
	        paintText(160,170, "GAME START");
	        setTextSize(SIZE-20);
	        paintText(210,260, "按 R 开始");
	    }
	    
	    /* 游戏暂停文字 */
	    if (state==st_pause)
	    {
	        setTextColor(RED);
	        setTextSize(SIZE);
	        paintText(170,180, "GAME PAUSE");
	        setTextSize(SIZE-20);
	        paintText(210,260, "按 ESC 继续");
	        paintText(210,300, "重启(4)");
	        paintText(210,340, "说明书(M)");
	    }
	
		/* 音乐开 */
		if(vox==1)
		{
			setBrushColor(BLACK);
			setPenWidth(3);
			rectangle(540, 15, 550, 30);
			POINT mouth[4] = {{550,15}, {550,30}, {560,35}, {560,10}};
			polygon(mouth, 4);	
			arc(570,10,580,35,575,10,575,35);
			arc(580,5,600,40,590,5,590,40);
			setPenWidth(1);
		}
	    /* 音乐关 */
		if(vox==0)
		{
			setBrushColor(BLACK);
			setPenWidth(3);
			POINT mouth[4] = {{550,15}, {550,30}, {560,35}, {560,10}};
			polygon(mouth, 4);	
			rectangle(540, 15, 550, 30);	
			line(570,12,590,32);
			line(590,12,570,32);
			setPenWidth(1);
		}
	    /* 游戏结束文字 */
	    if (state==st_over)
	    {
	    	
	        setTextColor(RED);
	        setTextSize(SIZE);
	        paintText(170,180, "GAME OVER");
	        setTextSize(SIZE-20);
	        paintText(180,260, "按 R 重新开始");
	        paintText(180,300, "重启(4)");
	    }
	    
	    /* 分数 / 生命 */
	    {
	        char buf1[64];
	        char buf2[64];
	        char buf3[64];
	        setTextColor(BLACK);
	        setTextSize(20);		     
	        sprintf(buf1, "Life: %d   Speed: %d   Score: %d   Highscore: %d", p1.life, speed_j-speed+1, p1.score[0], p1.highscore);
	        paintText(10,10,buf1);
			if(pattern_i==6)
			{
	        	sprintf(buf2, "Life_t: %d   Score_t: %d   Highscore_t: %d",p2.life,p2.score[0],p2.highscore);			
				paintText(10,40,buf2);
			}
	   		if(pattern_i==7)
	   		{
	   			sprintf(buf3, "AI_life: %d   AI_Score: %d", ai.life, ai.score[0]);
	   			paintText(10,70,buf3);
			}
	    }
	    
	    if(state==st_playing)
	    {
	    	/* 小零食 */
	    	setBrushColor(YELLOW);
	    	rectangle(foodX-10,foodY-10,foodX+10,foodY+10);
	    	/* 障碍物 */
	    	if(prop_i[5])
	    	{
	    		setBrushColor(RGB(128,128,128));
				for(tamp=0;tamp<wall;tamp++)
				{
					rectangle(wallX[tamp]-10,wallY[tamp]-10,wallX[tamp]+10,wallY[tamp]+10);	
				}
			}
			//门 
			if(prop_i[6])
			{
				setBrushColor(GREEN);
				for(tamp=0;tamp<door;tamp++)
				{
					ellipse(doorX[tamp][0]-13,doorY[tamp][0]-13,doorX[tamp][0]+13,doorY[tamp][0]+13);
					ellipse(doorX[tamp][1]-13,doorY[tamp][1]-13,doorX[tamp][1]+13,doorY[tamp][1]+13);			
				}
			}
			/* 神秘道具 */
	    	if(prop_i[7])
	    	{
	    		setBrushColor(MAGENTA);
				for(tamp=0;tamp<mys;tamp++)
				{
					for(tamp_j=0;tamp_j<4;tamp_j++)
					{
						if(mysX[tamp][tamp_j]!=0)
						{
							rectangle(mysX[tamp][tamp_j]-10,mysY[tamp][tamp_j]-10,mysX[tamp][tamp_j]+10,mysY[tamp][tamp_j]+10);	
						}
					}
					
				}
			}
			/* 玩家1贪吃蛇的身体 */
			if(p1.flash>0&&(p1.flash/3)%2==0)
			setBrushColor(WHITE);
			else
			setBrushColor(RED);
			for(tamp=0;tamp<p1.length;tamp++)
			{
				rectangle(p1.snakeX[tamp]-10,p1.snakeY[tamp]-10,p1.snakeX[tamp]+10,p1.snakeY[tamp]+10);	
			}
			/* 玩家2贪吃蛇的身体 */
			if(pattern_i==6)
			{
				if(p2.flash>0&&(p2.flash/3)%2==0)
				setBrushColor(WHITE);
				else
				setBrushColor(BLACK);
				for(tamp=0;tamp<p2.length;tamp++)
				{
					rectangle(p2.snakeX[tamp]-10,p2.snakeY[tamp]-10,p2.snakeX[tamp]+10,p2.snakeY[tamp]+10);
				}			
			}
			/* AI贪吃蛇的身体 */			
			if(pattern_i==7)
			{
				if(ai.flash>0&&(ai.flash/3)%2==0)
				setBrushColor(WHITE);
				else
				setBrushColor(BLUE);
				for(tamp=0;tamp<ai.length;tamp++)
				{
					rectangle(ai.snakeX[tamp]-10,ai.snakeY[tamp]-10,ai.snakeX[tamp]+10,ai.snakeY[tamp]+10);
				}			
			}
			
		}

	}
	
    endPaint();
}
