#pragma once
#include "metalSlug.h"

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
	bool alive;
	int direction = 1;
	char typeE[20];
	bool aggro = false;
	float aggroDist = 1200;
	
public:
	enemies(float xx = 0, float yy = 0, float h = 0, int batch = 0, int pf = 0, int sped = 0, int ac = 0, int rc = 0, bool hasSh = false, bool hasBa = false, bool hasGe = false, int gernadeC = 0,const char* type="N/A") :
		x(xx), y(yy), hp(h), batchSize(batch), pistolFireRate(pf), speed(sped), ammoCount(ac), rocketCount(rc), hasShield(hasSh), alive(true),
		hasBazooka(hasBa), hasGernade(hasGe), gernadeCount(gernadeC),velocityX(0),height(128),width(64),velocityY(0),onGround(1)
	{
	    strCpy(type, typeE);
	    

	}
	virtual char getStatusEffect()
	{
	    return 'N';
	}
	virtual bool isLanded()// call this function when the paratrooper has landed and hit the ground
	{
	    return 0;
	}

	virtual enemies* getEnemy()
	{
	    return nullptr;
	}
	virtual void setX(float xx)
	{
	    x = xx;
	}
	virtual void setY(float yy)
	{
	    y = yy;
	}
	virtual void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth)
	{
		float offset_y = y;
		offset_y += velocityY;
		// int Pheight = getHeight();
		// int Pwidth = getWidth();

		int bottomRow = (int)(offset_y + height) / cell_size;
		int midCol = (int)(x + width / 2) / cell_size;
		int leftCol = (int)(x) / cell_size;
		int rightCol = (int)(x + width) / cell_size;

		if (bottomRow >= lvlHeight) bottomRow = lvlHeight - 1;
		if (bottomRow < 0)       bottomRow = 0;
		if (leftCol >= lvlWidth)   leftCol = lvlWidth - 1;
		if (leftCol < 0)        leftCol = 0;
		if (rightCol >= lvlWidth)   rightCol = lvlWidth - 1;
		if (rightCol < 0)        rightCol = 0;

		char bottom_mid_down = lvl[bottomRow][midCol];
		char bottom_left_down = lvl[bottomRow][leftCol];
		char bottom_right_down = lvl[bottomRow][rightCol];

		int top_mid_row = (int)(offset_y / cell_size);
		int top_mid_col = (int)(x + width / 2) / cell_size;

		if (top_mid_row < 0) top_mid_row = 0;
		if (top_mid_row >= lvlHeight)  top_mid_row = lvlHeight - 1;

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
	virtual void takeDamage(int damage, bool fromFront=false) 
	{
		hp -= damage;
		if (hp <= 0) alive = false;
	}
	virtual void die() {}
	virtual void move(float playerX,float playerY, char** lvl) = 0;
	virtual void attack(float playerX, float playerY) = 0;
	//virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl,int offset){}
	virtual void update(float x, float y, char** lvl, int cell_size) {}
	virtual void draw(RenderWindow& window, int offset) {}
	bool isAlive()
	{
		return alive;
	}
	float getX() { return x; }
	float getY() { return y; }
	virtual float getWidth() { return 0; }
	virtual float getHeight() { return 0; }
	virtual char* getType()
	{
	    return typeE;
	}
	virtual int getDirection()
	{
	    return direction;
	}
	int getBatchSize();
	virtual fireArms* getWeapon() { return nullptr; }
	virtual Grenade* getGrenades(int i) {
	    return nullptr;
	}
	virtual int getGrenadeCount()
	{
	    return 0;
	}
	virtual ~enemies()
	{

	}


	virtual bool isUndead(){
	    return 0;
	}
	virtual int getCarriedNumber()
	{
	    return 0;
	}
};

int enemies::getBatchSize()
{
	return batchSize;
}
class infantry : public enemies
{
protected:
    bool canShoot = 0;
    int shootDist;
public:
	infantry(float xx, float yy, int hp, int batch, int speed, int ac, int rc, bool hasSh, bool hasBa, bool hasGe, int gc,const char* type)
		: enemies(xx, yy, hp, batch, 0, speed, ac, rc, hasSh, hasBa, hasGe, gc,type) {
	    shootDist = (rand() % 5 + 5) *64;
	}

};

class RebelSoldier : public infantry
{

private:
    Pistol* pistol;
    Texture spriteSheetRight;
	Texture spriteSheetLeft;

    IntRect rebelSoldier;
    Sprite rebelSoldierSprite;
	int pixelCoordsX[12] = {0, 38, 78, 119, 162, 203,240, 279, 319, 365, 410, 450};
	int frameWidths[12] = {35,37,38,40,38,34,36,37,43,42,37,34};
	int frameWidthsLeft[12] = { 34,37,42,43,37,36,34,38,40,38,37,35 };
	int pixelCoordsXLeft[12] = { 0, 37, 77, 122, 168, 208, 247, 284, 325, 365, 406, 446 };
    int frameCount = 12;
	int frameHeight = 37;
  
	int currentFrame = 0;
	int frameSpeed = 0;
	int framesPerLoop = 8;
public:
    virtual ~RebelSoldier()
    {
	   if (pistol == nullptr)
		  return;
	   delete pistol;
    }
	RebelSoldier(float xx = 0, float yy = 0) :
		infantry(xx, yy, 2, rand() % 3 + 2, 5, 10, 0, false, false, false, 0, "RebelSoldier")
	{
		spriteSheetRight.loadFromFile("Sprites\\Enemies\\rebelSoldierRight.png");
		spriteSheetLeft.loadFromFile("Sprites\\Enemies\\rebelSoldierLeft.png");	
		rebelSoldierSprite.setTexture(spriteSheetRight);
	/*	rebelSoldier.top = 42; 
		rebelSoldier.left = 0;
		rebelSoldier.height = 40;*/
		rebelSoldierSprite.setTextureRect(IntRect(0,0,38,37));
		rebelSoldierSprite.setScale(2.f, 2.f);

		pistol = new Pistol(1);
		currentFrame = 4;
		
	}

	float getWidth() override { return 34; }
	float getHeight() override { return 37; }

