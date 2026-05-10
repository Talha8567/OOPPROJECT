#pragma once
#include "metalSlug.h"
using namespace std;
using namespace sf;

class Explosion
{
protected:
    float explosionX = 0;
    float explosionY = 0;
    int explosionRadiusX = 3;
    int explosionRadiusY = 2;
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
    int damage = 0;
    bool damageDealt = 0;
    bool friendly = 0;
    Clock damageTimer;

public:
    Explosion(float expX, float expY, float expRadX, float expRadY, int dmg, char** lvl, float width, float height,bool friendly) :explosionX(expX), explosionY(expY), explosionRadiusX(expRadX), explosionRadiusY(expRadY)
	   , damage(dmg),friendly(friendly)
    {
	   explodingTex.loadFromFile("Sprites/Enemies/explosion.png");
	   explosionSprite.setTexture(explodingTex);
	   explosionSprite.setTextureRect(IntRect(0, 0, 28, frameHeight));
	   exploding = true;

	   explode(lvl, width, height);
	   damageTimer.restart();
    }
    void update()
    {
	   if (exploding == true)	 //once explosion has begun, keep it going  until animation runs out.
	   {
		  if (explodingTimer.getElapsedTime().asMilliseconds() > 150)
		  {

			 exploding = false;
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
    bool getActive()
    {
	   return exploding;
    }
    void draw(RenderWindow& window, int offset)
    {
	   explosionSprite.setPosition(explosionX - offset, explosionY);
	   explosionSprite.setScale(2.f, 2.f);
	   window.draw(explosionSprite);

    }
    int getDamage()
    {
	   return damage;
    }
    float getX()
    {
	   return explosionX;
    }
    float getY()
    {
	   return explosionY;
    }
    float getRadiusY()
    {
	   return explosionRadiusY;
    }

    bool canDamage()
    {
	   if (damageTimer.getElapsedTime().asMilliseconds() < 50)
	   {
		  damageDealt = true;
	   }
	   else damageDealt = false;
	   return damageDealt;
    }
    float getRadiusX()
    {
	   return explosionRadiusX;
    }
    bool getFriendly()
    {
	   return friendly;
    }
    void explode(char** lvl, float width, float height)
    {

	   float startY = explosionY/64 - explosionRadiusY;
	   float endY = explosionY/64 + explosionRadiusY;

	   int k = 0;
	   //makes crater smaller at bottom
	   for (int i = startY; i <= endY; i++)
	   {

	

		  if (i < 0 || i >= height)
			 continue;								   //exclude last cell
		  for (int j = explosionX/64 - explosionRadiusX +  k; j < explosionX/64 + explosionRadiusX -  k; j++)
		  {
			 if (j < 0 || j >= width)
				continue;

			 //also check for bedrock
			 if (lvl[i][j] == 'd')
				continue;

			 lvl[i][j] = 'a';
		  }
		  k++;
	   }


    }
};

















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
	bool inf;
public:	
    bullet(float xx = 0, float yy = 0, bool activ = false, float dmg = 1, float sx = 50000, float sy = 0, int dir = 1, bool friendly = 1,bool inf=0)
	   : x(xx), y(yy), active(activ), damage(dmg), speedX(sx), speedY(sy), direction(dir), friendly(friendly),inf(inf) {}
    virtual ~bullet() {

    }
    virtual bool getFriendly()
    {
	   return friendly;
    }
	virtual float getX();
	virtual float getY();
	virtual bool getActive();
	void setX(float);
	void setY(float);
	virtual Explosion* setActive(bool, char** lvl, float width, float height);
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
Explosion* bullet::setActive(bool val, char** lvl, float width, float height)
{
	active = val;
	return nullptr;
}
void bullet::setActive(bool val)
{
    active = val;
}
class pistolBullet : public bullet
{
public:
    virtual ~pistolBullet()
    {

    }
	pistolBullet(float xx, float yy, int dir,float speedX,float speedY,bool friendly,bool inf)
		: bullet(xx, yy, true, 1, speedX, speedY, dir,friendly,inf)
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
	float getX()
	{
	    return x;
	}
	float getY()
	{
	    return y;
	}
	float getWidth()
	{

	}
	float getHeight()
	{
	}
};

class rocketBullet : public bullet
{
private:
    int explosionRadiusX = 3;
    int explosionRadiusY = 1;

public:
    virtual ~rocketBullet()
    {

    }
	rocketBullet(float xx, float yy,int dir,float speedX,float speedY,bool friendly,bool inf)
		: bullet(xx, yy, true, 50, speedX, speedY, dir,friendly,inf)
	{
		texR.loadFromFile("Sprites\\ammoSprites\\rocketSpriteRight.png");
		texL.loadFromFile("Sprites\\ammoSprites\\rocketSpriteLeft.png");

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
	


	Explosion* setActive(bool val,char** lvl,float width,float height) override
	{
	    active = val;
	    if (val == false)
	    {
		   
		   return new Explosion(x, y, explosionRadiusX, explosionRadiusY,5,lvl,width,height,friendly);
		
	    }
	    return nullptr;
	}
	void update() override
	{
	 
		   x += speedX;
		   if (x < 0 || x>110 * 64) active = false;
		   speedY += 0.5f;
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


/*class flameShotBullets :public bullet
{

protected:
    Clock canDamageClock;
    double rad;
    float PlayerX = 0, PlayerY = 0;
public:
    flameShotBullets(float xx, float yy, int dir, float speedX, float speedY, bool friendly, bool inf)
	   : bullet(xx, yy, true, 1, speedX, speedY, dir, friendly, inf)
    {
	   texR.loadFromFile("Sprites\\ammoSprites\\bulletSpriteRight.png");
	   texL.loadFromFile("Sprites\\ammoSprites\\bulletSpriteLeft.png");
	   damage = 2;
	   bulletSprite.setScale(0.1f, 0.1f);
	   initialX = xx;
	   initialY = yy;
	   //to decide whether it can hurt shieldedSoldier
	   active = 1;
	   canDamageClock.restart();
	   rad=atan2(speedY, speedX);
    }
    void update() override
    {
	   x ;
	   y ;
	   
    }

    void draw(RenderWindow& window, int offset) override
    {
	 
	   
	   if (direction <= 1)
	   {

		  bulletSprite.setTexture(texR);
	   }
	   else
	   {

		  bulletSprite.setTexture(texL);
	   }

	   bulletSprite.setPosition(x - offset, y);


	   bulletSprite.setScale(0.1f, 0.1f);
	   window.draw(bulletSprite);
    }
    Explosion* setActive(bool val, char** lvl, float width, float height)override
    {
	   return nullptr;//does not set active to false because this function is only called in collision;
	   //flamethrower bullets will only be deleted, not deactivated.
    }

    int getDamage()override {
	   if (canDamageClock.getElapsedTime().asMilliseconds() < 50)
	   {
		  return damage;
	   }
	   else return 0;
    }

};*/



class Grenade :public bullet
{
protected:
    int blastRadius = 3;
/*    Texture texR;
    Sprite grenadeSprite;*/
   float accX = 0, accY = 0;
    bool thrown = false;
public:
    virtual ~Grenade()
    {

    }
	Grenade(float xx, float yy, int direction,bool friendly)
		: bullet(xx, yy, false, 5,5, 10, direction,friendly)
	{	
		texR.loadFromFile("Sprites\\ammoSprites\\grenadeSprite.png");
		bulletSprite.setTexture(texR);
		bulletSprite.setScale(0.1f, 0.1f);
		thrown = false;
		active = true;
	}
	void update() override
	{
		x += speedX;
		if (x < 0 || x>110*64) active = false;
		if (y > 14 * 64) active = false;
		speedY += accY;
		y += speedY;
	}
	void throwGrenade(float iniX, float iniY, float angle)
	{
	    x = iniX;
	    y = iniY;

	    active = 1;

	    //angle is in degrees(probably)


	    float rad = (angle) * (3.1415927 / 180.f);


	
		   speedX = -23 * cos(rad);
	    
		   if (!friendly)
			  speedX *= -1;

	    speedY = -23 * sin(rad);//negative because we want it go upwards

	    //initial velocity through components
	    accX = 0;
	    accY = 0.5;
	    //tweak this value it is supposed to represent gravity in projectile motion
	    thrown = true;
	}
	Explosion* setActive(bool val, char** lvl, float width, float height) {
	    active = false;
	    return new Explosion(x, y, blastRadius, 1, damage, lvl, width, height, friendly);
	}
	void draw(RenderWindow& window, int offset)
	{
	    if (!active || !thrown)
		   return;
		bulletSprite.setPosition(x - offset, y);
		bulletSprite.setScale(0.1f, 0.1f);
		window.draw(bulletSprite);
	
	}

	bool getActive()
	{
	    return active;
	}
	bool getThrown()
	{
	    return thrown;
	}
	int getDamage()
	{
	    return 0;
	}
};