//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
    TShape *Shape1;
    TShape *Shape2;
    TButton *Button1;
    TTimer *Timer1;
    TTimer *Timer2;
    TLabel *Label1;
    TLabel *Label2;
    TTimer *Timer3;
    TLabel *Label3;
    TLabel *Label4;
    TButton *Button3;
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall Timer2Timer(TObject *Sender);
    void __fastcall Timer3Timer(TObject *Sender);
    void __fastcall Button3Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
//繼承
class basic{
    private:
    protected:
        int color;
        int ball_score;
    public:
};
//---------------------------------------------------------------------------
//球
class ball:public basic{
    friend void __fastcall TForm1::Timer3Timer(TObject *Sender);
    private:
        TShape *iceball;
        TTimer *move;
        int dx,dy;
        int judge;  //判斷球的歸屬方
    protected:
    public:
        ball(TForm *Screen);
        ball();
        ~ball();
        void __fastcall timer(TObject *Sender);
};

ball::ball(TForm *Screen){
    this->dx=dx;
    this->dy=dy;
    this->ball_score=ball_score;
    ball_score=1;
    judge=2;
    iceball=new TShape(Screen);
    iceball->Parent=Screen;
    iceball->Shape=stCircle;
    color=1+rand()%3;
    int change;       //改變出球方向
    change=rand()%2;
    switch(color){
        case 1:
            iceball->Brush->Color=clRed;
            dx=10;
            if(change){
                dy=-10;
            }else{
                dy=10;
            }
            ball_score=5;
            break;
        case 2:
            iceball->Brush->Color=clGreen;
            dx=8;
            if(change){
                dy=-8;
            }else{
                dy=8;
            }
            ball_score=3;
            break;
        case 3:
            iceball->Brush->Color=clBlue;
            dx=6;
            if(change){
                dy=-6;
            }else{
                dy=6;
            }
            ball_score=1;
            break;

    }
    iceball->Left=0;
    iceball->Top=328;
    iceball->Width=50;
    iceball->Height=50;
    move=new TTimer(Screen);
    move->OnTimer=timer;
    move->Interval=8;
    move->Enabled=true;
}

ball::ball(){

};

ball::~ball(){
    iceball->~TShape();
    move->~TTimer();
}
//---------------------------------------------------------------------------
//板子
class player_bar{
    friend class ball;
    friend void __fastcall TForm1::Timer1Timer(TObject *Sender);
    friend void __fastcall TForm1::Button3Click(TObject *Sender);
    private:
        TShape *plank;
    protected:
    public:
        player_bar(TForm *Screen,TShape *plank);
        player_bar();
        ~player_bar();
};

player_bar::player_bar(TForm *Screen,TShape *plank){
    this->plank=plank;
}

player_bar::player_bar(){

}

player_bar::~player_bar(){
    plank->~TShape();
}
//---------------------------------------------------------------------------
//障礙物
class obstacle:public basic{
    friend class ball;
    private:
        TShape *ob;
    protected:
    public:
        obstacle(TForm *Screen);
        obstacle();
        ~obstacle();
};

obstacle::obstacle(TForm *Screen){
    ob= new TShape(Screen);
    ob->Parent=Screen;
    ob->Shape=stRectangle;
    //設定障礙物的出現範圍
    ob->Top=(rand()%248)+180;   //496為624-128
    ob->Left=(rand()%613-50);
    ob->Height=45;
    ob->Width=45;
    color=1+rand()%2;
    switch(color){
        case 1:
            ob->Brush->Color=clWhite;
            break;
        case 2:
            ob->Brush->Color=clScrollBar;
            break;
    }
}

obstacle::obstacle(){

}

obstacle::~obstacle(){
    ob->~TShape();
}
//---------------------------------------------------------------------------