	void move(float playerX,float playerY,char** lvl) override 
	{
		if (playerX > x) direction = 1;
		else direction = 2;

		if (!aggro)
		    return;

		float dist = playerX - x;
		if (dist == 0) return;

		float absDist = (dist < 0) ? -dist : dist;
	  
	   canShoot = absDist <= shootDist;

	   if (canShoot) {
		   velocityX = 0;
		   return;
	   }

	   int multiplier = (dist < 0) ? -1 : 1;

	   velocityX = speed * multiplier;

	   char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	   char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	   char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	   char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	   char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	   char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	   if (velocityX < 0)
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
	   }
	   x += velocityX;	
	}
	void attack(float playerX,float playerY) override 
	{
	
	    if (( playerX - x) > 0)
		   direction = 1;
	    else direction = 2;


	    if (!canShoot || !aggro)
		   return;

	    //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	    double dx = playerX - (x + width / 2);
	    double dy = (playerY ) - (y+height/2);
	    //playerY is actually playerY+height/2
	    //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45

	    //flip sign of dy
	    double rad = atan2(dy, dx);
	    double degree = rad * (180.f / 3.1415927f);
	    if (direction==1)
	    {
		   if ((degree > -45 && degree < 45))
		   {
			  canShoot = true;
			  direction = 1;
		   }
		   else canShoot = false;
	    }
	    else if (direction==2)
	    {
		   if ((degree > 180 - 45 || degree < -180 + 45))
		   {
			  canShoot = true;
			  direction = 2;
		   }
		   else canShoot = false;
	    }

	    if (canShoot == false)
		   return;

	    //cout << "dx=" << dx << " dy=" << dy << " degree=" << degree << " canShoot=" << canShoot << endl;
	    float velX = 40 * cos(rad);
	    float velY = 40 * sin(rad);

	
	   
	    if (pistol->shoot())
	    {
		   pistol->spawnBullet(x+width/2, y+height/2, ((playerX - x > 0) ? 1 : 2), velX, velY, 0);
		
	    }


	}
	
	void update(float playerX, float playerY, char** lvl, int cell_size) override
	{
	    float distance = playerX - x;
	    distance=(distance < 0) ? -distance : distance;

	    if (distance > aggroDist)
	    {
		   aggro = false;
	    }
	    else
		   aggro = true;


		gravity(lvl, cell_size, 14, 110);
		move(playerX, playerY, lvl);
		attack(playerX, playerY);
		if (playerX > x) direction = 1;
		else direction = 2;

		bool moving;
		if (velocityX > -0.5f && velocityX < 0.5f)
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
		}
		else
		{
			currentFrame = 0;
		}

		if (direction == 1)
		{
			rebelSoldierSprite.setTexture(spriteSheetRight);
			rebelSoldierSprite.setTextureRect(IntRect(pixelCoordsX[currentFrame], 0,frameWidths[currentFrame], frameHeight));
		}
		else
		{
			rebelSoldierSprite.setTexture(spriteSheetLeft);
			rebelSoldierSprite.setTextureRect(IntRect(pixelCoordsXLeft[currentFrame], 0,frameWidthsLeft[currentFrame], frameHeight));
		}

		rebelSoldierSprite.setScale(2.5f, 2.5f);
		width = frameWidths[currentFrame] * rebelSoldierSprite.getScale().x;
		height = frameHeight * rebelSoldierSprite.getScale().y;

		if (pistol->bulletCount <= 0) return;
		for (int i = 0; i < 25; i++)
		{
		    if (pistol->bullets[i] == nullptr || !(pistol->bullets[i]->getActive())) continue;
		
			pistol->bullets[i]->update();
			
		}

	}
	
	void draw(RenderWindow& window, int offset) override
	{
		rebelSoldierSprite.setPosition(x - offset, y);


		window.draw(rebelSoldierSprite);

		if (pistol->bulletCount <= 0) return;
		for (int i = 0; i < pistol->getAmmo(); i++)
		{
			if (pistol->bullets[i] == nullptr || !pistol->bullets[i]->getActive()) continue;
			pistol->bullets[i]->draw(window, offset);
		}
	}

	//void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth)override
	//{
	//	    float offset_y = y;
	//	    offset_y += velocityY;
	//	    // int Pheight = getHeight();
	//	    // int Pwidth = getWidth();

	//	    int bottomRow = (int)(offset_y + height) / cell_size;
	//	    int midCol = (int)(x + width / 2) / cell_size;
	//	    int leftCol = (int)(x) / cell_size;
	//	    int rightCol = (int)(x + width) / cell_size;

	//	    if (bottomRow >= lvlHeight) bottomRow = lvlHeight - 1;
	//	    if (bottomRow < 0)       bottomRow = 0;
	//	    if (leftCol >= lvlWidth)   leftCol = lvlWidth - 1;
	//	    if (leftCol < 0)        leftCol = 0;
	//	    if (rightCol >= lvlWidth)   rightCol = lvlWidth - 1;
	//	    if (rightCol < 0)        rightCol = 0;

	//	    char bottom_mid_down = lvl[bottomRow][midCol];
	//	    char bottom_left_down = lvl[bottomRow][leftCol];
	//	    char bottom_right_down = lvl[bottomRow][rightCol];

	//	    int top_mid_row = (int)(offset_y / cell_size);
	//	    int top_mid_col = (int)(x + width / 2) / cell_size;

	//	    if (top_mid_row < 0) top_mid_row = 0;
	//	    if (top_mid_row >= lvlHeight)  top_mid_row = lvlHeight - 1;

	//	    char top_mid = lvl[top_mid_row][top_mid_col];
	//	    if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
	//	    {
	//		   onGround = true;
	//		   int block = ((int)(offset_y + height) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
	//		   float targetblock = block - height;
	//		   y += (targetblock - y) * 0.2;
	//		   velocityY = 0;
	//	    }
	//	    else
	//	    {
	//		   onGround = false;
	//		   y = offset_y;
	//	    }


	//	    if (top_mid == 'd' || top_mid == 'g')
	//	    {
	//		   int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
	//		   y = blockBottom;
	//		   velocityY = 0;
	//	    }

	//	    int rowblockabove = offset_y / cell_size; // row index of the block above the player
	//	    if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	//	    {
	//		   int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
	//		   y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
	//		   velocityY = 0;  // stop it from goin up
	//	    }

	//	    if (!onGround)
	//	    {
	//		   velocityY += 0.5;
	//		   if (velocityY > 9.8) velocityY = 9.8;
	//	    }
	//	    else
	//	    {
	//		   velocityY = 0;
	//	    }
	//}
	void die() override{}

	fireArms* getWeapon() override { return pistol; }
};

class ShieldedSoldier : public infantry
{
private:
    Texture shieldSoldier;
    Sprite shieldedSprite;
    int xCoords[12] = { 3,35,66,99,133,167,202,235,267,298,329,359 };
    int frameWidths[12] = { 29,28,30,31,31,32,30,29,28,28,27,27 };
    IntRect stillRect{ 3,5,32,38 };
    IntRect shootRect{ 101,305,31,38 };
    Texture spriteSheetRight;
    Texture shieldRight;
    int xCoordsRight[12] = { 0,30,59,91,122,154,187,222,255,289,322,354 };
    int frameWidthsRight[12] = { 28,28,29,29,29,30,31,30,33,31,29,29 };
    int frameHeight = 40;
    Clock shootTracker;
    Time time;
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;
    int frameCount = 12;
    

