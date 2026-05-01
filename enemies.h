#pragma once
#include "metalSlug.h"

/*void strCpy(const char* name, char arr[])
{
	int i = 0;
	while (name[i] != '\0')
	{
		arr[i] = name[i];
		i++;
	}
	arr[i] = '\0';
}

int calcLength(const char* str)
{
	int i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return i;
}

bool strCmp(const char* str1, const char* str2)
{
	int l1 = calcLength(str1);
	int l2 = calcLength(str2);
	if (l1 != l2) return false;
	int i = 0;
	while (i < l1)
	{
		if (str1[i] != str2[i]) return false;
		i++;
	}
	return true;
}*/

class enemies
{
protected:
	float x;
	float y;
	float hp;
	int batchSize;
	int pistolFireRate;
	float speed;
	int ammoCount;
	int rocketCount;
	bool hasShield;
	bool hasBazooka;
	bool hasGernade;
	int gernadeCount;
	float velocityX;
	float velocityY;
	int height, width;
	bool onGround;
public:
	enemies(float xx = 0, float yy = 0, float h = 0, int batch = 0, int pf = 0, int sped = 0, int ac = 0, int rc = 0, bool hasSh = false, bool hasBa = false, bool hasGe = false, int gernadeC = 0) :
		x(xx), y(yy), hp(h), batchSize(batch), pistolFireRate(pf), speed(sped), ammoCount(ac), rocketCount(rc), hasShield(hasSh),
		hasBazooka(hasBa), hasGernade(hasGe), gernadeCount(gernadeC),velocityX(0),height(128),width(64),velocityY(0),onGround(1)
	{
	}

	virtual void gravity(char** lvl, int cell_size) {}
	virtual void takeDamage(char direction[], int damage) {}
	virtual void die() {}
	virtual void move(float playerX,float playerY, char** lvl) = 0;
	virtual void attack(float playerX, float playerY) = 0;
	virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl,int offset) = 0;
};

class infantry : public enemies
{
protected:
	char type[20];
public:
	infantry(float xx, float yy, int hp, int batch, int speed, int ac, int rc, bool hasSh, bool hasBa, bool hasGe, int gc)
		: enemies(xx, yy, hp, batch, 0, speed, ac, rc, hasSh, hasBa, hasGe, gc) { }
};

