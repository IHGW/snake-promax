#include <stdio.h>
#include <stdlib.h>
#include "acllib.h"
#include "main.h"
/* ===== 键盘事件：按 R 启动游戏+重开+控制方向 ===== */
void keyEvent(int key,int event)
{
	if (event!=KEY_DOWN)return;
	switch(state)
	{
		//模式 
		case st_pattern:
		prop_i[5]=0;
		prop_i[6]=0;
		prop_i[7]=0;
		if(key=='5')
		{
			pattern_i=5;
			state=st_prop;
		}
		if(key=='6')
		{
			pattern_i=6;
			state=st_prop;
		}
		if(key=='7')
		{
			pattern_i=7;
			state=st_prop;
		} 
		break;
		//道具
		case st_prop:
		if(key=='C')
		{
			prop_i[5]=!prop_i[5];
		}
		if(key=='V')
		{
			prop_i[6]=!prop_i[6];
		}
		if(key=='B')
		{
			prop_i[7]=!prop_i[7];
		}
		if(key=='N')
		{
			state=st_select;
		}
		break;
		//难度 
		case st_select:
		if(key=='1')
		{
			select_i=0;
			reset(select_i);
			state=st_begin;
		}
		if(key=='2')
		{
			select_i=6;
			reset(select_i);
			state=st_begin;
		}
		if(key=='3')
		{
			select_i=15;
			reset(select_i);
			state=st_begin;
		}
		break;
		/* 游戏开始 */
		case st_begin:
		if(key=='R')
		{
			if(prop_i[7])
    		{
    			ai.time[0]=0;				
				ai.time[1]=0;
				p2.time[0]=0;
				p2.time[1]=0;
				p1.time[0]=0;
				p1.time[1]=0;	
			}
    		if(pattern_i==7)
    		{
    		 	ai_reset();  		
			}
    		if(pattern_i==6)
    		{
    		 	reset_t(select_i);  		
			}		
 			reset(select_i);
 			foodX=(rand()%28+1)*MOVE;   //对齐网格 
			foodY=(rand()%28+1)*MOVE;
 			state=st_playing;
		}
		break;
		//游戏进行 
		case st_playing:
		if(key==27)//暂停
		{
			state=st_pause;
		}
		if(p1.step_ture)
		{
			if(key=='W'&&p1.step[1]!=MOVE)/* 玩家1控制方向 */
			{
				p1.step[0]=0;
				p1.step[1]=-MOVE;
				p1.step_ture=0;
			}
			else if(key=='S'&&p1.step[1]!=-MOVE)
			{
				p1.step[0]=0;
				p1.step[1]=MOVE;
				p1.step_ture=0;
			}
			else if(key=='A'&&p1.step[0]!=MOVE)
			{
				p1.step[0]=-MOVE;
				p1.step[1]=0;
				p1.step_ture=0;
			}
			else if(key=='D'&&p1.step[0]!=-MOVE)
			{
				p1.step[0]=MOVE;
				p1.step[1]=0;
				p1.step_ture=0;
			}	
		}
		
		if(pattern_i==6&&p2.step_ture)/* 玩家2控制方向 */
		{
			if((key==38||key==104)&&p2.step[1]!=MOVE)
			{
				p2.step[0]=0;
				p2.step[1]=-MOVE;
				p2.step_ture=0; 
			}
			else if((key==40||key==98)&&p2.step[1]!=-MOVE)
			{
				p2.step[0]=0;
				p2.step[1]=MOVE;
				p2.step_ture=0; 
			}
			else if((key==37||key==100)&&p2.step[0]!=MOVE)
			{
				p2.step[0]=-MOVE;
				p2.step[1]=0;
				p2.step_ture=0; 
			}
			else if((key==39||key==102)&&p2.step[0]!=-MOVE)
			{
				p2.step[0]=MOVE;
				p2.step[1]=0;
				p2.step_ture=0; 
			}
		}
		break;
		//暂停 
		case st_pause:
		if(key==27)
		{
			state=st_playing;
		}
		if(key=='4')
		{
			state=st_pattern;
		}
		break;
		//死亡
		case st_over:
		if(key=='R')
		{
			if(prop_i[7])
    		{
    			ai.time[0]=0;				
				ai.time[1]=0;
				p2.time[0]=0;
				p2.time[1]=0;
				p1.time[0]=0;
				p1.time[1]=0;	
			}
    		if(pattern_i==7)
    		{
    		 	ai_reset();  		
			}
    		if(pattern_i==6)
    		{
    		 	reset_t(select_i);  		
			}		
 			reset(select_i);
 			state=st_playing;
		}
		if(key=='4')
		{
			state=st_pattern;
		}
	}
	/* 音乐 */
	if(key=='L')
	{
		vox=!vox;
	}
	/* 说明书 */
	if(key=='M')
	{
		spe=!spe;
	}
}