    Pistol* pistol;

public:
    ~ShieldedSoldier()
    {
	   if (pistol == nullptr)
		  return;
	   delete pistol;
    }
	ShieldedSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 5, rand() % 2 + 1, 5, 10, 0, true, false, false, 0,"ShieldedSoldier")
	{
		shieldSoldier.loadFromFile("Sprites/Enemies/Rebel Soldier (Shield).png");
		spriteSheetRight.loadFromFile("Sprites/Enemies/shieldSoldierRight.png");
		shieldRight.loadFromFile("Sprites/Enemies/shieldedSoldierShieldRight.png");
		shieldedSprite.setTexture(shieldSoldier);
		shieldedSprite.setTextureRect(stillRect);
		shieldedSprite.setScale(2.f, 2.f);
		pistol = new Pistol(1);
		currentFrame = 10;
		
	}
	void move(float playerX, float playerY, char** lvl) override {
	    if (playerX > x) direction = 1;
	    else direction = 2;
	    if (!aggro)
		   return;

	    float dist = playerX - x;
	    if (dist == 0) return;

	    float absDist = (dist < 0) ? -dist : dist;

	    canShoot = absDist < shootDist;

	    if (canShoot) {
		   velocityX = 0;
		   return;
	    }

	    int multiplier = (dist < 0) ? -1 : 1;

	    velocityX = speed * multiplier;

	    char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	    char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	    char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	    char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	    char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	    char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	    if (velocityX < 0)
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
	    }
	    x += velocityX;
	}
	void attack(float playerX, float playerY) override {
	    if (playerX - x > 0)
		   direction = 1;
	    else direction = 2;


	    if (!canShoot || !aggro)
		   return;

	    //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	    double dx = playerX - (x + width / 2);
	    double dy = playerY - (y + height / 2);
	    //playerY is actually playerY+height/2
	    //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45

	    //flip sign of dy
	    double rad = atan2(dy, dx);
	    double degree = rad * (180.f / 3.1415927f);
	    if (dx > 0)
	    {
		   if ((degree > -45 && degree < 45))
		   {
			  canShoot = true;
			  direction = 1;
		   }
		   else canShoot = false;
	    }
	    else if (dx < 0)
	    {
		   if ((degree > 180 - 45 || degree < -180 + 45))
		   {
			  canShoot = true;
			  direction = 2;
		   }
		   else canShoot = false;
	    }

	    if (canShoot == false)
		   return;

	    float velX = 40 * cos(rad);
	    float velY = 40 * sin(rad);

	    if (pistol->shoot())
	    {
		   pistol->spawnBullet(x + width / 2, y + height / 2, ((playerX - x > 0) ? 1 : 2), velX, velY, 0);
	    }
	}

	void die() override {}
	//void gravity(char** lvl, int cell_size)override {
	//    float offset_y = y;
	//    offset_y += velocityY;
	//    // int Pheight = getHeight();
	//    // int Pwidth = getWidth();

	//    int bottomRow = (int)(offset_y + height) / cell_size;
	//    int midCol = (int)(x + width / 2) / cell_size;
	//    int leftCol = (int)(x) / cell_size;
	//    int rightCol = (int)(x + width) / cell_size;

	//    if (bottomRow >= height) bottomRow = height - 1;
	//    if (bottomRow < 0)       bottomRow = 0;
	//    if (leftCol >= width)   leftCol = width - 1;
	//    if (leftCol < 0)        leftCol = 0;
	//    if (rightCol >= width)   rightCol = width - 1;
	//    if (rightCol < 0)        rightCol = 0;

	//    char bottom_mid_down = lvl[bottomRow][midCol];
	//    char bottom_left_down = lvl[bottomRow][leftCol];
	//    char bottom_right_down = lvl[bottomRow][rightCol];

	//    int top_mid_row = (int)(offset_y / cell_size);
	//    int top_mid_col = (int)(x + width / 2) / cell_size;

	//    if (top_mid_row < 0) top_mid_row = 0;
	//    if (top_mid_row >= height)  top_mid_row = height - 1;

	//    char top_mid = lvl[top_mid_row][top_mid_col];
	//    if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
	//    {
	//	   onGround = true;
	//	   int block = ((int)(offset_y + height) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
	//	   float targetblock = block - height;
	//	   y += (targetblock - y) * 0.2;
	//	   velocityY = 0;
	//    }
	//    else
	//    {
	//	   onGround = false;
	//	   y = offset_y;
	//    }


	//    if (top_mid == 'd' || top_mid == 'g')
	//    {
	//	   int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
	//	   y = blockBottom;
	//	   velocityY = 0;
	//    }

	//    int rowblockabove = offset_y / cell_size; // row index of the block above the player
	//    if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	//    {
	//	   int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
	//	   y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
	//	   velocityY = 0;  // stop it from goin up
	//    }

	//    if (!onGround)
	//    {
	//	   velocityY += 0.5;
	//	   if (velocityY > 9.8) velocityY = 9.8;
	//    }
	//    else
	//    {
	//	   velocityY = 0;
	//    }
	//}
	void draw(RenderWindow& window, int offset) override
	{
	    shieldedSprite.setPosition(x - offset, y);
	    window.draw(shieldedSprite);

	    if (pistol->bulletCount <= 0) return;
	    for (int i = 0; i < 25; i++)
	    {
		   if (pistol->bullets[i] == nullptr || !pistol->bullets[i]->getActive()) continue;
		   pistol->bullets[i]->draw(window, offset);
	    }
	}
	void update(float playerX, float playerY, char** lvl, int cell_size) override
	{

	    float distance = playerX - x;
	    distance = (distance < 0) ? -distance : distance;

	    if (distance > aggroDist)
	    {
		   aggro = false;
	    }
	    else
		   aggro = true;

	    gravity(lvl, 64, 14, 110);
	    move(playerX, playerY, lvl);
	    attack(playerX, playerY);
	    if (playerX > x) direction = 1;
	    else direction = 2;


	    //still

	
	
	    shieldedSprite.setTexture(shieldSoldier);
		   shieldedSprite.setTextureRect(stillRect);
	   






	    //shoot

	    static bool first = 1;
	    if (canShoot)
	    {
		   shootTracker.restart();
	    }

	    if (shootTracker.getElapsedTime().asSeconds() < 1)
	    {
		   if(direction==2)
		   {
			  shieldedSprite.setTexture(shieldSoldier);
			  shieldedSprite.setTextureRect(shootRect);
		   }
		   else
		   {
			  shieldedSprite.setTexture(shieldRight);
			  shieldedSprite.setTextureRect(IntRect(0, 0, 31, 38));
		   }
	    }
	    //walk
	    bool moving;
	    if (velocityX > -0.5f && velocityX < 0.5f)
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

			  shieldedSprite.setTexture(shieldSoldier);
			  shieldedSprite.setTextureRect(IntRect(xCoords[currentFrame], 47, frameWidths[currentFrame], frameHeight));
		   }
		   else
		   {
			  shieldedSprite.setTexture(spriteSheetRight);
			  shieldedSprite.setTextureRect(IntRect(xCoordsRight[currentFrame], 0, frameWidthsRight[currentFrame], frameHeight));
		   }

	    }






	    shieldedSprite.setScale(2.5f, 2.5f);
	    width = frameWidths[currentFrame] * shieldedSprite.getScale().x;
	    height = frameHeight * shieldedSprite.getScale().y;




	

	    if (pistol->bulletCount <= 0) return;
	    for (int i = 0; i < 25; i++)
	    {
		   if (pistol->bullets[i] == nullptr || !pistol->bullets[i]->getActive()) continue;
		   pistol->bullets[i]->update();
	    }

	}

	float getWidth() override { return width; }
	float getHeight() override { return height; }
	fireArms* getWeapon() override { return pistol; }
};

class BazookaSoldier : public infantry
{
private:
    fireArms* Bazooka;
    Texture rightTex;
    Texture leftTex;
    Sprite soldierSprite;
    int xCoordsLeft[11] = { 0,44,88,131,175,218,262,306,346,387,425 };
    int frameWidthsLeft[11] = { 41,41,40,41,40,41,41,38,38,36,38 };