class RebelSoldier : public infantry
{

private:
    bool canShoot = 0;
    Pistol* pistol;
    Texture spriteSheet;
    IntRect rebelSoldier;
    Sprite rebelSoldierSprite;
    int frameCoords[12] = {2,39,79,125,168,209,247,285,326,369,409,448};
    int frameWidths[12] = {35,39,45,43,41,36,36,39,41,39,40,38};
    int frameCount = 12;
    int direction = 0;
public:
	RebelSoldier(float xx = 0, float yy = 0) :
		infantry(xx, yy, 2, rand() % 3 + 2, 5, 10, 0, false, false, false, 0),canShoot(0)
	{

	    rebelSoldierSprite.setTexture(spriteSheet);
	    rebelSoldier.top = 42;
	    rebelSoldier.left = 4;
	    rebelSoldier.width = 482;
	    rebelSoldier.height = 40;
	    rebelSoldierSprite.setTextureRect(rebelSoldier);


	    rebelSoldierSprite.setScale(1.5f,1.5f);

	    frameCount = 12;
	    //4 ,42
	    //482,40
	    //12
	    spriteSheet.loadFromFile("Sprites\\Enemies\\Rebel Soldier.png");
		strCpy("RebelSoldier", type);
		pistol = new Pistol();
	}
	void move(float playerX,float playerY,char** lvl) override {

	    if (playerX - x)
		   direction = 1;
	    else direction = 2;


	    float dist = playerX - x;

	   float absDist= (dist) ? -(dist) : (dist);

	   
	   if (canShoot=absDist < 1600 / 3)
		  return; //shoot only dont move closer (in range)
	
	   int multiplier = 1;
	   if (dist < 0)
		  multiplier = -1;

	   velocityX = speed * multiplier;

	   
	   char top_right = lvl[int(x+width+velocityX)/64][int(y)/64];
	   char top_left = lvl[int(x + velocityX) / 64][int(y) / 64];
	   char mid_right = lvl[int(x + width + velocityX) / 64][int(y + height / 2) / 64];
	   char mid_left = lvl[int(x + velocityX) / 64][int(y + height / 2) / 64];
	   char bottom_right = lvl[int(x + width + velocityX) / 64][int(y + height) / 64];
	   char bottom_left = lvl[int(x + velocityX) / 64][int(y + height) / 64];


	   if (velocityX < 0)
	   {
		  if ((top_left == 'a') && (mid_left == 'a') && (bottom_left == 'a'))
		  {
			 velocityX = 0;
		  }
		  
	   }
	   else if (velocityX > 0)
	   {
		  if ((top_right == 'a') && (mid_right == 'a') && (bottom_right == 'a'))
		  {
			 velocityX = 0;
		  }
	   }
	
	   x += velocityX;



	}
	void attack(float playerX,float playerY) override {

	    if (playerX - x)
		   direction = 1;
	    else direction = 2;


	    if (!canShoot)
		   return;
	
		 //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	    double dx = (x+width/2) - playerX;
	    double dy = (y+height/4) - playerY;

	    //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45
	    
	    //flip sign of dy
	    double rad = atan2(-dy, dx);
	    double degree=rad*( 180.f / 3.1415927f);
	    if(dx>0)
	    {
		   if ((degree > 0 && degree < 45) || degree>360-45)
		   {
			  canShoot = true;

		   }
		   else canShoot = false;
	    }
	    else if (dx < 0)
	    {
		   if ((degree < 180 + 45 && degree>180 - 45))
		   {
			  canShoot = true;

		   }
		   else canShoot = false;


	    }

	    if (canShoot == false)
		   return;

	    
	    float velX = 40 * cos(rad);
	    float velY = 40 * sin(rad);

	    if (pistol->shoot())
	    {
		   pistol->spawnBullet(x, y, (playerX - x > 0), velX, velY, 0);


	    }

	    


	}
	void updateAndDraw(RenderWindow& window,float playerX,float playerY,char** lvl, int offset)
	{
	    move(playerX, playerY, lvl);
	    attack(playerX, playerY);


	    float absScaleLower = (rebelSoldierSprite.getScale().x < 0) ? -rebelSoldierSprite.getScale().x : rebelSoldierSprite.getScale().x;
	    float absScaleUpper = (rebelSoldierSprite.getScale().x < 0) ? -rebelSoldierSprite.getScale().x : rebelSoldierSprite.getScale().x;


	    int frameOffset = 0;
	    if (direction==2)
	    {
		   //if towards left, mirror across y axis 
		 //  frameOffset = lowerFrameWidth;
		   rebelSoldierSprite.setScale(-absScaleLower, rebelSoldierSprite.getScale().y);
		   
	    }
	    else if (direction==1)
	    {

		   rebelSoldierSprite.setScale(absScaleLower, rebelSoldierSprite.getScale().y);
	


	    }



	    static int count = 0;


	    int controlSpeed = 6;
	    int multiplier = (count / controlSpeed) % frameCount;

	    bool moving = 1;
	    if (velocityX < 0.5 && velocityX>0.5)
	    {
		   moving = 0;
	    }
	    if(moving)
	    rebelSoldierSprite.setTextureRect(IntRect(frameCoords[multiplier] + frameOffset, rebelSoldier.top, frameWidths[multiplier], rebelSoldier.height));

	    if (moving)
		   count++;
	    if (count >= 12 * 5)
		   count = 0;

	    if (!moving)
	    {
		   rebelSoldierSprite.setTextureRect(IntRect(49, 297, 49, 40));
	    }


	    width = frameWidths[multiplier]*rebelSoldierSprite.getScale().x;
	    height = rebelSoldier.height * rebelSoldierSprite.getScale().y;

	    //49,297
	    rebelSoldierSprite.setPosition(x - offset, y);
	    window.draw(rebelSoldierSprite);
	    
	}

