//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <math.h>
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
ball *bs[100];
player_bar *bar;
player_bar *barr;
obstacle *obs;
int num=0;
int game_time=60;
int crazy_time=15;
int score_red=0;
int score_blue=0;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
    srand(time(NULL));
    bs[num++] = new ball(Form1);
    bar = new player_bar(Form1,Shape1);
    barr = new player_bar(Form1,Shape2);
    obs = new obstacle(Form1);
    Form1->Label1->Caption="0";
    Form1->Label2->Caption="0";
}
//---------------------------------------------------------------------------
void __fastcall ball::timer(TObject *Sender){
    //球的移動
    iceball->Left=iceball->Left+dx;
    iceball->Top=iceball->Top+dy;
    //當距離為小於或等於半徑，即視為碰撞
    int ball_x=iceball->Left+(iceball->Width/2); //x圓心位置
    int ball_y=iceball->Top+(iceball->Height/2); //y圓心位置
    
    //計算三角形的兩個邊長
    int cd_x=0,cd_y=0;
    
    //紅方玩家
    //第一個bar的x的最近偏移量
    if(ball_x < bar->plank->Left){
        cd_x=bar->plank->Left;
    }
    else if(ball_x > bar->plank->Left+bar->plank->Width){
        cd_x=bar->plank->Left+bar->plank->Width;
    }
    else{
        cd_x=ball_x;
    }
    //第一個bar的y的最近偏移量
    if(ball_y < bar->plank->Top){
        cd_y=bar->plank->Top;
    }
    else if(ball_y > bar->plank->Top+bar->plank->Height){
        cd_y=bar->plank->Top+bar->plank->Height;
    }
    else{
        cd_y=ball_y;
    }

    //最近的點在圓內
    if(pow(cd_x-(ball_x),2)+pow(cd_y-(ball_y),2) <= pow(iceball->Width/2,2)){
        if(cd_y-ball_y==0||cd_x-ball_x==0){
            iceball->Top=bar->plank->Top - iceball->Height-2;
            dy=sqrt(pow(dy,2));
        }
        if(cd_y-ball_y!=0){
            dy=-dy;
        }
        if(cd_x-ball_x!=0){
            dx=-dx;
        }
        judge=1;        //當球碰到紅色板子，判定為紅方的球
    }
    //----------------------------------------------------------------------
    //藍方玩家
    //第二個bar的x的最近偏移量
    if(ball_x < barr->plank->Left){
        cd_x=barr->plank->Left;
    }
    else if(ball_x > barr->plank->Left+barr->plank->Width){
        cd_x=barr->plank->Left+barr->plank->Width;
    }
    else{
        cd_x=ball_x;
    }
    //第二個bar的y的最近偏移量
    if(ball_y < barr->plank->Top){
        cd_y=barr->plank->Top;
    }
    else if(ball_y > barr->plank->Top+barr->plank->Height){
        cd_y=barr->plank->Top+barr->plank->Height;
    }
    else{
        cd_y=ball_y;
    }

    //最近的點在圓內
    if(pow(cd_x-(ball_x),2)+pow(cd_y-(ball_y),2) <= pow(iceball->Width/2,2)){
        if(cd_y-ball_y==0||cd_x-ball_x==0){
            iceball->Top=barr->plank->Top+barr->plank->Height + iceball->Height+2;
            dy=-sqrt(pow(dy,2));
        }
        if(cd_y-ball_y!=0){
            dy=-dy;
        }
        if(cd_x-ball_x!=0){
            dx=-dx;
        }
        judge=0;        //當球碰到藍色板子，判定為藍色的球
    }

    if(iceball->Left+iceball->Width>=Form1->ClientWidth||iceball->Left<0){
        dx=-dx;
    }
    //----------------------------------------------------------------------
   //與障礙物碰撞
    //障礙物的x的最近偏移量
    if(obs!=NULL){
        if(ball_x < obs->ob->Left){
            cd_x=obs->ob->Left;
        }
        else if(ball_x > obs->ob->Left+obs->ob->Width){
            cd_x=obs->ob->Left+obs->ob->Width;
        }
        else{
            cd_x=ball_x;
        }
        //障礙物的y的最近偏移量
        if(ball_y < obs->ob->Top){
            cd_y=obs->ob->Top;
        }
        else if(ball_y > obs->ob->Top+obs->ob->Height){
            cd_y=obs->ob->Top+obs->ob->Height;
        }
        else{
            cd_y=ball_y;
        }
        
        //最近的點在圓內
        if(pow(cd_x-(ball_x),2)+pow(cd_y-(ball_y),2) <= pow(iceball->Width/2,2)){
            if(cd_y-ball_y==0||cd_x-ball_x==0){
                dy=-dy;
                dx=-dx;
                if(obs->color==1){
                    if(judge){
                        bar->plank->Width+=50;
                        iceball->Brush->Color=clWhite;
                    }else{
                        barr->plank->Width+=50;
                        iceball->Brush->Color=clWhite;
                    }
                }
                if(obs->color==2){
                    if(judge){
                        bar->plank->Width*=0.8;
                        iceball->Brush->Color=clScrollBar;
                    }else{
                        barr->plank->Width*=0.8;
                        iceball->Brush->Color=clScrollBar;
                    }
                }
                obs->ob->~TShape();
                obs=NULL;
            }
        }
    }
    //----------------------------------------------------------------------
    //紅方球掉出視窗外則消失
    for(int i=0;i<num;i++){
        if(bs[i]!=NULL){
            if(bs[i]->iceball->Top+bs[i]->iceball->Height>=Form1->ClientHeight
            ){
                score_blue=(score_blue+ball_score);    //計算分數
                Form1->Label2->Caption=String(score_blue);
                bs[i]->~ball();
                bs[i]=NULL;     //避免空指東西
            }
        }
    }
    //藍方球掉出視窗外則消失
    for(int i=0;i<num;i++){
        if(bs[i]!=NULL){
            if(bs[i]->iceball->Top<0){
                score_red=(score_red+ball_score);       //計算分數
                Form1->Label1->Caption=String(score_red);
                bs[i]->~ball();
                bs[i]=NULL;     //避免空指東西

            }
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
    bs[num++]=new ball(Form1);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{                                                   //紅方玩家
    if(bar->plank->Left>0){
        if(GetAsyncKeyState(VK_LEFT)){
            bar->plank->Left=bar->plank->Left-10;
        }
    }
    if(bar->plank->Left+bar->plank->Width<=Form1->ClientWidth){
        if(GetAsyncKeyState(VK_RIGHT)){
            bar->plank->Left=bar->plank->Left+10;
        }
    }
    if(bar->plank->Top>Form1->ClientHeight/2){
        if(GetAsyncKeyState(VK_UP)){
            bar->plank->Top=bar->plank->Top-10;
        }
    }
    if(bar->plank->Top+bar->plank->Height<=Form1->ClientHeight){
        if(GetAsyncKeyState(VK_DOWN)){
            bar->plank->Top=bar->plank->Top+10;
        }
    }
    //--------------------------------------------------------------
    if(barr->plank->Left>0){                       //藍方玩家
        if(GetAsyncKeyState(65)&0x8000){
            barr->plank->Left=barr->plank->Left-10;
        }
    }
    if(barr->plank->Left+barr->plank->Width<=Form1->ClientWidth){
        if(GetAsyncKeyState(68)&0x8000){
            barr->plank->Left=barr->plank->Left+10;
        }
    }
    if(barr->plank->Top>0){
        if(GetAsyncKeyState(87)&0x8000){
            barr->plank->Top=barr->plank->Top-10;
        }
    }
    if(barr->plank->Top+barr->plank->Height<=Form1->ClientHeight/2-barr->plank->Height){
        if(GetAsyncKeyState(83)&0x8000){
            barr->plank->Top=barr->plank->Top+10;
        }
    }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer2Timer(TObject *Sender)
{
    game_time--;
    Form1->Caption="遊戲時間:";
    Form1->Caption=Form1->Caption+game_time;

    if(game_time%5==0&&game_time!=60){
            bs[num++] = new ball(Form1);
    }
    
    if(game_time==0){
        for(int i=0;i<num;i++){
            bs[i]->~ball();
            bs[i]=NULL;
        }
        Timer3->Enabled=true;
        Timer2->Enabled=false;
    }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer3Timer(TObject *Sender)
{
    //當遊戲時間為0時，進入瘋狂模式
    Form1->Color=clBlack;
    crazy_time--;
    Form1->Caption="瘋狂模式時間:";
    Form1->Caption=Form1->Caption+crazy_time;

    if(crazy_time%1==0&&crazy_time!=15){
            bs[num++] = new ball(Form1);
    }

    if(crazy_time==0){
        for(int i=0;i<num;i++){
            bs[i]->~ball();
            bs[i]=NULL;
        }
        Timer3->Enabled=false;
        ShowMessage("遊戲結束");

    }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)
{
    //重新開始一局
    Timer2->Enabled=true;
    Timer3->Enabled=false;
    Form1->Color=clGradientInactiveCaption;
    bar->plank->Width=184;
    barr->plank->Width=184;
    num=0;
    game_time=60;
    crazy_time=15;
    score_red=0;
    score_blue=0;
    srand(time(NULL));
    bs[num++] = new ball(Form1);
    bar = new player_bar(Form1,Shape1);
    barr = new player_bar(Form1,Shape2);
    obs = new obstacle(Form1);
    Form1->Label1->Caption="0";
    Form1->Label2->Caption="0";
}
//---------------------------------------------------------------------------