    int xCoordsRight[11] = { 0,40,79,118,159,204,247,291,335,378,422 };
    int frameWidthsRight[11] = { 38,37,37,40,42,41,41,41,40,41,41 };
    int frameHeight = 42;
    Clock shootTracker;
    Time time;
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;
    int frameCount = 11;
public:
    virtual ~BazookaSoldier()
    {
	   if (Bazooka == nullptr)
		  return;
	   delete Bazooka;
    }
    BazookaSoldier(float xx = 0, float yy = 0)
	   : infantry(xx, yy, 2, rand() % 2 + 1, 2, 0, 5, false, true, false, 0, "BazookaSoldier")
    {
	   rightTex.loadFromFile("Sprites/Enemies/bazookaSoldierRight.png");
	   leftTex.loadFromFile("Sprites/Enemies/bazookaSoldierLeft.png");

	   soldierSprite.setTexture(rightTex);
	   soldierSprite.setTextureRect(IntRect(0, 0, 38, 42));
	   soldierSprite.setScale(2.5f, 2.5f);
	   	   width = 38 * soldierSprite.getScale().x;
		height = 42 * soldierSprite.getScale().y;
	   Bazooka = new RocketLauncher(1);
	   currentFrame = 4;
    }
    void move(float playerX, float playerY, char** lvl) override {
	   if (playerX > x) direction = 1;
	   else direction = 2;

	   if (!aggro)
		  return;
	   float dist = playerX - x;
	   if (dist == 0) return;

	   float absDist = (dist < 0) ? -dist : dist;

	   canShoot = absDist < shootDist;

	   if (canShoot) {
		  velocityX = 0;
		  return;
	   }

	   int multiplier = (dist < 0) ? -1 : 1;

	   velocityX = speed * multiplier;

	   char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	   char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	   char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	   char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	   char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	   char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	   if (velocityX < 0)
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
	   }
	   x += velocityX;
    }
    void attack(float playerX, float playerY) override {
	   if (playerX - x > 0)
		  direction = 1;
	   else direction = 2;


	   if (!canShoot ||!aggro)
		  return;

	   //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	   double dx = (float)playerX - (x + width / 2.f);
	   double dy = (float)(playerY-32) - (y + height / 3.f);
	   //playerY is actually playerY+height/2
	   //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45


	   double velocityX = (direction == 1) ? 40.f : -40.f;
	   double timeTaken = dx / velocityX;
	   //t=d/s


	   double velocityY = (dy - 0.5*0.5 * timeTaken * timeTaken) / timeTaken;



	   //will work on this later.



	   double rad = atan2(velocityY, velocityX);

	   double degree = rad * (180.f / 3.1415927f);
	   if (dx > 0)
	   {
		  if ((degree > -70 && degree < 70))
		  {
			 canShoot = true;
			 direction = 1;
		  }
		  else canShoot = false;
	   }
	   else if (dx < 0)
	   {
		  if ((degree > 180 - 70 || degree < -180 + 70))
		  {
			 canShoot = true;
			 direction = 2;
		  }
		  else canShoot = false;
	   }

	   if (canShoot == false)
		  return;

	   float velX = 40 * cos(rad);
	   float velY = 40 * sin(rad);

	   

	   if (Bazooka->shoot())
	   {
		  Bazooka->spawnBullet(x + width / 2.f, y + height / 3.f, ((playerX - x > 0) ? 1 : 2), velX, velY, 0);
	   }
    }

    void die() override {}
    //void gravity(char** lvl, int cell_size)override {
	   //float offset_y = y;
	   //offset_y += velocityY;
	   //// int Pheight = getHeight();
	   //// int Pwidth = getWidth();

	   //int bottomRow = (int)(offset_y + height) / cell_size;
	   //int midCol = (int)(x + width / 2) / cell_size;
	   //int leftCol = (int)(x) / cell_size;
	   //int rightCol = (int)(x + width) / cell_size;

	   //if (bottomRow >= height) bottomRow = height - 1;
	   //if (bottomRow < 0)       bottomRow = 0;
	   //if (leftCol >= width)   leftCol = width - 1;
	   //if (leftCol < 0)        leftCol = 0;
	   //if (rightCol >= width)   rightCol = width - 1;
	   //if (rightCol < 0)        rightCol = 0;

	   //char bottom_mid_down = lvl[bottomRow][midCol];
	   //char bottom_left_down = lvl[bottomRow][leftCol];
	   //char bottom_right_down = lvl[bottomRow][rightCol];

	   //int top_mid_row = (int)(offset_y / cell_size);
	   //int top_mid_col = (int)(x + width / 2) / cell_size;

	   //if (top_mid_row < 0) top_mid_row = 0;
	   //if (top_mid_row >= height)  top_mid_row = height - 1;

	   //char top_mid = lvl[top_mid_row][top_mid_col];
	   //if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
	   //{
		  //onGround = true;
		  //int block = ((int)(offset_y + height) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
		  //float targetblock = block - height;
		  //y += (targetblock - y) * 0.2;
		  //velocityY = 0;
	   //}
	   //else
	   //{
		  //onGround = false;
		  //y = offset_y;
	   //}


	   //if (top_mid == 'd' || top_mid == 'g')
	   //{
		  //int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
		  //y = blockBottom;
		  //velocityY = 0;
	   //}

	   //int rowblockabove = offset_y / cell_size; // row index of the block above the player
	   //if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	   //{
		  //int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
		  //y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
		  //velocityY = 0;  // stop it from goin up
	   //}

	   //if (!onGround)
	   //{
		  //velocityY += 0.5;
		  //if (velocityY > 9.8) velocityY = 9.8;
	   //}
	   //else
	   //{
		  //velocityY = 0;
	   //}
    //}
    void draw(RenderWindow& window, int offset) override
    {
	   soldierSprite.setPosition(x - offset, y);
	   window.draw(soldierSprite);

	   if (Bazooka->bulletCount <= 0) return;
	   for (int i = 0; i < Bazooka->getAmmo(); i++)
	   {
		  if (Bazooka->bullets[i] == nullptr || !Bazooka->bullets[i]->getActive()) continue;
		  Bazooka->bullets[i]->draw(window, offset);
	   }
    }
    void update(float playerX, float playerY, char** lvl, int cell_size) override
    {
	   float distance = playerX - x;
	   distance = (distance < 0) ? -distance : distance;

	   if (distance > aggroDist)
	   {
		  aggro = false;
	   }
	   else
		  aggro = true;

	   gravity(lvl, cell_size, 14, 110);
	   move(playerX, playerY, lvl);
	   attack(playerX, playerY+32);
	   if (playerX > x) direction = 1;
	   else direction = 2;


	   //still



/*	    soldierSprite.setTexture(shieldSoldier);
	    soldierSprite.setTextureRect(stillRect);*/







	    //shoot

/*	    static bool first = 1;
	    if (canShoot)
	    {
		   shootTracker.restart();
	    }

	    if (shootTracker.getElapsedTime().asSeconds() < 1)
	    {
		   if (direction == 2)
		   {
			  soldierSprite.setTexture(leftTex);
			  soldierSprite.setTextureRect(shootRect);
		   }
		   else
		   {
			  soldierSprite.setTexture(shieldRight);
			  soldierSprite.setTextureRect(IntRect(0, 0, 31, 38));
		   }
	    }*/
	    //walk
	   bool moving;
	   if (velocityX > -0.5f && velocityX < 0.5f)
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

			 soldierSprite.setTexture(leftTex);
			 soldierSprite.setTextureRect(IntRect(xCoordsLeft[currentFrame], 1, frameWidthsLeft[currentFrame], frameHeight));
		  }
		  else
		  {
			 soldierSprite.setTexture(rightTex);
			 soldierSprite.setTextureRect(IntRect(xCoordsRight[currentFrame], 1, frameWidthsRight[currentFrame], frameHeight));
		  }

	   }













	   if (Bazooka->bulletCount <= 0) return;
	   for (int i = 0; i < Bazooka->getAmmo(); i++)
	   {
		  if (Bazooka->bullets[i] == nullptr || !Bazooka->bullets[i]->getActive()) continue;
		  Bazooka->bullets[i]->update();
	   }

    }

    fireArms* getWeapon() override { return Bazooka; }
    float getWidth() override { return width; }
    float getHeight() override { return height; }

};
class GrenadeSoldier : public infantry
{
protected:
    Grenade* grenades[5];
    int grenadeCount=5;
    int idx=0;
    Texture leftTex;
    Texture rightTex;
    int pixelCoordsX[12] = { 0, 38, 78, 119, 162, 203,240, 279, 319, 365, 410, 450 };
    int frameWidths[12] = { 35,37,38,40,38,34,36,37,43,42,37,34 };
    int frameWidthsLeft[12] = { 34,37,42,43,37,36,34,38,40,38,37,35 };
    int pixelCoordsXLeft[12] = { 0, 37, 77, 122, 168, 208, 247, 284, 325, 365, 406, 446 };
    Sprite soldierSprite;
    IntRect soldierRect;
    int frameCount = 12;
    int frameHeight = 37;
    Clock grenadeTimer;

    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;

public:
    virtual ~GrenadeSoldier()
    {
	   if (grenades == nullptr)
		  return;
	   for (int i = 0; i < grenadeCount; i++)
	   {
		  if (grenades[i] == nullptr)
			 continue;
		  delete grenades[i];
	   }
    }
    int getGrenadeCount()override
    {
	   return grenadeCount;
    }
	GrenadeSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 2, rand() % 2 + 1, 3, 0, 0, false, false, true, 5,"GrenadeSoldier")
	{
	    for (int i = 0; i < grenadeCount; i++)
	    {
		   grenades[i] = new Grenade(xx, yy, direction,0);
	    }
	    rightTex.loadFromFile("Sprites\\Enemies\\rebelSoldierRight.png");
	    leftTex.loadFromFile("Sprites\\Enemies\\rebelSoldierLeft.png");
	    soldierSprite.setTexture(rightTex);
	    soldierRect.top = 1;
	    soldierRect.left = 0;
	    soldierRect.height = 37;
	    soldierRect.width = frameWidths[4];
	    soldierSprite.setTextureRect(soldierRect);
	    soldierSprite.setScale(2.5f, 2.5f);
	    width = soldierRect.width * soldierSprite.getScale().x;
	    height = soldierRect.height * soldierSprite.getScale().y;
	    currentFrame = 4;
	    
	}
	void move(float playerX, float playerY, char** lvl) override {
	    if (playerX > x) direction = 1;
	    else direction = 2;
	

	    if (!aggro)
		   return;

	    float dist = playerX - x;
	    if (dist == 0) return;

	    float absDist = (dist < 0) ? -dist : dist;

	    canShoot = absDist < shootDist;

	    if (canShoot) {
		   velocityX = 0;
		   return;
	    }

	    int multiplier = (dist < 0) ? -1 : 1;

	    velocityX = speed * multiplier;

	    char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	    char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	    char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	    char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	    char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	    char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	    if (velocityX < 0)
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
	    }
	    x += velocityX;
	}
	void attack(float playerX, float playerY) override {
	    if (playerX - x > 0)
		   direction = 1;
	    else direction = 2;


	    if (!canShoot || !aggro)
		   return;
		  
	    if (grenadeTimer.getElapsedTime().asSeconds() < 2)
		   return;


	    grenadeTimer.restart();

	    //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	    double dx = (float)playerX - (x + width / 2.f);
	    double dy = (float)playerY - (y + height / 2.f);
	    //playerY is actually playerY+height/2



 	   //account for drop
	    double velocityX = (direction == 1) ? 23.f : -23.f;
	    double timeTaken = dx / velocityX;
		//t=d/s


	    double velocityY = (dy - 0.5 * 0.5 * timeTaken * timeTaken) / timeTaken;
		
		



	    double rad = atan2(-velocityY, velocityX);
	    double degree = rad * (180.f / 3.1415927f);


	    for (int i = 0; i < grenadeCount; i++)
	    {
		   if(grenades[i]==nullptr)
			  continue;
			  
		   if (!grenades[i]->getActive() && grenades[i]->getThrown())
		   {
			  delete grenades[i];
			  grenades[i] = nullptr;
		   }
	    }

	    for (int i = 0; i < grenadeCount; i++)
	    {
		   if (grenades[i] == nullptr || grenades[i]->getThrown())
		   {
			  grenades[i] = new Grenade(x, y, direction,0);
		   }

		   grenades[i]->throwGrenade(x + width / 2.f, y + height / 2.f, degree);
		   return;
	    }
	}
	//void gravity(char** lvl, int cell_size)override {
	//    float offset_y = y;
	//    offset_y += velocityY;
	//    // int Pheight = getHeight();
	//    // int Pwidth = getWidth();

	//    int bottomRow = (int)(offset_y + height) / cell_size;
	//    int midCol = (int)(x + width / 2) / cell_size;
	//    int leftCol = (int)(x) / cell_size;
	//    int rightCol = (int)(x + width) / cell_size;

	//    if (bottomRow >= height) bottomRow = height - 1;
	//    if (bottomRow < 0)       bottomRow = 0;
	//    if (leftCol >= width)   leftCol = width - 1;
	//    if (leftCol < 0)        leftCol = 0;
	//    if (rightCol >= width)   rightCol = width - 1;
	//    if (rightCol < 0)        rightCol = 0;

	//    char bottom_mid_down = lvl[bottomRow][midCol];
	//    char bottom_left_down = lvl[bottomRow][leftCol];
	//    char bottom_right_down = lvl[bottomRow][rightCol];

	//    int top_mid_row = (int)(offset_y / cell_size);
	//    int top_mid_col = (int)(x + width / 2) / cell_size;

	//    if (top_mid_row < 0) top_mid_row = 0;
	//    if (top_mid_row >= height)  top_mid_row = height - 1;

	//    char top_mid = lvl[top_mid_row][top_mid_col];
	//    if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
	//    {
	//	   onGround = true;
	//	   int block = ((int)(offset_y + height) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
	//	   float targetblock = block - height;
	//	   y += (targetblock - y) * 0.2;
	//	   velocityY = 0;
	//    }
	//    else
	//    {
	//	   onGround = false;
	//	   y = offset_y;
	//    }


	//    if (top_mid == 'd' || top_mid == 'g')
	//    {
	//	   int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
	//	   y = blockBottom;
	//	   velocityY = 0;
	//    }

	//    int rowblockabove = offset_y / cell_size; // row index of the block above the player
	//    if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	//    {
	//	   int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
	//	   y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
	//	   velocityY = 0;  // stop it from goin up
	//    }

	//    if (!onGround)
	//    {
	//	   velocityY += 0.5;
	//	   if (velocityY > 9.8) velocityY = 9.8;
	//    }
	//    else
	//    {
	//	   velocityY = 0;
	//    }
	//}
	void draw(RenderWindow& window, int offset) override
	{
	    soldierSprite.setPosition(x - offset, y);
	    window.draw(soldierSprite);

	    for (int i = 0; i < grenadeCount; i++)
	    {
		   if (grenades[i] == nullptr)
			  continue;

		   if (grenades[i]->getActive() && grenades[i]->getThrown())
			  grenades[i]->draw(window, offset);
	    }
	}
	void update(float playerX, float playerY, char** lvl, int offset)
	{
	    float distance = playerX - x;
	    distance = (distance < 0) ? -distance : distance;

	    if (distance > aggroDist)
	    {
		   aggro = false;
	    }
	    else
		   aggro = true;

	    gravity(lvl, 64, 14, 110);
	    move(playerX, playerY, lvl);
	    attack(playerX, playerY);
	    if (playerX > x) direction = 1;
	    else direction = 2;


	    //still

 /*	    soldierSprite.setTexture(shieldSoldier);
		soldierSprite.setTextureRect(stillRect);*/

		//shoot

 /*	    static bool first = 1;
		if (canShoot)
		{
		    shootTracker.restart();
		}

		if (shootTracker.getElapsedTime().asSeconds() < 1)
		{
		    if (direction == 2)
		    {
			   soldierSprite.setTexture(leftTex);
			   soldierSprite.setTextureRect(shootRect);
		    }
		    else
		    {
			   soldierSprite.setTexture(shieldRight);
			   soldierSprite.setTextureRect(IntRect(0, 0, 31, 38));
		    }
		}*/
		//walk
	    bool moving;
	    if (velocityX > -0.5f && velocityX < 0.5f)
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

			  soldierSprite.setTexture(leftTex);
			  soldierSprite.setTextureRect(IntRect(pixelCoordsXLeft[currentFrame], 1, frameWidthsLeft[currentFrame], frameHeight));
		   }
		   else
		   {
			  soldierSprite.setTexture(rightTex);
			  soldierSprite.setTextureRect(IntRect(pixelCoordsX[currentFrame], 1, frameWidths[currentFrame], frameHeight));
		   }

	    }
	    else
	    {
		   if (direction == 2)
		   {

			  soldierSprite.setTexture(leftTex);
			  soldierSprite.setTextureRect(IntRect(pixelCoordsXLeft[4], 1, frameWidthsLeft[4], frameHeight));
		   }
		   else
		   {
			  soldierSprite.setTexture(rightTex);
			  soldierSprite.setTextureRect(IntRect(pixelCoordsX[4], 1, frameWidths[4], frameHeight));
		   }
	    }

	    if (grenades == nullptr)return;
	    for (int i = 0; i < grenadeCount; i++)
	    {
		   if (grenades[i] == nullptr || !grenades[i]->getActive()) continue;

		   grenades[i]->update();

	    }

	}
	
	Grenade* getGrenades(int i)override
	{
	    if (grenades == nullptr)
		   return nullptr;
	    return grenades[i];
	}
	float getWidth() override { return width; }
	float getHeight() override { return height; }
};

