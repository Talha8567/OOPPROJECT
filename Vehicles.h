#pragma once
#include "metalSlug.h"

class Vehicles
{
protected:
    char type[20];
    Texture leftTex;
    Texture rightTex;
    Sprite VeSprite;

    
    
public:
    Vehicles(const char* typeE){
	   strCpy(typeE, type);

    }
    Vehicles()
    {
    }

    virtual void move(float playerX, float playerY, char** lvl) = 0;
    virtual void attack(float playerX, float playerY) = 0;
    //virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl,int offset){}
    virtual void update(float x, float y, char** lvl, int cell_size) {
    
    
    
    }
    virtual void draw(RenderWindow& window, int offset) {}
};

class enemyVehicles:public virtual Vehicles ,public enemies
{
protected:
    int aggroDist;
    bool aggro;
    bool canShoot;
    int shootDist=64;//must be on top

public:
    enemyVehicles(const char* type,float xx,float yy) :Vehicles(type), enemies(xx,yy)
    {
	   
    }
};

class playerVehicles :public virtual Vehicles
{
public:
    playerVehicles(const char* x,float xx,float yy) :Vehicles(x) {

    }


};

class flyingTara :public enemyVehicles
{

protected:
    Grenade* grenades[5];
    int grenadeCount=5;
    
    int xCoordsRight[3] = { 2,85,2 };//last is for still
    int heightsRight[3] = {38,46,37 };
    int yCoordsRight[3] = { 106,103,40 };
    int widthRight[3] = { 82,82,83 };

    int xCoordsLeft[3] = { 600,514,596 };//last is for still
    int heightsLeft[3] = {37,45,36 };
    int yCoordsLeft[3] = { 107,106,41 };
    int widthsLeft[3] = { 81,84,86 };

