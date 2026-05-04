#pragma once
#include "metalSlug.h"
using namespace std;
using namespace sf;

class bullet
{
protected:
	float x;
	float y;
	Sprite bulletSprite;
	Texture texR;
	Texture texL;
	int direction;
	bool active;
	float damage;
	float speedX;
	float speedY;
	bool friendly;
	float height, width;
	float initialX = 0, initialY = 0;
public:	
    bullet(float xx = 0, float yy = 0, bool activ = false, float dmg = 1, float sx = 50000, float sy = 0, int dir = 1, bool friendly = 1)
	   : x(xx), y(yy), active(activ), damage(dmg), speedX(sx), speedY(sy), direction(dir), friendly(friendly) {}

	float getX();
	float getY();
	bool getActive();
	void setX(float);
	void setY(float);
	void setActive(bool);
	virtual void draw(RenderWindow& window, int offset) {}
	virtual int getDamage() { return damage; }
	virtual void update() {}
	float getWidth()
	{
		if (direction == 1)
			return texR.getSize().x * bulletSprite.getScale().x;
		else
			return texL.getSize().x * bulletSprite.getScale().x;
	}
	float getHeight()
	{
		if (direction == 1)
			return texR.getSize().y * bulletSprite.getScale().y;
		else
			return texL.getSize().y * bulletSprite.getScale().y;
	}
	virtual float getInitialX()
	{
	    return initialX;
	}
	virtual float getInitialY()
	{
	    return initialY;
	}
};

float bullet::getX()
{
	return x;
}
float bullet::getY()
{
	return y;
}
bool bullet::getActive()
{
	return active;
}
void bullet::setX(float xx)
{
	x = xx;
}
void bullet::setY(float yy)
{
	y = yy;
}
void bullet::setActive(bool val)
{
	active = val;
}

class pistolBullet : public bullet
{
public:
	pistolBullet(float xx, float yy, int dir,float speedX,float speedY,bool friendly)
		: bullet(xx, yy, true, 1, speedX, speedY, dir,friendly)
	{
		texR.loadFromFile("Sprites\\ammoSprites\\bulletSpriteRight.png");
		texL.loadFromFile("Sprites\\ammoSprites\\bulletSpriteLeft.png");
		damage = 1;
		
		initialX = xx;
		initialY = yy;
		//to decide whether it can hurt shieldedSoldier
	}
	void update() override
	{
		x += speedX;
		if (x < 0 || x>110*64) active = false;

		if (y < 0 || y>14 * 64)
		    active = false;

		//both of the above r based on magic numbers so remember to change these if we ever change width or height

		speedY += 0.00005f;
		y += speedY;
	}

	void draw(RenderWindow& window, int offset) override
	{
		bulletSprite.setPosition(x - offset, y);
		if (direction == 1)
		{
			bulletSprite.setTexture(texR);
		}
		else
			bulletSprite.setTexture(texL);

		bulletSprite.setScale(0.1f, 0.1f);
		window.draw(bulletSprite);
	}

	int getDamage() override
	{
		return damage;
	}
	float getInitialX() override
	{
	    return initialX;
	}
	float getInitialY() override
	{
	    return initialY;
	}
};

class rocketBullet : public bullet
{
public:
	rocketBullet(float xx, float yy, int direction,bool friendly)
		: bullet(xx, yy, true, 50, direction == 1 ? 6.0f : -6.0f, -8.0f, direction,friendly)
	{
		texR.loadFromFile("Sprites\\ammoSprites\\rocketSpriteRight.png");
		texL.loadFromFile("Sprites\\ammoSprites\\rocketSpriteLeft.png");
	}

	void update() override
	{
		x += speedX;
		if (x < 0 || x>1601) active = false;
		speedY += 0.2f;
		y += speedY;
	}
	void draw(RenderWindow& window, int offset) override
	{
		bulletSprite.setPosition(x - offset, y);
		if (direction == 1)
			bulletSprite.setTexture(texR);
		else bulletSprite.setTexture(texL);

		bulletSprite.setScale(0.1f, 0.1f);
		window.draw(bulletSprite);
	}
};

/*class grenade :public bullet
{
public:
	grenade(float xx, float yy, int direction)
		: bullet(xx, yy, true, 75, direction == 1 ? 5.0f : -5.0f, -10.0f, direction)
	{	
		texR.loadFromFile("Sprites\\ammoSprites\\grenadeSprite.png");
		bulletSprite.setTexture(texR);
	}
	void update() override
	{
		x += speedX;
		if (x < 0 || x>1601) active = false;
		speedY += 0.2f;
		y += speedY;
	}
	void draw(RenderWindow& window, int offset)
	{
		bulletSprite.setPosition(x - offset, y);
		bulletSprite.setScale(0.1f, 0.1f);
		window.draw(bulletSprite);
	}
};*/