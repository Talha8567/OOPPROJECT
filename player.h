#pragma once
using namespace std;
#include"Weapons.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
using namespace sf;

class Player
{
private:
	float x;
	float y;
	float speed;
	float hp;
	bool onGround;
	Texture playerTextureSheet;
	float velocityY;
	float velocityX;
	float maxSpeedX;
	float maxSpeedY;
	float accelerationX;
	float accelerationY;
	float jumpStrength;
	Sprite playerSpriteUpper;
	Sprite playerSpriteLower;
	IntRect defaultUpper;
	IntRect defaultLower;
	int upperFrameWidth;
	int lowerFrameWidth;
	float pWidth;
	float pHeight;//both in pixels
	int direction; //1 for right, 2 for left
	int aimDir;
	
public:
    float updateAim(float x, float y);
    void setVelX(float x)
    {
	   velocityX = x;
    }
    void setVelY(float y)
    {
	   velocityY = y;
    }

    float getWidth()
	{
	   return pWidth;
    }
    float getHeight()
    {
	   return pHeight;
    }
    float getvelX()
    {
	   return velocityX;
    }
    float getvelY()
    {
	   return velocityY;
    }
	Player(int xx = 380, int yy = 300, int h = 50, int sped = 3) : x(xx), y(yy), hp(h), speed(sped), onGround(false), jumpStrength(10), maxSpeedX(8), maxSpeedY(15), velocityY(0)
		, accelerationX(1.5f), accelerationY(0.5f), velocityX(0)
	{
		playerTextureSheet.loadFromFile("Sprites\\Marco Russi clear.png");
		playerSpriteUpper.setTexture(playerTextureSheet);
		
		defaultUpper.left = 79;
		defaultUpper.top = 2338;
		defaultUpper.width = 38;
		defaultUpper.height = 24;
		
		playerSpriteUpper.setTextureRect(defaultUpper);
		playerSpriteUpper.setScale(64.0f/38.0f, 64.0f/24.0f);
		pWidth = defaultUpper.getSize().x *playerSpriteUpper.getScale().x ;
		pHeight = defaultUpper.getSize().y * playerSpriteUpper.getScale().y *2 -10;

		defaultLower.left = 12;
		defaultLower.top = 594;
		defaultLower.width = 147.0f/6.0f;
		defaultLower.height = 22;

		playerSpriteLower.setTexture(playerTextureSheet);
		playerSpriteLower.setTextureRect(defaultLower);
		playerSpriteLower.setScale(64.0f / (147.0f / 6.0f), 64.0f / 22.0f);

		upperFrameWidth = 38.0f;
		lowerFrameWidth = 147.0f / 6.0f;
		//upper body is half of height
	}
	void setX(float xx)
	{
		x = xx;
	}
	void setY(float yy)
	{
		y = yy;
	}
	void setSpeed(int s)
	{
		speed = s;
	}
	void setHp(int h)
	{
		hp = h;
	}
	float getX()
	{
		return x;
	}
	float getY()
	{
		return y;
	}
	float getHp()
	{
		return hp;
	}
	float getSpeed()
	{
		return speed;
	}
	bool PlayerGrounded()
	{
		return onGround;
	}

	void moveRight(int width, int cell_size, char** lvl);
	void moveLeft(int width, int cell_size, char** lvl);
	void jump();
	void update();
	void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth);
	void draw(RenderWindow& window,int offset);
	void updateSprite(float x,float y);
};


void Player::moveRight(int width, int cell_size, char** lvl)// width = level width
{	
	int Pwidth = getWidth();
	int Pheight = getHeight();
	int rightLimit = width * cell_size - Pwidth * 1.5f;

	int right_col = (int)(x + Pwidth) / cell_size;
	int player_row = (int)(y + Pheight / 2) / cell_size;
	bool canMoveRight;
	if (lvl[player_row][right_col] == 'a')
		canMoveRight = true;
	else canMoveRight = false;

	if (x < rightLimit && canMoveRight)
	{
		velocityX += accelerationX;
		if (velocityX > maxSpeedX)velocityX = maxSpeedX;
	}

	direction = 1;

}

