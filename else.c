#include <stdio.h>
#include <stdlib.h>
#include "acllib.h"
#include "main.h"

void food_ceate()
{
	/* 生成食物 */
	foodX=(rand()%28+1)*MOVE;   //对齐网格 
	foodY=(rand()%28+1)*MOVE;
}
 
void reset(int speed_dz)				//重置玩家1一些乱七八糟的数值 
{
	    p1.snakeX[0]=400;
        p1.snakeY[0]=300;
       	p1.snakeX[1]=380;
		p1.snakeY[1]=300;
		p1.snakeX[2]=360;
		p1.snakeY[2]=300;
		for(tamp=3;tamp<p1.score[0]+3;tamp++)
		{
			p1.snakeX[tamp]=-1000;	/* 隐藏到屏幕外 */
			p1.snakeY[tamp]=-1000;
		}
        food_ceate();
        p1.length=3;
        p1.step[0]=MOVE;
        p1.step[1]=0;
        p1.score[0]=0;
        p1.score[1]=0;
        p1.life=1;
        speed_x=speed_dz;					
		speed=10;
		wall=rand()%3+3;
		mys=rand()%3+3;
    	door=1;
    	wall_j=0;
    	door_j=0;
    	mys_j=0;
}
void reset_t(int speed_dz)				//重置玩家2一些乱七八糟的数值 
{
	p2.snakeX[0]=400;
    p2.snakeY[0]=200;
    p2.snakeX[1]=380;
	p2.snakeY[1]=200;
	p2.snakeX[2]=360;
	p2.snakeY[2]=200;
	for(tamp=3;tamp<p2.score[0]+3;tamp++)
	{
		p2.snakeX[tamp]=-1000;	/* 隐藏到屏幕外 */
		p2.snakeY[tamp]=-1000;
	}
    food_ceate();
    p2.step[0]=MOVE;
    p2.step[1]=0;
    p2.length=3;
    p2.score[0]=0;
    p2.score[1]=0;
    p2.step[1]=0;
    p2.life=1;
}
void ai_reset()
{
	ai.length=3;
	ai.life=1;
	ai.snakeX[0]=60;
	ai.snakeY[0]=60;
    ai.snakeX[1]=ai.snakeX[0]-20;
	ai.snakeY[1]=ai.snakeY[0];
	ai.snakeX[2]=ai.snakeX[0]-40;
	ai.snakeY[2]=ai.snakeY[0];
	for(tamp=3;tamp<ai.score[0]+3;tamp++)
	{
		ai.snakeX[tamp]=-1000;			/* 隐藏到屏幕外 */
		ai.snakeY[tamp]=-1000;
	}
	ai.score[0]=0;
	ai.score[1]=0;
}
//通用检查 (只拿来检查一个道具) 
int gen_ins(int x,int y,int sign)
{
	for(tamp_j=0;tamp_j<p1.length;tamp_j++)              
	{
		if((x==foodX&&y==foodY)||((abs(x-p1.snakeX[tamp_j])<=3*MOVE)&&(abs(y-p1.snakeY[tamp_j])<=3*MOVE)))   
		{
			return 0;
		}        
	}
	if(pattern_i==6)
	{
		for(tamp_j=0;tamp_j<p2.length;tamp_j++)
		{
			if((abs(x-p2.snakeX[tamp_j])<=2*MOVE)&&(abs(y-p2.snakeY[tamp_j])<=2*MOVE))
			{
				return 0;
			}						
		}
	}
	if(pattern_i==7)
	{
		for(tamp_j=0;tamp_j<ai.length;tamp_j++)
		{
			if((abs(x-ai.snakeX[tamp_j])<=2*MOVE)&&(abs(y-ai.snakeY[tamp_j])<=2*MOVE))
			{
				return 0;							
			}
		}
	}
	if(prop_i[5]==5&&sign!=5)
	{
		for(tamp_j=0;tamp_j<wall;tamp_j++)
		{
			if(x==wallX[tamp_j]&&y==wallY[tamp_j])
			{
				return 0;
			}
		}
	}
	if(prop_i[6]==6&&sign!=6)
	{
		for(tamp_j=0;tamp_j<door;tamp_j++)
		{
			if((x==doorX[tamp_j][0]&&y==doorY[tamp_j][0])||(x==doorX[tamp_j][0]&&y==doorY[tamp_j][0]))
			{
				return 0;
			}
		}
	}
	int k=0;
	if(prop_i[7]==7&&sign!=7)
	{
		for(tamp_j=0;tamp_j<mys;tamp_j++)
		{
			for(k=0;k<4;k++)
			{
				if(x==mysX[tamp_j][k]&&y==mysY[tamp_j][k])
				{
					return 0;
				}
			}

		}
	}
	return 1;
}
void ai_move()
{
	int max=99999,best_x,best_y,ds=0;
	int move[4][2]={{0,MOVE},{MOVE,0},{0,-MOVE},{-MOVE,0}};//下，左，上，右
	for(tamp=0;tamp<4;tamp++)
	{
		int k=1;
		int x=ai.snakeX[0]+move[tamp][0];
		int y=ai.snakeY[0]+move[tamp][1];
		if(x<10||x>590||y<10||y>590)continue;//撞墙检测 
		for(tamp_j=1;tamp_j<ai.length;tamp_j++)//自撞检测 
		{
			if(x==ai.snakeX[tamp_j]&&y==ai.snakeY[tamp_j])
			{
				k=0;
				break;
			}
		}
		if(!k)continue;
       	for(tamp_j=0;tamp_j<p1.length;tamp_j++)//撞击玩家 1
       	{
       		if(abs(x-p1.snakeX[tamp_j])<15&&abs(y-p1.snakeY[tamp_j])<15)
       		{
       			k=0;
       			break;
			}
       	}
       	if(!k)continue;
       	for(tamp_j=0;tamp_j<p1.length;tamp_j++)//撞击玩家 2
       	{
       		if(abs(x-p2.snakeX[tamp_j])<15&&abs(y-p2.snakeY[tamp_j])<15)
       		{
       			k=0;
       			break;
			}
       	}
       	if(!k)continue;
       	for(tamp_j=0;tamp_j<wall;tamp_j++)//撞击障碍物 
       	{
       		if(abs(x-wallX[tamp_j])<15&&abs(y-wallY[tamp_j])<15)
       		{
       			k=0;
       			break;
			}
       	}       	
		if(!k)continue;
		int x_y=abs(x-foodX)+abs(y-foodY);
		if(x_y<max)
		{
			max=x_y;
			best_x=move[tamp][0];
			best_y=move[tamp][1];
			ds=1;
		}
	}
	if(ds==1)
	{
		ai.step[0]=best_x;
		ai.step[1]=best_y;	
	}
}
void door_prop(int *x,int *y)//门、给头坐标 
{
    for(tamp=0;tamp<door;tamp++)
    {
    	if (*x==doorX[tamp][0]&&*y==doorY[tamp][0])
    	{
    		*x=doorX[tamp][1];
    		*y=doorY[tamp][1];
    		break;
   		}
       	if (*x==doorX[tamp][1]&&*y==doorY[tamp][1])
       	{
       			*x=doorX[tamp][0];
       			*y=doorY[tamp][0];
       			break;
       	}       			
	}
}
//AI
void ai_i(int speed_i)
{
	if(tick%speed_i==0)
	{
		ai_move();	
		/* 1. AI蛇身的移动 */
    	for(tamp=ai.length-1;tamp>0;tamp--)
    	{
    		ai.snakeX[tamp]=ai.snakeX[tamp-1];
    		ai.snakeY[tamp]=ai.snakeY[tamp-1];	
		}
			
		/* 1. AI蛇头的移动 */
       	ai.snakeX[0]+=ai.step[0];
       	ai.snakeY[0]+=ai.step[1];
       	
       	/* 2. AI贪吃蛇碰到小零食 → 吃掉 + 加分 */
       	if (ai.snakeX[0]==foodX&&ai.snakeY[0]==foodY)
       	{
			food_ceate();
       		ai.score[0]++;
       		ai.score[1]++;
       	    ai.length++;
       	    speed_x++;
       	}
       	/* 2. AI贪吃蛇碰到障碍物 → 扣命 */
       	if(prop_i[5]==5)
       	{
       		for(tamp=0;tamp<wall;tamp++)
       		{
       			if(ai.snakeX[0]==wallX[tamp]&&ai.snakeY[0]==wallY[tamp])
       			{
					ai.life--;
					if(!ai.flash)
       				{
       					ai.flash=20;
					}
					if(ai.life<1)
       				{
       					ai_reset();
       					break;
					}
       			}
			}       			
		}
		/* 2. AI贪吃蛇碰到门 → 传送 */
       	if(prop_i[6]==6)
       	{
		   door_prop(&ai.snakeX[0],&ai.snakeY[0]);   			
		}
		/* 2. AI贪吃蛇碰到神秘道具0/1/2 → 加血/加速/减速 */
		if(prop_i[7]==7) 
		{
			mys_prop(ai.snakeX[0],ai.snakeY[0],&ai.life,&ai.time[0],&ai.time[1],&ai.flash);
		}
       	/* 2. AI贪吃蛇碰到玩家1 → 死亡 */
       	for(tamp=0;tamp<p1.length;tamp++)
       	{
       		if(abs(ai.snakeX[0]-p1.snakeX[tamp])<20&&abs(ai.snakeY[0]-p1.snakeY[tamp])<20)
       		{
       			ai.life--;
       			if(!ai.flash)
       			{
       				ai.flash=20;
				}
       			p1.life++;
       			if(ai.life<1)
       			{
       				ai_reset();
       				break;
				}
				break;
			}
       	}
       	/* 2. AI贪吃蛇碰到玩家1 → 杀死玩家 */
       	for(tamp=0;tamp<ai.length;tamp++)
       	{
       		if(abs(p1.snakeX[0]-ai.snakeX[tamp])<20&&abs(p1.snakeY[0]-ai.snakeY[tamp])<20)
       		{
				p1.life--;
				if(!p1.flash)
       			{
       				p1.flash=20;
				}
				ai.life++;
				if(p1.life<1)
				{
					state=st_over;
					break;						
				}
				break;
			}
		}
       	/* 3. AI蛇碰到自己 → 重生 */
		for(tamp=1;tamp<ai.length;tamp++)
		{
			if(ai.snakeX[0]==ai.snakeX[tamp]&&ai.snakeY[0]==ai.snakeY[tamp])
			{
				ai.life--;
				if(!ai.flash)
       			{
       				ai.flash=20;
				}
				if(ai.life<1)
				{
					ai_reset();
       		  		break;						
				}
				break;
			}
		}
			
		/* 3. AI蛇碰到边界 → 重生 */
       	if (boundary(ai.snakeX[0],ai.snakeY[0]))
       	{
			ai_reset();
  	   	}
	}
}
//神秘道具 
void mys_prop(int x,int y,int *life,int *time,int *time_f,int *flash_j)
{
	for(tamp=0;tamp<mys;tamp++)
    {
    	if (x==mysX[tamp][0]&&y==mysY[tamp][0])
    	{
    		(*life)++;
    		mysX[tamp][0]=0;
    		mysY[tamp][0]=0;
   		}
   		if (x==mysX[tamp][3]&&y==mysY[tamp][3])
    	{
    		(*life)--;
    		mysX[tamp][3]=0;
    		mysY[tamp][3]=0;
       		if(!*flash_j)
       		{
       			*flash_j=20;
			}
			if ((*life)<1)         
  			{
   		     	state=st_over;
  			}
   		}
       	if (x==mysX[tamp][1]&&y==mysY[tamp][1])
       	{
       		*time=200;
       		mysX[tamp][1]=0;
    		mysY[tamp][1]=0;
       	}     
		if(x==mysX[tamp][2]&&y==mysY[tamp][2])
		{
			*time_f=200;
			mysX[tamp][2]=0;
    		mysY[tamp][2]=0;
		}  			
	}
}
void player2(int speed_i)
{
	if(tick%speed_i==0)
	{
		/* 1. 玩家2蛇身的移动 */
    	for(tamp=p2.length-1;tamp>0;tamp--)
    	{
    		p2.snakeX[tamp]=p2.snakeX[tamp-1];
    		p2.snakeY[tamp]=p2.snakeY[tamp-1];	
		}
    
       	/* 1. 玩家2蛇头的移动 */
       	p2.snakeX[0]+=p2.step[0];
       	p2.snakeY[0]+=p2.step[1];
       		
       	/* 2. 玩家2贪吃蛇碰到小零食 → 吃掉 + 加分 */
       	if (p2.snakeX[0]==foodX&&p2.snakeY[0]==foodY)
       	{
			food_ceate();
       		p2.score[1]++;
       	    p2.length++; 
       	    speed_x++; 
       	    if(p2.score[0]>p2.highscore)
       	    {
     	    	p2.highscore=p2.score[0];
       	    	FILE*fp=fopen("highscore_t.txt","w");
       	    	if(fp!=NULL)
       	    	{
       	    		fprintf(fp,"%d",p2.highscore);
       	    		fclose(fp);
				}
			}
   		}
       	/* 2. 玩家2贪吃蛇碰到障碍物 → 扣命 */
       	if(prop_i[5]==5)
       	{
          	for(tamp=0;tamp<wall;tamp++)
       		{
       			if (p2.snakeX[0]==wallX[tamp]&&p2.snakeY[0]==wallY[tamp])
       			{
					p2.life--;
					if(!p2.flash)
       				{
       					p2.flash=20;
					}
					if(p2.life<1)
       				{
	        		    state=st_over;
        		    	break;
					}
					break;
       			}
			}   				
		}
		/* 2. 玩家2贪吃蛇碰到门 → 传送 */
       	if(prop_i[6]==6)
       	{
		   door_prop(&p2.snakeX[0],&p2.snakeY[0]);   			
		}
		/* 2. 玩家2贪吃蛇碰到神秘道具0/1/2 → 加血/加速/减速 */
		if(prop_i[7]==7) 
		{
			mys_prop(p2.snakeX[0],p2.snakeY[0],&p2.life,&p2.time[0],&p2.time[1],&p2.flash);
		}
  		/* 3. 玩家2蛇碰到自己 → 结束 */
		for(tamp=1;tamp<p2.length;tamp++)
		{
			if(p2.snakeX[0]==p2.snakeX[tamp]&&p2.snakeY[0]==p2.snakeY[tamp])
			{
				p2.life--;
				if(!p2.flash)
       			{
       				p2.flash=20;
				}
				if(p2.life<1)
				{
	   			    state=st_over;
					break;						
				}
      		    break;
			}
		}
			
       	/* 3. 玩家2蛇碰到边界 → 扣命 / 结束 */
       	if (boundary(p2.snakeX[0],p2.snakeY[0]))
       	{
      	    state=st_over;
  	   	}  
  	    		
		/* 2. 玩家1贪吃蛇碰到玩家2 → 死亡/杀死玩家(1/2) */
       	for(tamp=0;tamp<p2.length;tamp++)
       	{
			if((abs(p1.snakeX[0]-p2.snakeX[tamp])<20&&abs(p1.snakeY[0]-p2.snakeY[tamp])<20))                                  
       		{
				p1.life--;
				if(!p1.flash)
      			{
       				p1.flash=20;
				}
				p2.life++;
				if(p1.life<1)
				{
					state=st_over;
					break;						
				}
				break;
			}
       	}
		/* 2. 玩家2贪吃蛇碰到玩家1 → 死亡/杀死玩家(1/2) */
       	for(tamp=0;tamp<p1.length;tamp++)
       	{
			if(abs(p2.snakeX[0]-p1.snakeX[tamp])<20&&abs(p2.snakeY[0]-p1.snakeY[tamp])<20)                                
       		{
				p2.life--;
				if(!p2.flash)
       			{
       				p2.flash=20;
				}
				p2.life++;
				if(p2.life<1)
				{
	    	        state=st_over;
					break;					
				}
				break;
			}
       	}  
			
	}
}
void player1(int speed_i)
{
	if(tick%speed_i==0)
	{
		/* 1. 玩家1蛇身的移动 */
    	for(tamp=p1.length-1;tamp>0;tamp--)
    	{
    		p1.snakeX[tamp]=p1.snakeX[tamp-1];
    		p1.snakeY[tamp]=p1.snakeY[tamp-1];	
		}
    		
       	/* 1. 玩家1蛇头的移动 */
       	p1.snakeX[0]+=p1.step[0];
       	p1.snakeY[0]+=p1.step[1];
       	
       	/* 2. 玩家1贪吃蛇碰到小零食 → 吃掉 + 加分 */
       	if (p1.snakeX[0]==foodX&&p1.snakeY[0]==foodY)
       	{
			food_ceate();
       		p1.score[0]++;
       		p1.score[1]++;
       	    p1.length++; 
       	    speed_x++; 
       	    if(p1.score[0]>p1.highscore)
       	    {
       	    	p1.highscore=p1.score[0];
       	    	FILE*fp=fopen("highscore.txt","w");
       	    	if(fp!=NULL)
       	    	{
       	    		fprintf(fp,"%d",p1.highscore);
       	    		fclose(fp);
				}
			}
       	}
       	/* 2. 玩家1贪吃蛇碰到障碍物 → 扣命 */
       	if(prop_i[5]==5)
       	{
          	for(tamp=0;tamp<wall;tamp++)
       		{
       			if (p1.snakeX[0]==wallX[tamp]&&p1.snakeY[0]==wallY[tamp])
       			{
					p1.life--;
					if(!p1.flash)
       				{
       					p1.flash=20;
					}
					if(p1.life<1)
       				{
	      		 	    state=st_over;
        			   	break;
					}
       			}
			}   			
		}
		/* 2. 玩家1贪吃蛇碰到门 → 传送 */
       	if(prop_i[6]==6)
       	{
		   door_prop(&p1.snakeX[0],&p1.snakeY[0]);   			
		}
		/* 2. 玩家1贪吃蛇碰到神秘道具0/1/2 → 加血/加速/减速 */
		if(prop_i[7]==7) 
		{
			mys_prop(p1.snakeX[0],p1.snakeY[0],&p1.life,&p1.time[0],&p1.time[1],&p1.flash);
		}
  		/* 3. 玩家1蛇碰到自己 → 结束 */
		for(tamp=1;tamp<p1.length;tamp++)
		{
			if(p1.snakeX[0]==p1.snakeX[tamp]&&p1.snakeY[0]==p1.snakeY[tamp])
			{
				p1.life--;
				if(!p1.flash)
       			{
       				p1.flash=20;
				}
				if(p1.life<1)
				{
        		    state=st_over;
					break;						
				}
				break;
			}
		}
			
       	/* 3. 玩家1蛇碰到边界 → 扣命 / 结束 */
       	if (boundary(p1.snakeX[0],p1.snakeY[0]))
       	{
      		state=st_over;
  	   	}
	}
}