    int frameCount = 2;//use only 2 for animation loop but use last one for still/shooting
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;
    Clock grenadeTimer;

public:
    flyingTara(float xx,float yy) :enemyVehicles("FlyingTara",xx,yy),grenadeCount(5)
    {
	   
	   for (int i = 0; i < grenadeCount; i++)
	   {
		  grenades[i] = new Grenade(x,y,direction,0);

	   }
	   aggroDist = 1000;
	   rightTex.loadFromFile("Sprites/Enemies/flyingTaraRight.png");
	   leftTex.loadFromFile("Sprites/Enemies/flyingTaraLeft.png");

	   VeSprite.setTexture(leftTex);
	   VeSprite.setTextureRect(IntRect(2,106,82,38));
	   VeSprite.setScale(2, 2);
	   width = widthRight[2] * 2;
	   height = heightsRight[2] * 2;
	   grenadeTimer.restart();
	   shootDist = 64 * 3;
	   speed = 8;

    }
    void move(float playerX, float playerY, char** lvl)
    {
	   if (playerX > x) direction = 1;
	   else direction = 2;

	   if (!aggro)
		  return;



	   if (canShoot) {
		  velocityX = 0;
		
		  return;

	   }
	   float dist = playerX - x;
	   if (dist == 0) return;

	   float absDist = (dist < 0) ? -dist : dist;

	   int multiplier = (dist < 0) ? -1 : 1;

	   velocityX = speed * multiplier;

	   char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	   char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	   char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	   char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	   char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	   char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


/*	   if (velocityX < 0)
	   {
		  bool wall;
		  if (top_left != 'a' || mid_left != 'a')
			 wall = true;
		  else wall = false;

		  if (wall)
		  {
			 char above = lvl[int(y - 20) / 64][int(x) / 64];// to check if top is clear, if yes and it is in ground then it will jump over the block
			 if (above == 'a' && onGround)
			 {
				velocityY = -10; //to jump off the block
			 }
			 else
			 {
				velocityX = 0;
			 }
		  }
	   }
	   else if (velocityX > 0)
	   {
		  bool wall = (top_right != 'a') || (mid_right != 'a');

		  if (wall)
		  {
			 char above = lvl[int(y - 20) / 64][int(x + width) / 64];
			 if (above == 'a' && onGround)
			 {
				velocityY = -10; //to jump off the block
			 }
			 else
			 {
				velocityX = 0;
			 }
		  }
	   }*/
	   x += velocityX;
    }
    virtual void attack(float playerX, float playerY) {
/*	   if ((playerX - x) > 0)
		  direction = 1;
	   else direction = 2;*/
	   //dont need to set dir, just dropping from above.

	   if (!canShoot || !aggro)
		  return;

	   if (grenadeTimer.getElapsedTime().asSeconds() < 2)
		  return;

	   grenadeTimer.restart();
	   //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	   double dx = playerX   - (x + width / 2);
	   double dy = (playerY) - (y + height / 2);


	
	   double rad = atan2(-dy, dx);
	   double degree = rad * (180.f / 3.1415927f);


	   float velX =  4 * cos(rad);
	   float velY = 20 * sin(rad);

		
	   //only velY small at that

	   for (int i = 0; i < grenadeCount; i++)
	   {
		  if (grenades[i] == nullptr)
			 continue;

		  if (!grenades[i]->getActive() && grenades[i]->getThrown())
		  {
			 delete grenades[i];
			 grenades[i] = nullptr;
		  }
	   }//to amke it inf

	   for (int i = 0; i < grenadeCount; i++)
	   {
		  if (grenades[i] == nullptr || grenades[i]->getThrown())
		  {
			 grenades[i] = new Grenade(x, y, direction, 0);
		  }

		  grenades[i]->throwGrenade(x + width / 2.f, y + height / 2.f, degree);
		  return;
	   }


    }
    virtual void update(float playerX, float playerY, char** lvl, int cell_size) {
	   float distance = playerX - x;
	   distance = (distance < 0) ? -distance : distance;

	   if (distance > aggroDist)
	   {
		  aggro = false;
	   }
	   else
		  aggro = true;

	   float dist = playerX - x;
	   if (dist == 0) return;

	   float absDist = (dist < 0) ? -dist : dist;

	   canShoot = absDist <= shootDist;
/*
	   if (playerX >x )
		  direction = 1;
	   else if(playerX<x)direction = 2;*/

	   //just dont call gravity; tara doesnt go up or down
	 //  gravity(lvl, cell_size);
	   move(playerX, playerY, lvl);
	   attack(playerX, playerY);



	   bool moving;
	   if (velocityX > -1.f && velocityX < 1.f)
		  moving = false;
	   else moving = true;


	   if (moving)
	   {
		  frameSpeed++;
		  if (frameSpeed >= framesPerLoop)
		  {
			 frameSpeed = 0;
			 currentFrame++;
			 if (currentFrame >= frameCount)
				currentFrame = 0;
		  }

		  if (direction == 2)
		  {

			 VeSprite.setTexture(leftTex);
			 VeSprite.setTextureRect(IntRect(xCoordsLeft[currentFrame], yCoordsLeft[currentFrame], widthsLeft[currentFrame], heightsRight[currentFrame]));
		  }
		  else
		  {
			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(IntRect(xCoordsRight[currentFrame], yCoordsRight[currentFrame], widthRight[currentFrame], heightsLeft[currentFrame]));
		  }

	   }
	   else
	   {
		  if (direction == 2)
		  {

			 VeSprite.setTexture(leftTex);
			 VeSprite.setTextureRect(IntRect(xCoordsLeft[2], yCoordsLeft[2], widthsLeft[2], heightsRight[2]));
		  }
		  else
		  {
			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(IntRect(xCoordsRight[2], yCoordsRight[2], widthRight[2], heightsLeft[currentFrame]));
		  }
	   }
	   //animation block




	   //update grenades
	   if (grenades == nullptr)return;
	   for (int i = 0; i < grenadeCount; i++)
	   {
		  if (grenades[i] == nullptr || !grenades[i]->getActive()) continue;

		  grenades[i]->update();

	   }

    }
    void gravity(char** lvl, int cell_size)override {
	   //no gravity it flyyyy
    }
    void draw(RenderWindow& window, int offset) override
    {
	   VeSprite.setPosition(x - offset, y);
	   window.draw(VeSprite);

	   for (int i = 0; i < grenadeCount; i++)
	   {
		  if (grenades[i] == nullptr)
			 continue;

		  if (grenades[i]->getActive() && grenades[i]->getThrown())
			 grenades[i]->draw(window, offset);
	   }
    }

    Grenade* getGrenades(int i)override
    {
	   if (grenades == nullptr)
		  return nullptr;
	   return grenades[i];
    }
    virtual int getGrenadeCount()override
    {
	   return grenadeCount;
    }
    float getWidth() override { return width; }
    float getHeight() override { return height; }
};
    
    



class bradley :public enemyVehicles
{
public:
    bradley(float xx,float yy) :enemyVehicles("Bradley", xx, yy)
    {

    }
};
class enemySub :public enemyVehicles
{
public:
    enemySub(float xx,float yy) :enemyVehicles("EnemySub",xx,yy)
    {

    }
};

class MetalSlugVe : public playerVehicles
{
public:
    MetalSlugVe(float xx,float yy) :playerVehicles("MetalSlug",xx,yy)
    {

    }
};
class slugFlyer : public playerVehicles
{
public:
    slugFlyer(float xx,float yy) :playerVehicles("SlugFlyer",xx,yy)
    {

    }
};
class slugMariner : public playerVehicles
{
public:
    slugMariner(float xx,float yy) :playerVehicles("SlugMariner",xx,yy)
    {

    }
};
class amphibiousSlug : public playerVehicles
{
public:
    amphibiousSlug(float xx,float yy) :playerVehicles("AmphibiousSlug",xx,yy)
    {

    }
};