class Paratrooper:public enemies
{
private:
	infantry* carriedEnemy;

	float descentSpeed;
	bool hasLanded;
	int frameCount = 12;
	int frameHeight = 37;
	Sprite paraTroop;
	Sprite parachuteSprite;
	Texture parachute; // 51-45 (x,y)
	Texture paraTrooper;
	int currentFrame = 0;
	int frameSpeed = 0;
	int framesPerLoop = 8;
	int carried;
	//infantry has batch size, just use that when spawning
public:
    
	Paratrooper(float xx, float yy,int carry=0) :enemies(xx,yy,0,0,0,0,0), descentSpeed(2.5f), hasLanded(false), carriedEnemy(nullptr)
	{
	    if (carry == 0)
		   carried = rand() % 4;
	    else carried = carry;


		if (carried == 0)
			carriedEnemy = new RebelSoldier(x, y);
		else if (carried == 1)
			carriedEnemy = new ShieldedSoldier(x, y);
		else if (carried == 2)
			carriedEnemy = new BazookaSoldier(x, y);
		else if (carried == 3)
			carriedEnemy = new  GrenadeSoldier(x, y);
		parachute.loadFromFile("Sprites/Enemies/parachute.png");
		paraTrooper.loadFromFile("Sprites/Enemies/paraTrooper.png");
		parachuteSprite.setTexture(parachute);
		paraTroop.setTexture(paraTrooper);
		descentSpeed = 2.5f;
		
	//44 and 63 (x-y)
		height = 80;
		width = 44;
	}

