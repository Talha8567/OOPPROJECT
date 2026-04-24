#pragma once
using namespace std;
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


public:
    void setVelX(float x)
    {
	   velocityX = x;
    }
    void setVelY(float y)
    {
	   velocityY = y;
    }

    float getWidth(){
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
	Player(int xx = 380, int yy = 300, int h = 50, int sped = 3) : x(xx), y(yy), hp(h), speed(sped), onGround(true), jumpStrength(10), maxSpeedX(8), maxSpeedY(15), velocityY(0)
		, accelerationX(1.0f), accelerationY(0.5f), velocityX(0)
	{
		playerTexture.loadFromFile("Sprites\\Character.png");
		playerSprite.setTexture(playerTexture);
		playerSprite.setScale(0.2f, 0.2f);
		pWidth = playerTexture.getSize().x;
		pHeight = playerTexture.getSize().y;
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

	void moveRight();
	void moveLeft();
	void jump();
	void update();
	void gravity();
	void draw(RenderWindow& window,int offset);
};


void Player::moveRight()
{
	velocityX += accelerationX;
	if (velocityX > maxSpeedX) velocityX = maxSpeedX;
}

void Player::moveLeft()
{
	velocityX -= accelerationX;
	if (velocityX < -maxSpeedX) velocityX = -maxSpeedX;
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

void Player::gravity()
{
	if (!onGround)
	{
		velocityY += accelerationY;
		if (velocityY > maxSpeedY) velocityY = maxSpeedY;
	}
	else
	{
		velocityY = 0;
		onGround = true;
	}
	if (y >= 610 && velocityY>=0)// just for now,we change it later when we add collision
	{
		y = 610;
		onGround = true;
		velocityY = 0;
	}
}