	void gravity(char** lvl, int cell_size)override
	{
		    float offset_y = y;
		    offset_y += velocityY;
		    // int Pheight = getHeight();
		    // int Pwidth = getWidth();

		    int bottomRow = (int)(offset_y + height) / cell_size;
		    int midCol = (int)(x + width / 2) / cell_size;
		    int leftCol = (int)(x) / cell_size;
		    int rightCol = (int)(x + width) / cell_size;

		    if (bottomRow >= height) bottomRow = height - 1;
		    if (bottomRow < 0)       bottomRow = 0;
		    if (leftCol >= width)   leftCol = width - 1;
		    if (leftCol < 0)        leftCol = 0;
		    if (rightCol >= width)   rightCol = width - 1;
		    if (rightCol < 0)        rightCol = 0;

		    char bottom_mid_down = lvl[bottomRow][midCol];
		    char bottom_left_down = lvl[bottomRow][leftCol];
		    char bottom_right_down = lvl[bottomRow][rightCol];

		    int top_mid_row = (int)(offset_y / cell_size);
		    int top_mid_col = (int)(x + width / 2) / cell_size;

		    if (top_mid_row < 0) top_mid_row = 0;
		    if (top_mid_row >= height)  top_mid_row = height - 1;

		    char top_mid = lvl[top_mid_row][top_mid_col];
		    if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
		    {
			   onGround = true;
			   int block = ((int)(offset_y + height) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
			   float targetblock = block - height;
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
			   y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
			   velocityY = 0;  // stop it from goin up
		    }

		    if (!onGround)
		    {
			   velocityY += 0.5;
			   if (velocityY > 9.8) velocityY = 9.8;
		    }
		    else
		    {
			   velocityY = 0;
		    }
	}
	
	 void takeDamage(char direction[], int damage)override {}
	 void die() override{}


};

class ShieldedSoldier : public infantry
{
public:
	ShieldedSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 5, rand() % 2 + 1, 5, 10, 0, true, false, false, 0)
	{
		strCpy("ShieldedSoldier", type);
	}
	void move(float playerX, float playerY, char** lvl) override {}
	void attack(float playerX, float playerY) override {}
	void takeDamage(char direction[], int damage) override
	{
		if (strCmp(direction, "front"))
		{
			//do nothing as it is blocked by shield (cant be damaged from front)
		}
		else
		{
			hp -= damage;
		}
	}
	void die() override {}
	void gravity(char** lvl, int cell_size)override {}
	virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {}
};

class BazookaSoldier : public infantry
{
public:
	BazookaSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 2, rand() % 2 + 1, 2, 0, 5, false, true, false, 0)
	{
		strCpy("BazookaSoldier", type);
	}
	void move(float playerX, float playerY, char** lvl) override {}
	void attack(float playerX, float playerY) override {}
	 void takeDamage(char direction[], int damage) {}
	 void die() {}
	 virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {}

	void gravity(char** lvl, int cell_size)override {}
};

class GrenadeSoldier : public infantry
{
public:
	GrenadeSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 2, rand() % 2 + 1, 3, 0, 0, false, false, true, 5)
	{
		strCpy("GrenadeSoldier", type);
	}
	void move(float playerX, float playerY, char** lvl) override {}
	void attack(float playerX, float playerY) override {}
	void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {};
};

class Paratrooper
{
private:
	infantry* carriedEnemy;
	float x;
	float y;
	float descentSpeed;
	bool hasLanded;

public:
	Paratrooper(float xx, float yy) : x(xx), y(yy), descentSpeed(2.5f), hasLanded(false), carriedEnemy(nullptr)
	{
		int carried = rand() % 4;
		if (carried == 0)
			carriedEnemy = new RebelSoldier(x, y);
		else if (carried == 1)
			carriedEnemy = new ShieldedSoldier(x, y);
		else if (carried == 2)
			carriedEnemy = new BazookaSoldier(x, y);
		else if (carried == 3)
			carriedEnemy = new  GrenadeSoldier(x, y);
	}

	void descend()
	{
		if (!hasLanded)
		{
			y += descentSpeed;
		}
	}

	void landed()
	{
		hasLanded = true;
	}

	bool isLanded()// call this function when the paratrooper has landed and hit the ground
	{
		return hasLanded;
	}

	infantry* getEnemy()
	{
		return carriedEnemy;
	}
	void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {}
	void gravity(char** lvl, int cell_size) {}
};

class undead : public enemies
{
protected:
	char type[20];
public:
	undead(float xx = 0, float yy = 0, int hp = 0, int batch = 0, int speed = 0)
		: enemies(xx, yy, hp, batch, 0, speed, 0, 0, false, false, false, 0) { }

	void gravity(char** lvl, int cell_size)override {}
};

class MummyWarrior : public undead
{
private:
	bool isDead;
	float resurrectionTimer;

public:
	MummyWarrior(float xx = 0, float yy = 0) : undead(xx, yy, 5, 1, 2), resurrectionTimer(0.0f), isDead(false) 
	{
		strCpy("MummyWarrior", type);
	}

	void move(float playerX, float playerY, char** lvl) override;
	void attack(float playerX, float playerY) override;
	void takeDamage(char direction[], int damage) override;
	void die() override;
	void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {}
	void gravity(char** lvl, int cell_size)override {}
};

class Zombie : public undead
{
public:
	Zombie(float xx = 0, float yy = 0) : undead(xx, yy, 5, rand() % 3 + 3, 2)  
	{ 
		strCpy("Zombie", type); 
	}
	void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl, int offset) {}
	void move(float playerX, float playerY, char** lvl) override;
	void attack(float playerX, float playerY) override;
	void gravity(char** lvl, int cell_size)override {}
};