	void draw(RenderWindow& window, int offset) override
	{
	    carriedEnemy->setX(x+47/2);
	    carriedEnemy->setY(y);
	    parachuteSprite.setPosition(x - offset, y - 51);
	    window.draw(parachuteSprite);
	    carriedEnemy->draw(window, offset);


	}
	
	void update(float playerX, float playerY, char** lvl, int cell_size)override
	{
	    gravity(lvl, cell_size, 14, 110);

	    bool moving;
	    if (velocityX > -0.5f && velocityX < 0.5f)
		   moving = false;
	    else moving = true;
	}
	    /*if (moving)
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

			  soldierSprite.setTexture(leftTex);
			  soldierSprite.setTextureRect(IntRect(xCoordsLeft[currentFrame], 1, frameWidthsLeft[currentFrame], frameHeight));
		   }
		   else
		   {
			  soldierSprite.setTexture(rightTex);
			  soldierSprite.setTextureRect(IntRect(xCoordsRight[currentFrame], 1, frameWidthsRight[currentFrame], frameHeight));
		   }

	    }

	}*/
	bool isLanded()// call this function when the paratrooper has landed and hit the ground
	{
		return hasLanded;
	}

	enemies* getEnemy()override
	{
		return carriedEnemy;
	}
	int getCarriedNumber()override
	{
	    return carried;
	}
	void gravity(char** lvl, int cell_size, int lvlHeight = 14, int lvlWidth=110)override {
		   float offset_y = y;
	
		   offset_y += descentSpeed;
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
			  descentSpeed = 0;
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
			  descentSpeed = 0;
		   }

		   int rowblockabove = offset_y / cell_size; // row index of the block above the player


		   if (!onGround)
		   {
			  hasLanded = 0;
			  velocityY += 0.5;
			  if (descentSpeed > 4.8) descentSpeed = 4.8;
		   }
		   else
		   {
			  hasLanded = 1;
			  descentSpeed = 0;
		   }
	    }
	virtual void move(float playerX, float playerY, char** lvl) {}
	virtual void attack(float playerX, float playerY) {}
};

