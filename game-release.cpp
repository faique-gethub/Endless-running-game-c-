//============================================================================
// Name        : Tetris.cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Tetris...
//============================================================================
#ifndef TETRIS_CPP_
#define TETRIS_CPP_
#include "util.h"
#include <iostream>
#include<vector>
#include<algorithm>
//#include<cstdlib>
#include<ctime>
#include<string>
//#include<sys/wait.h>
//#include<stdlib.h>
//#include<stdio.h>
#include<unistd.h>
#include<sstream>
#include<cmath>
#include<fstream>
int x=200,y=830;
int sq_x[3];
int sq_y[3];
int sq_x2[3];
int sq_y2[3];
int distanc=0;
int coin=0;
int x_1=300;
int y_1=300;
int lives=3;
bool END=0;
bool gamepaused=false;
int a_ix=300;
int a_iy=800;
bool a_i=false;
int speed;
string name="";
bool startgame=0;//

void savescore(int coin)//declare the function
{//app is a apppend mode
 ofstream save("progress_report.txt",ios::app);//ofstream i use it for saving the output
 save<<coin<<endl;//use of odd data with new without deleting any thing
}
// for basic math functions such as cos, sin, sqrt
using namespace std;

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
    glMatrixMode( GL_MODELVIEW);
    glLoadIdentity();
}


/*
 * Main Canvas drawing function.
 * */
 int x5=300,y5=300;
void Display(){
if(startgame==0)
{
DrawString( 400, 600, "NAME : ", colors[RED]);
DrawString( 550, 600, name.c_str(), colors[RED]);
 glutSwapBuffers(); 
 return;
}
    // set the background color using function glClearColotgr.
    // to change the background play with the red, green and blue values below.
    // Note that r, g and b values must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.
if(END==1)
{
glClearColor(0.0,0.0,0.0,1.0);
glClear(GL_COLOR_BUFFER_BIT); 

DrawSquare(  200,200 ,450,colors[TEAL]);
DrawString( 230, 600, "NAME : "+name, colors[RED]);
DrawString( 230, 560, "BOOST : "+to_string(speed), colors[RED]);
 DrawString( 230, 520, "LIVE : "+to_string(lives), colors[RED]);
  DrawString( 230, 480, "HIGH_SCORE : "+to_string(coin), colors[RED]);
  DrawString( 230, 440, "BOOST : "+to_string(speed), colors[RED]);
  DrawString( 230, 400, "PRESS 'S' TO RESTART: : ", colors[RED]);
  glutSwapBuffers(); 
  return;
  
  }

    glClearColor(0.2/*Red Component*/, 0.15/*Green Component*/,
            0.15/*Blue Component*/, 1.0 /*Alpha component*/);// Red==Green==Blue==1 --> White Colour
    glClear(GL_COLOR_BUFFER_BIT);   //Update the colors
    
	

      //This will draw a square shape of size 100x100  at x=300 and y=300
    DrawString( 10, 800, "DISTANCE : "+to_string(distanc), colors[RED]);
    distanc++;
    DrawString( 700, 800, "LIVE : "+to_string(lives), colors[RED]);// this will print given string at x=50 , y=600
    DrawString( 10, 750, "game started", colors[RED]); 
    DrawString( 10, 700, "SCORE : "+to_string(coin), colors[RED]);
    DrawString( 10, 650, "BOOST : "+to_string(speed), colors[RED]);// this will print given string at x=50 , y=570
     // This will draw a circle at x=200,y=200 of radius 50
     if(END==1)
	DrawString( 300, 400, "GAME OVER PRESS S TO RESTART", colors[BLACK]);																	
																		//                    v1( x,y )   v2( x,y )  , v3( x,y ) 
    DrawTriangle( 0, 0 , 0, 0, 0 , 0, colors[MISTY_ROSE] );  // Trianlge Vertices v1(300,50) , v2(500,50) , v3(400,250)
    
    //DrawLine(int x1, int y1, int x2, int y2, int lwidth, float *color)
    DrawLine( 849 , 0 ,  0 , 0 , 10 , colors[BLACK] );
    DrawLine( 849, 849, 849, 0, 5,colors[BLACK]);
     DrawLine( 0, 849 ,  849, 849, 10 , colors[BLACK] );
     DrawLine( 0 , 849 ,  0, 0 , 10 , colors[BLACK] );	
	DrawLine( 300 , 0 ,  300, 370 , 10 , colors[BLACK] );
	DrawLine( 300 , 850 ,  300, 270 , 10 ,colors[BLACK] );
DrawLine( 600 , 850 ,  600, 330 , 10 ,colors[BLACK] );
DrawLine( 600 , 0 ,  600, 370 , 10 , colors[BLACK] );
	
	
	DrawRoundRect(x5,y5,20,30,colors[GRAY],5.0);
	for(int i=0;i<3;i++)
	{ 
	DrawSquare(  sq_x[i],  sq_y[i],20,colors[RED]);
	DrawCircle( sq_x2[i], sq_y2[i] , 20 , colors[RED]);}
      DrawCircle( x_1, y_1 , 20 , colors[YELLOW]);
      if(a_i)
      DrawSquare(a_ix,a_iy,22,colors[BLACK]);
	
	//DrawRoundRect(x5,y5,5,10,colors[DARK_OLIVE_GREEN],35.5);	
	
	//DrawRoundRect(200,100,100,50,colors[LIME_GREEN],40);
	
	
     
     
     
   glutSwapBuffers(); // do not modify this line..
   
}

/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
 * is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 *
 * */

