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
	Texture playerTexture;
	float velocityY;
	float velocityX;
	float maxSpeedX;
	float maxSpeedY;
	float accelerationX;
	float accelerationY;
	float jumpStrength;
	Sprite playerSprite;
	float pWidth;
	float pHeight;//both in pixels
	int direction; //1 for right, 2 for left

public:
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
		playerTexture.loadFromFile("Sprites\\Character.png");
		playerSprite.setTexture(playerTexture);
		playerSprite.setScale(0.2f, 0.2f);
		pWidth = playerTexture.getSize().x * 0.2f;
		pHeight = playerTexture.getSize().y * 0.2f;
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
	playerSprite.setPosition(x-offset, y);
	window.draw(playerSprite);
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