class undead : public enemies
{
protected:
	char type[20];
public:
    virtual bool isUndead()override
    {
	   return 1;
    }
	undead(float xx = 0, float yy = 0, int hp = 0, int batch = 0, int speed = 0)
		: enemies(xx, yy, hp, batch, 0, speed, 0, 0, false, false, false, 0) { }

	/*void gravity(char** lvl, int cell_size)override {}*/
};

class MummyWarrior : public undead
{
private:
	bool isUnDead;
	Clock resurrectionTimer;
	Pistol* pistol;
	Texture mummyRight;
	Texture mummyLeft;



	int currentFrame = 0;
	int frameSpeed = 0;
	int framesPerLoop = 8;

	int currentFrameGro = 0;
	int frameSpeedGro = 0;
	int framesPerLoopGro = 8;

	IntRect deadRect{6,1525,17,47};
	Sprite mummySprite;
	//y-1008
	int pixelCoordsXR[18] = { 197,197+ 40, 197 + 80,197 + 119,197 + 160,197 + 199,197 + 237,197 + 276,197 + 313,197 + 353, 197 + 398, 197 + 442,197 + 485,197 + 527,197 + 571, 197 + 610, 197 + 649, 197 + 688 };
	int frameWidthsR[18] = { 30, 30, 30, 32, 30, 30, 30, 30, 31, 31, 30, 31, 32, 35, 33, 30, 30, 30 };
	int frameHeight = 47;
	int frameCount = 18;

	int pixelCoordsXL[18] =
	{
	    199,
	    238,
	    277,
	    313,
	    355,
	    400,
	    444,
	    489,
	    533,
	    573,
	    611,
	    650,
	    688,
	    727,
	    766,
	    807,
	    847,
	    887
	};
	int frameWidthsL[18] =
	{
	    29,
	    29,
	    29,
	    31,
	    34,
	    31,
	    29,
	    29,
	    30,
	    30,
	    29,
	    29,
	    29,
	    29,
	    31,
	    29,
	    29,
	    29
	};
	//y-1525
	int pixelCoordsXGrow[17] = { 12,6+ 23, 6 + 50, 6 + 67, 6 + 91, 6 + 133, 6 + 180,6 + 226, 6 + 269,6 + 310,6 + 353,6 + 396,6 + 436,6 + 477,6 + 513,6 + 549,6 + 589 };
	int frameWidthsGro[17] = { 17, 27, 17, 24, 42, 47, 46, 43, 41, 43, 43, 40, 41, 36, 36, 36, 32 };
	int frameHeightGro = 47;
	int frameCountGro = 17;
	bool rising = false;
public:


    virtual ~MummyWarrior()
    {
	   if (pistol == nullptr)
		  return;
	   delete pistol;
    }
    MummyWarrior(float xx = 0, float yy = 0) :
	   undead(xx,yy,5,1,3.f),isUnDead(false)
    {
	   strCpy("MummyWarrior", type);

	   mummyRight.loadFromFile("Sprites\\Enemies\\mummyRight.png");
	   mummyLeft.loadFromFile("Sprites\\Enemies\\mummyLeft.png");
	   mummySprite.setTexture(mummyRight);
	   /*	rebelSoldier.top = 42;
		   rebelSoldier.left = 0;
		   rebelSoldier.height = 40;*/
	   mummySprite.setTextureRect(IntRect(197,1008,30,47));
	   mummySprite.setScale(2.f, 2.f);
	   width = frameWidthsR[currentFrame] * mummySprite.getScale().x;
	   height = frameHeight * mummySprite.getScale().y;
	   pistol = nullptr;
	   currentFrame = 4;
	   aggroDist = 700;

    }

    float getWidth() override { return 34; }
    float getHeight() override { return 37; }
    char getStatusEffect()override
    {
	   return 'M';
    }
    void move(float playerX, float playerY, char** lvl) override
    {

	   if (abs(playerX - x) <= 16)
	   {
		  velocityX = 0;
		  return;
	   }
	   if (playerX > x) direction = 1;
	   else direction = 2;

	   if (!aggro)
		  return;

	   float dist = playerX - x;

	   if (dist == 0) return;


	   int multiplier = (dist < 0) ? -1 : 1;

	   velocityX = speed * multiplier;

	   char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	   char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	   char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	   char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	   char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	   char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	   if (velocityX < 0)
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
	   }
	   x += velocityX;
    }
    void attack(float playerX, float playerY) override
    {
	   //does not attack
    }
    virtual void takeDamage(int damage, bool immune=1)override
    {
	   if (immune)
	   {
		  if(!isUnDead)
		  {
			 isUnDead = true;
			 resurrectionTimer.restart();
		  }
		  
		  return;
	   }
		  
	   hp -= damage;
	   if (hp <= 0)
		  alive = false;



    }

    void update(float playerX, float playerY, char** lvl, int cell_size) override
    {
	   float distance = playerX - x;
	   distance = (distance < 0) ? -distance : distance;

	   if (distance > aggroDist)
	   {
		  aggro = false;
	   }
	   else
		  aggro = true;

	   if (resurrectionTimer.getElapsedTime().asSeconds() >= 3 && isUnDead)
	   {
		  isUnDead = false;
		  rising = true;
		  currentFrameGro = 0;
	   }

	   gravity(lvl, cell_size, 14, 110);


	   if (playerX > x) direction = 1;
	   else direction = 2;




	   if (isUnDead)
	   {
		  mummySprite.setTextureRect(deadRect);
	   }else
		  if (rising)
		  {

			 frameSpeedGro++;
			 if (frameSpeedGro >= framesPerLoopGro)
			 {
				frameSpeedGro = 0;
				currentFrameGro++;
				if (currentFrameGro >= frameCountGro)
				{
				    currentFrameGro = frameCountGro-1;
				    rising = false;
				}
			 }
			 mummySprite.setTexture(mummyRight);
			 mummySprite.setTextureRect(IntRect(pixelCoordsXGrow[currentFrameGro], 1525, frameWidthsGro[currentFrameGro], frameHeightGro));

		  }
		  else
		  {
			 move(playerX, playerY, lvl);

			 bool moving;
			 if (velocityX > -0.5f && velocityX < 0.5f)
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
			 }
			 else
			 {
				currentFrame = 0;
			 }

			 if (direction == 1)
			 {
				mummySprite.setTexture(mummyRight);
				mummySprite.setTextureRect(IntRect(pixelCoordsXL[currentFrame], 1008, frameWidthsL[currentFrame]+3, frameHeight));
			 }
			 else
			 {
				mummySprite.setTexture(mummyLeft);
				mummySprite.setTextureRect(IntRect(pixelCoordsXR[frameCount- currentFrame-1], 1008, frameWidthsR[ currentFrame], frameHeight));
			 }

		  }


	  
	  




	   mummySprite.setScale(2.5f, 2.5f);
	   width = frameWidthsR[currentFrame] * mummySprite.getScale().x;
	   height = frameHeight * mummySprite.getScale().y;


    }

    void draw(RenderWindow& window, int offset) override
    {
	   mummySprite.setPosition(x - offset, y);


	   window.draw(mummySprite);
	   
    }

    void die() override {}

    fireArms* getWeapon() override { return pistol; }
	/*void gravity(char** lvl, int cell_size)override {}*/
};