void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT   /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
				x5-=25;		
			
		  // what to do when left key is pressed...
      
      
    } else if (key == GLUT_KEY_RIGHT  /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {
    x5+=5;//move right
		
    } else if (key == GLUT_KEY_UP) /*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/ {
    y5+=25;//move up y axis
        
    }
    else if (key == GLUT_KEY_DOWN)   /*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/ {
    y5-=25;//move down y axis
		
    }
    if(x5<0)
x5=5;
if(x5>849)
x5=840;
if(y5<0)
y5=5;
if(y5>850)
y5=800;



    /* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
     * this function*/
     glutPostRedisplay();

}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y) {
    if (key == KEY_ESC/* Escape key ASCII*/) {
        exit(1); // exit the program when escape key is pressed.
    }
    if (key == 'R' || key=='r'/* Escape key ASCII*/) {
        if(!END)
        gamepaused=false;//
        // exit the program when escape key is pressed.
    	//aswangle+=90;
    }
    if (key == 'P' || key=='p'/* Escape key ASCII*/) {
        if(!END)//here game end ni hoi or game pause bii nii toa game paused  hojai gi kioo kai true h pause kiya hoa
        gamepaused=true;// exit tprogram when escape key is pressed.
    	//aswangle+=90;
    }
    
    if(key=='x' || key=='X')//in start we have to press x to start the game
      startgame=1;
      
      else if(key>='A' || key<='Z')//the all alphabets stored
      {
        char d=(char)key;//unsigned char h key
        name=name+d;
        }
        
        else if(key>='a' || key<='z')
      {
        char d=(char)key;//
        name=name+d;
        }
    
    
    if(key=='s'||key=='S')
    {if(END==1)
    {x5=300;
    y5=300;
    lives=3;
    coin=0;
    distanc=0;
    END=0;
    gamepaused=false;
    a_i=false;
    
    
	}}
    
    glutPostRedisplay();
}

/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */

void Timer(int m) {
 
if(gamepaused){
glutTimerFunc(1000.0 / FPS, Timer, 0);
return;}


 if(x5>840)
 x5=840;


if(y5<0)
y5=9;
if(y5>840)
y5=835;
 
 if(y<0)
 y=830;
 for(int i=0;i<3;i++)
 {if(abs(x5-sq_x[i])<20&&abs(y5-sq_y[i])<20)//here i did the collision of obstacles
 {sq_y[i]=850;
 sq_x[i]=rand()%800+20;
 lives--;}}//live is equal to 3 
 for(int i=0;i<3;i++)
{
 if(abs(x5-sq_x2[i])<40 && abs(y5-sq_y2[i])<40){
 sq_y2[i]=850;
 sq_x2[i]=rand()%800+20;
 lives--;
 }}
 if(lives<=0)
 {
  savescore(coin);//
 END=1;//end of the game
 gamepaused=true;}//gampaused 
 for(int i=0;i<3;i++){
 sq_y2[i]-=25;
 sq_y[i]-=25;}
 for(int i=0;i<3;i++){
 if(sq_y[i]<0){
 sq_y[i]=800;
 sq_x[i]=rand()%800+20;

 }if(sq_y2[i]<0){
 sq_y2[i]=800;
 sq_x2[i]=rand()%800+20;
 
 }}
 if(distanc>=2000&&!a_i)
 {a_i=true;
 a_ix=x5;
 a_iy=800;}
 if(a_i){
 if(a_ix<x5){
 a_ix+=10;//a.i koa less isliyai kiya h kioo kai  maira a.i =x5 kai or x5 key kii movement sa change horahi h uskii position
 }else if(a_ix>x5){
 a_ix-=10;}
 if(a_iy<y5){
 a_iy+=10;
 }else if(a_iy>y5){
 a_iy-=10;}
 if(abs(x5-a_ix)<20 && abs(y5-a_iy)<20){
 lives--;//<20 is the touch distance between the obstacles
 a_ix=300;//touch hojai toa yha sa start hojai a-i doobara
 a_iy=900;}}
 
 
 if(x_1>0&&y_1<848)//condition for coin x_1
 y_1-=18;
 if(y_1>848)
 y_1=8;
 if(abs(x5-x_1)<40&&abs(y5-y_1)<40){
coin++;//i use it as a score
 x_1=rand()%550+20;//coin distance
 y_1=840;}
 if(y_1<0){
x_1=rand()%550+20;//i did addition because range 0 sa start hotii h toa coin boundary kai andr hii na guss jai iss liyai add kiii h
y_1=rand()%800+50;
 }
speed=distanc/5;//speed 
 
 


 



// implement your functionality here
	glutPostRedisplay();
// once again we tell the library to call our Timer function after next 1000/FPS
    glutTimerFunc(1000.0 / FPS, Timer, 0);
}

/*
 * our gateway main function
 * */
int main(int argc, char*argv[]) {

    int width = 850, height = 850; // i have set my window size to be 800 x 600
    InitRandomizer(); 
    distanc=0;
    for(int i=0;i<3;i++){
    sq_x[i]=rand()%800+20;
	sq_y[i]=rand()%400+20;
	sq_x2[i]=rand()%800+20;
	sq_y2[i]=rand()%600+20;}// seed the random number generator...
    glutInit(&argc, argv); // initialize the graphics library...

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
    glutInitWindowPosition(50, 50); // set the initial position of our window
    glutInitWindowSize(width, height); // set the size of our window
    glutCreateWindow("PF's Game"); // set the title of our game window
    SetCanvasSize(width, height); // set the number of pixels...
 
    

// Register your functions to the library,
// you are telling the library names of function to call for different tasks.
//glutDisplayFunc(display); // tell library which function to call for drawing Canvas.
    glutDisplayFunc(Display); // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
    glutTimerFunc(1000.0 / FPS, Timer, 0);
  

// now handle the control to library and it will call our registered functions when
// it deems necessary...
    glutMainLoop();
    return 1;
}
#endif /* Snake Game */
