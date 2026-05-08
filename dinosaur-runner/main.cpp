#include <iostream>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define N 80
#define up 72
#define left 75
#define right 77
#define down 80 
using namespace std;
void run();
void die();
void print(int [][N]);
void menu();
int scr[22][N]={0},pl=9,sh,width=70,score=0,death=0,jump_time=0,game_time=0,jump_height=0,shift_time=0;
int main(){
	menu();
	run();
}


void drawplayer( int a[][N],int x,int y ){  //生成玩家角色 
	for(int i=1;i<=3;i++){
		a[x][y+i]=1;
	}
	for(int i=0;i<=3;i++){
		a[x+1][y+i]=1;
	}
	a[x+2][y+1]=1;
	a[x+2][y+3]=1; 
}

bool player_hit(int a[][N],int x,int y ){	//檢測玩家是否與障礙碰撞 
	for(int i=1;i<=3;i++){
		if(a[x][y+i]==2 || a[x][y+i]==3){
			return false;
		}
	}
	for(int i=0;i<=3;i++){
		if(a[x+1][y+i]=1==2 || a[x+1][y+i]==3){
			return false;
		}
	}
	if(a[x+2][y+1]==2 || a[x+2][y+1]==3){
		return false;
	}
	if(a[x+2][y+3]==2 || a[x+2][y+3]==3){
		return false;
	}
	return true;
}

void print(int a[][N] ){	//繪圖函數 
	COORD c={0,0};													//標準輸入控制,讓他從左上角(0,0)的座標開始 
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),c);
    int i,j; 
    for(int i=4;i<22;i++){
    	a[i][width-1]=4;
    	for(int j=0;j<width;i++){
    		if(a[i][j]==0){
    			cout<<" ";
			}
			if(a[i][j]==1){
				cout<<"@";	//玩家 
			}
			if(a[i][j]==2){
				cout<<"#";	//樹木 
			}
			if(a[i][j]==3){
				cout<<"<";	//鳥 
			}
			if(a[i][j]==4){
				cout<<"|";	//邊框(垂直) 
			}
			if(i==4&&j==width-1){
				score=score/20;
                cout<<"score:"<<score;
			}
		}
	     cout<<endl;	 
	}
	for(j=0;j<width;j++){   //地板(水平) 
		cout<<"_";
	}
}

void die(){		//死亡畫面 
	system("cls");
	cout<<endl;
	cout<<endl;
	cout<<"GAME OVER!你死掉了!"<<endl; 
	cout<<"按下Y鍵開啟新一輪遊戲,按下N鍵結束遊戲";
	end:;
	switch(getch()){
        case 'y': 
        case 'Y':death=0,score=0,memset(scr,0,sizeof(scr)),run();break;   //memset
        case 'n': 
        case 'N':break; 
        default :goto end;break; 
    }  
} 

void generate_block(int a[][N],int tree=rand()%6+1){		//生成障礙物 
	if(tree==5){
		for(int i=0;i<=19;i++){      //由上到下的樹 
			a[i][69]=2;
		}
	}
	 else if(tree==6){
        int hehe=rand()%5+1;
        	if(hehe<=1){
            a[19][69]=3;
        }
        else if(hehe<=4){
            a[14][69]=3;
        }
        else if(hehe==5){
            a[21][69]=3;
        }
	    }	
	else{
        for(int i=0;i<=tree;i++)	//由下到上的樹 
            a[21-i][69]=2;
    }
}
void run() {
	sh=0;
	system("cls");
	while(1){
		score++;
		game_time++;
		if(game_time%60==0){
			generate_block(scr);
		}
		if(game_time%80==0)
            generate_block(scr,6);
        if(kbhit()) 
            switch(getch()){
                case down:
                case 's': 
                case 'S':if(jump_time<=15)shift_time=20,jump_time=0;break;
                case up: 
                case 'W': 
                case 'w':if(jump_time<=0)jump_time=25,jump_height=-1,shift_time=0;break;
            }
        if(jump_time<=0 && shift_time<=0){
            if(player_hit(scr,19,pl))
                drawplayer(scr,19,pl);
            else
                goto end;
        }
        else if(jump_time>0){
            jump_time--;
            if(jump_time<10){
                jump_height--;
            }
            else if(jump_time>15){
                jump_height++;
            }
            if(player_hit(scr,19-jump_height,pl)){
                drawplayer(scr,19-jump_height,pl);
            }
            else
                goto end;
        }
        else if(shift_time>0){
            shift_time--;
            if(player_hit(scr,20,pl))
                drawplayer(scr,20,pl);
            else
                goto end;
        }
        for(int i=4;i<22;i++)
            for(int j=0;j<=80;j++){
                if(scr[i][j]==2){
                    scr[i][j]=0;
                    if(j-1>=0)
                        scr[i][j-1]=2;
                }
            }
        for(int i=4;i<22;i++)
            for(int j=0;j<=80;j++){
                if(scr[i][j]==3){
                    scr[i][j]=0;
                    if(scr[i][j-1]==1)
                          goto end;
                    else if(scr[i][j-2]==1)
                        goto end;
                else if(j-2>=0)
                            scr[i][j-2]=3;
                }
            }
        print(scr);
        for(int i=4;i<22;i++)
            for(int j=0;j<=80;j++){
                if(scr[i][j]==1)
                    scr[i][j]=0;
            }
    }
    end:;
    die(); 
}

void menu(){ 
    system("color 07");
    ShowCursor(false);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hOut,&cci);
    cci.bVisible=false;
    SetConsoleCursorInfo(hOut,&cci);
    } 



