class Zombie : public undead
{
public:
    Pistol* pistol;
    Texture spriteSheetRight;
    Texture spriteSheetLeft;

    IntRect zombieStill;
    Sprite zombieSprite;
    IntRect MovementFrames[12]
	   = {
    {
    20, 3915, 36,41
    },
    {
    60,3915 ,37,41
    },
    {
    103,3915 ,36,41
    },
    {
    144,3915 ,38,41
    },
    {
    187,3915 ,36,41
    },
    {
    230,3915 ,36,41
    },
    {
    272,3915 ,36,41
    },
    {
    314,3915 ,37,41
    },
    {
    360,3915 ,32,41
    },
    {
    392,3915 ,34,41
    },
    {
    427,3915 ,33, 41
    },
    {
    466, 3915,35,41
    } };
 IntRect MovementFramesR[12] = {
    {23,  3915, 33, 41},  
    {65,  3915, 31, 41},  
    {99,  3915, 30, 41}, 
    {132, 3915, 32, 41},  
    {175, 3915, 32, 41},  
    {217, 3915, 32, 41},  
    {259, 3915, 34, 41}, 
    {300, 3915, 36, 41}, 
    {342, 3915, 35, 41},  
    {384, 3915, 36, 41},  
    {426, 3915, 34, 41},  
    {468, 3915, 32, 41},  
};
    int frameCount = 12;
    int frameHeight = 41;

    bool canShoot = false;

    float shootDist = 300;
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 4;
public:
    virtual ~Zombie()
    {
	   if (pistol == nullptr)
		  return;
	   delete pistol;
    }
    Zombie(float xx = 0, float yy = 0) :
	   undead(xx,yy,5,4,3)
    {
	   spriteSheetRight.loadFromFile("Sprites\\Enemies\\zombieRight.png");
	   spriteSheetLeft.loadFromFile("Sprites\\Enemies\\zombieLeft.png");
	   zombieSprite.setTexture(spriteSheetRight);
	   /*	rebelSoldier.top = 42;
		   rebelSoldier.left = 0;
		   rebelSoldier.height = 40;*/
	   zombieSprite.setTextureRect(MovementFrames[0]);
	   zombieSprite.setScale(2.5f, 2.5f);

	   pistol = new Pistol(1);
	   currentFrame = 4;

	   strCpy("Zombie", type);
    }

    float getWidth() override { return 34; }
    float getHeight() override { return 37; }

    void move(float playerX, float playerY, char** lvl) override
    {
	   if (playerX > x) direction = 1;
	   else direction = 2;

	   if (!aggro)
		  return;

	   float dist = playerX - x;
	   if (dist == 0) return;

	   float absDist = (dist < 0) ? -dist : dist;

	   canShoot = absDist <= shootDist;

	   if (canShoot) {
		  velocityX = 0;
		  return;
	   }

	   int multiplier = (dist < 0) ? -1 : 1;

	   velocityX = speed * multiplier;

	   char top_right = lvl[int(y) / 64][int(x + width + velocityX) / 64];
	   char top_left = lvl[int(y) / 64][int(x + velocityX) / 64];
	   char mid_right = lvl[int(y + height / 2) / 64][int(x + width + velocityX) / 64];
	   char mid_left = lvl[int(y + height / 2) / 64][int(x + velocityX) / 64];
	   char bottom_right = lvl[int(y + height) / 64][int(x + width + velocityX) / 64];
	   char bottom_left = lvl[int(y + height) / 64][int(x + velocityX) / 64];


	   if (velocityX < 0)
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
	   }
	   x += velocityX;
    }
    void attack(float playerX, float playerY) override
    {

	   if ((playerX - x) > 0)
		  direction = 1;
	   else direction = 2;


	   if (!canShoot || !aggro)
		  return;

	   //can only shoot in a cone of total 90 degrees ; 45 each side of the x axis
	   double dx = playerX - (x + width / 2);
	   double dy = (playerY)-(y + height / 2);
	   //playerY is actually playerY+height/2
	   //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45

	   //flip sign of dy
	   double rad = atan2(dy, dx);
	   double degree = rad * (180.f / 3.1415927f);
	   if (direction == 1)
	   {
		  if ((degree > -45 && degree < 45))
		  {
			 canShoot = true;
			 direction = 1;
		  }
		  else canShoot = false;
	   }
	   else if (direction == 2)
	   {
		  if ((degree > 180 - 45 || degree < -180 + 45))
		  {
			 canShoot = true;
			 direction = 2;
		  }
		  else canShoot = false;
	   }

	   if (canShoot == false)
		  return;

	   //cout << "dx=" << dx << " dy=" << dy << " degree=" << degree << " canShoot=" << canShoot << endl;
	   float velX = 40 * cos(rad);
	   float velY = 40 * sin(rad);



	   if (pistol->shoot())
	   {
		  pistol->spawnBullet(x + width / 2, y + height / 2, ((playerX - x > 0) ? 1 : 2), velX, velY, 0);

	   }


    }

    void update(float playerX, float playerY, char** lvl, int cell_size) override
    {
	   float distance = playerX - x;
	   distance = (distance < 0) ? -distance : distance;

	   if (distance > aggroDist)
	   {
		  aggro = false;
	   }
	   else
		  aggro = true;


	   gravity(lvl, cell_size, 14, 110);
	   move(playerX, playerY, lvl);
	   attack(playerX, playerY);
	   if (playerX > x) direction = 1;
	   else direction = 2;

	   bool moving;
	   if (velocityX > -0.5f && velocityX < 0.5f)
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
	   }
	   else
	   {
		  currentFrame = 0;
	   }

	   if (direction == 1)
	   {
		  zombieSprite.setTexture(spriteSheetRight);
		  zombieSprite.setTextureRect(MovementFramesR[currentFrame]);
	   }
	   else
	   {
		  zombieSprite.setTexture(spriteSheetLeft);
		  zombieSprite.setTextureRect(MovementFrames[currentFrame]);
	   }

	   zombieSprite.setScale(2.5f, 2.5f);
	   width = MovementFrames[0].width * zombieSprite.getScale().x;
	   height = frameHeight * zombieSprite.getScale().y;

	   if (pistol->bulletCount <= 0) return;
	   for (int i = 0; i < 25; i++)
	   {
		  if (pistol->bullets[i] == nullptr || !(pistol->bullets[i]->getActive())) continue;

		  pistol->bullets[i]->update();

	   }

    }
    char getStatusEffect()override
    {
	   return 'Z';
    }
    void draw(RenderWindow& window, int offset) override
    {
	   zombieSprite.setPosition(x - offset, y);


	   window.draw(zombieSprite);

	   if (pistol->bulletCount <= 0) return;
	   for (int i = 0; i < pistol->getAmmo(); i++)
	   {
		  if (pistol->bullets[i] == nullptr || !pistol->bullets[i]->getActive()) continue;
		  pistol->bullets[i]->draw(window, offset);
	   }
    }
    void die() override {}

    fireArms* getWeapon() override { return pistol; }
};