void Player::moveLeft(int width, int cell_size, char** lvl)// width = level width
{	
	int leftlimit = cell_size;
	int Pwidth = getWidth();
	int Pheight = getHeight();

	int right_col = (int)x / cell_size;
	right_col--;

	int player_row = (int)(y + Pheight / 2) / cell_size;
	bool canMoveLeft;

	if (lvl[player_row][right_col] == 'a')
		canMoveLeft = true;
	else canMoveLeft = false;

	if (x > leftlimit && canMoveLeft)
	{
		velocityX -= accelerationX;
		if (velocityX < -maxSpeedX)velocityX = -maxSpeedX;
	}
	direction = 2;
}

void Player::jump()
{
	if (onGround)
	{
		velocityY = -jumpStrength;
		onGround = false;
	}
}

void Player::update()
{
    //upward collision


    
	x+=velocityX;
	y += velocityY;
	velocityX *= 0.9f;
}
void Player::draw(RenderWindow& window,int offset)
{
    int negativeOffset = 0;
    if (playerSpriteLower.getScale().x < 0)
    {
	   negativeOffset = pWidth;
    }

    playerSpriteLower.setPosition(x - offset+negativeOffset , y + pHeight/2-10);
    window.draw(playerSpriteLower);


    playerSpriteUpper.setPosition(x - offset+negativeOffset, y);
    window.draw(playerSpriteUpper);




}

void Player::gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth)
{
	float offset_y = y;
	offset_y += velocityY;
	int Pheight = getHeight();
	int Pwidth = getWidth();

	char bottom_mid_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(x + Pwidth / 2) / cell_size];
	char top_mid = lvl[(int)(offset_y) / cell_size][(int)(x + Pwidth / 2) / cell_size];

	if (bottom_mid_down == 'g' || bottom_mid_down == 'd')
	{
		onGround = true;
		int block = ((int)(offset_y + Pheight) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
		float targetblock = block - Pheight;
		y += (targetblock - y) * 0.2;
		velocityY = 0;
	}
	else
	{
		onGround = false;
		y = offset_y;
	}


	if (top_mid == 'd' || top_mid == 'g')
	{
		int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
		y = blockBottom;
		velocityY = 0;
	}

	int rowblockabove = offset_y / cell_size; // row index of the block above the player
	if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	{
		int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
		y = roofblock; // move players top to the bottom edge of roof tile
		velocityY = 0;  // stop it from goin up
	}

	if (!onGround)
	{
		velocityY += accelerationY;
		if (velocityY > maxSpeedY) velocityY = maxSpeedY;
	}
	else
	{
		velocityY = 0;
	}
}

void Player::updateSprite(float MouseX,float MouseY)
{

    float angle = updateAim(MouseX, MouseY);




    float absScaleLower = (playerSpriteLower.getScale().x < 0) ? -playerSpriteLower.getScale().x : playerSpriteLower.getScale().x;
    float absScaleUpper = (playerSpriteUpper.getScale().x < 0) ? -playerSpriteUpper.getScale().x : playerSpriteUpper.getScale().x;


    int offset = 0;
    if (velocityX < 0||direction==2)
    {   
	   //if towards left, mirror across y axis 
	   offset = lowerFrameWidth;
	   playerSpriteLower.setScale(-absScaleLower, playerSpriteLower.getScale().y);
	   playerSpriteUpper.setScale(-absScaleUpper, playerSpriteUpper.getScale().y);
    }
    else if (velocityX > 0 || direction==1)
    {

	playerSpriteLower.setScale( absScaleLower, playerSpriteLower.getScale().y);
	playerSpriteUpper.setScale( absScaleUpper, playerSpriteUpper.getScale().y);


    }



    static int count = 0;


    int controlSpeed = 6;
    int multiplier = (count/controlSpeed) % 6;
    if (velocityX < 1 && velocityX>-1)
    {
	   multiplier = 3;
    }
    playerSpriteLower.setTextureRect(IntRect(defaultLower.left + multiplier*lowerFrameWidth +offset, defaultLower.top, defaultLower.width, defaultLower.height));
    
    if(velocityX>1 || velocityX<-1)
    count++;
    if (count >= 30)
	   count = 0;

    


}

float Player::updateAim(float mouseX, float mouseY)
{
    float run = (x+pWidth/2) - mouseX;
    float rise = (y+pHeight/2)-mouseY;

  


    if (run == 0)
	   run = 1;
    if (run < 0)
	   direction = 2;
    else direction = 1;

    if (rise < 0)
	   rise = 0;

    float angle = atan2(rise, run);
 




    return angle;

}
