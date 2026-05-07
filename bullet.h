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
    virtual bool getFriendly()
    {
	   return friendly;
    }
	float getX();
	float getY();
	bool getActive();
	void setX(float);
	void setY(float);
	virtual void setActive(bool, char** lvl, float width, float height);
	virtual void setActive(bool);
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
void bullet::setActive(bool val, char** lvl, float width, float height)
{
	active = val;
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
		bulletSprite.setScale(0.1f, 0.1f);
		initialX = xx;
		initialY = yy;
		//to decide whether it can hurt shieldedSoldier
		active = 1;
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
		if (direction <= 1)
		{
			bulletSprite.setTexture(texR);
		}
		else
			bulletSprite.setTexture(texL);

	


		bulletSprite.setScale(0.1f, 0.1f);
		window.draw(bulletSprite);
	}

};

class rocketBullet : public bullet
{
private:
    float explosionX=0;
    float explosionY=0;
    int explosionRadiusX=3;
    int explosionRadiusY=1;
    bool exploding = false;
    Clock explodingTimer;
    Texture explodingTex;
    Sprite explosionSprite;
    int xCoords[15] = { 0,30,55,79,104,132,163,194,229,266,304,340,378,417,449 };
    int frameWidths[15] = { 28,24,23,25,28,30,30,35,36,36,37,38,38,33,35 };
    int frameHeight = 37;
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 1;
    int frameCount = 15;

public:
	rocketBullet(float xx, float yy,int dir,float speedX,float speedY,bool friendly)
		: bullet(xx, yy, true, 50, speedX, speedY, direction,friendly)
	{
		texR.loadFromFile("Sprites\\ammoSprites\\rocketSpriteRight.png");
		texL.loadFromFile("Sprites\\ammoSprites\\rocketSpriteLeft.png");
		explodingTex.loadFromFile("Sprites/Enemies/explosion.png");
		explosionSprite.setTexture(explodingTex);
		explosionSprite.setTextureRect(IntRect(0,0,28,frameHeight));
		bulletSprite.setScale(0.1f, 0.1f);
		
	}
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
	void explode(char** lvl,float width,float height)
	{
	    explosionX = x/64;
	    explosionY = y/64;
	    
	    exploding = true;

	    float startY = explosionY - explosionRadiusY;
	    float endY = explosionY + explosionRadiusY;
	    for (int i = startY; i <= endY; i++)
	    {

		   int k = 0;
		   //makes crater smaller at bottom

		   if (i<0 || i>=height)
			  continue;
		   for (int j = explosionX-explosionRadiusX+2*k; j <= explosionX+explosionRadiusX-2*k; j++)
		   {
			  if (j<0 || j>=width)
				 continue;

			  //also check for bedrock
			  if (lvl[i][j] == 'd')
				 continue;

			  lvl[i][j] = 'a';
		   }
		   k++;
	    }


	}

/*	void setActive(bool val) override
	{
	    active = val;
	}*/
	void setActive(bool val,char** lvl,float width,float height) override
	{

	   if(val==false && exploding!=true)//if the collision triggers during explosion,dont explode again.
	   {
		  explode(lvl, width, height);
		  explodingTimer.restart();
	   }


	}
	void update() override
	{
	    if(!exploding)
	    {
		   x += speedX;
		   if (x < 0 || x>110 * 64) active = false;
		   speedY += 0.5f;
		   y += speedY;

		   

	    }
	    

		if (exploding == true)	 //once explosion has begun, keep it going  until animation runs out.
		{
		    if (explodingTimer.getElapsedTime().asMilliseconds() > 150)
		    {
			   active = false;

		    }
		    else
		    {
			   frameSpeed++;
			   if (frameSpeed >= framesPerLoop)
			   {
				  frameSpeed = 0;
				  currentFrame++;
				  if (currentFrame >= frameCount)
				  {
					 currentFrame = 0;
				  }
			   }

			   explosionSprite.setTextureRect(IntRect(xCoords[currentFrame], 0, frameWidths[currentFrame], frameHeight));




		    }
		}


	}
	void draw(RenderWindow& window, int offset) override
	{
		bulletSprite.setPosition(x - offset, y);
		if (direction == 1)
			bulletSprite.setTexture(texR);
		else bulletSprite.setTexture(texL);


		if(exploding)
		{
		    explosionSprite.setPosition(explosionX - offset, explosionY);
		    explosionSprite.setScale(2.f, 2.f);
		    window.draw(explosionSprite);
		}
		else
		{
		    bulletSprite.setScale(0.1f, 0.1f);
		    window.draw(bulletSprite);
		}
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