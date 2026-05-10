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
    virtual ~Vehicles()
    {

    }

/*   virtual void move(float playerX, float playerY, char** lvl) = 0;
    virtual void attack(float playerX, float playerY) = 0;
    //virtual void updateAndDraw(RenderWindow& window, float playerX, float playerY, char** lvl,int offset){}
    virtual void update(float x, float y, char** lvl, int cell_size) {
    
    
    
    }
    virtual void draw(RenderWindow& window, int offset) {}*/
};

class enemyVehicles:public virtual Vehicles ,public enemies
{
protected:
    int aggroDist;
    bool aggro;
    bool canShoot;
    int shootDist=64;//must be on top

public:
    virtual ~enemyVehicles()
    {

    }
    enemyVehicles(const char* type,float xx,float yy) :Vehicles(type), enemies(xx,yy)
    {
	   
    }
};

class playerVehicles :public virtual Vehicles, public Player
{
protected:
    Player* Passenger=nullptr;

public:
    virtual void setStatus(char x)
    {
	   status = 'N';
    }
    virtual char getStatus()
    {
	   return 'N';
    }
    virtual bool getKnifing()
    {
	   return 0;
    }
    virtual ~playerVehicles()
    {

    }
    bool isVehicle()override
    {
	   return true;
    }
    Player* returnPassenger()override
    {
	   Player* temp = Passenger;
	   Passenger = nullptr;
	   return temp;
    }
    bool occupied()override
    {
	   if (Passenger == nullptr)
		  return 0;
	   return 1;
    }
    playerVehicles(const char* x,float xx,float yy) :Vehicles(x),Passenger(nullptr),Player(xx,yy,100,5,0) {
	   
    }
    bool enterVehicle(Player* p)
    {
	   if (Passenger == nullptr)
	   {
		  Passenger = p;
		  return 1;
	   }//then we put this class's pointer into player array
	   return 0;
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
    virtual ~flyingTara()
    {
	   for(int i=0;i<grenadeCount;i++)
	   { 
		  if (grenades[i] == nullptr)
			 continue;

		  delete grenades[i];
	   }
    }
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
    virtual void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth)override {
	   //no fall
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
protected:
    RocketLauncher* Missiles;
    int xCoordsMoving[6] = { 4,85,169,248,330,412 };//last is for still
    int heightsMoving = 80;
    int yCoordsMoving = 84;
    int widthsMoving[6] = { 80,82,78,82,82,82};
    IntRect StillRect{3, 2, 82, 79};

    int xCoordsShoot[6] = { 3,84,166,248,331,417 };//last is for still
    int heightsShoot = 80;
    int yCoordsShoot = 699;
    int widthsShoot[6] = {80,82,82,84,86,85 };


    int frameCount = 2;//use only 2 for animation loop but use last one for still/shooting
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 20;
public:
    virtual ~bradley()
    {
	   delete Missiles;
    }
    bradley(float xx,float yy) :enemyVehicles("Bradley", xx, yy)
    {
	   Missiles = new RocketLauncher(1);
	   shootDist = 1200;//fires from afar
	   aggroDist = 1600;
    
	   leftTex.loadFromFile("Sprites/Enemies/bradleyLeft.png");
	   rightTex.loadFromFile("Sprites/Enemies/bradleyRight.png");
    
	   VeSprite.setTexture(leftTex);
	   VeSprite.setTextureRect(StillRect);
	   VeSprite.setScale(2.f, 2.f);
	   width = 82 * 2.f;
	   height = 80 * 2.f;

	   speed = 4;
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

	   int col_right = int(x + width + velocityX) / 64;
	   int col_left = int(x + velocityX) / 64;
	   int row_top = int(y) / 64;
	   int row_mid = int(y + height / 2) / 64;
	   int row_bot = int(y + height) / 64;

	   if (col_right >= 110) col_right = 109;
	   if (col_right < 0)    col_right = 0;
	   if (col_left >= 110)  col_left = 109;
	   if (col_left < 0)     col_left = 0;
	   if (row_top >= 14)    row_top = 13;
	   if (row_top < 0)      row_top = 0;
	   if (row_mid >= 14)    row_mid = 13;
	   if (row_mid < 0)      row_mid = 0;
	   if (row_bot >= 14)    row_bot = 13;
	   if (row_bot < 0)      row_bot = 0;

	   char top_right = lvl[row_top][col_right];
	   char top_left = lvl[row_top][col_left];
	   char mid_right = lvl[row_mid][col_right];
	   char mid_left = lvl[row_mid][col_left];
	   char bottom_right = lvl[row_bot][col_right];
	   char bottom_left = lvl[row_bot][col_left];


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
	   double dx = (float)playerX - (x + width / 2.f);
	   double dy = (float)(playerY - 32) - (y + height / 3.f);
	   //playerY is actually playerY+height/2
	   //thresholds ; dx decides which direction then limit to 45 to 360-45 for right and 180-45 to 180+45


	   double velocityX = (direction == 1) ? 40.f : -40.f;
	   double timeTaken = dx / velocityX;
	   //t=d/s


	   double velocityY = (dy - 0.5 * 0.5 * timeTaken * timeTaken) / timeTaken;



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



	   if (Missiles->shoot())
	   {
		  Missiles->spawnBullet(x + width / 2.f, y + height / 3.f, ((playerX - x > 0) ? 1 : 2), velX, velY, 0);
	   }
    }

    void die() override {}
     void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth )override {
	    float offset_y = y;
	    offset_y += velocityY;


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
		   int block = ((int)(offset_y + height) / cell_size) * cell_size;   //to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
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

	    int rowblockabove = offset_y / cell_size;  // row index of the block above the player
	    if (rowblockabove == 0)   // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
	    {
		   int roofblock = (rowblockabove + 1) * cell_size;   //gives us the point of the lower edge of the roof block and tells us where to stop
		   y -= (roofblock - y) * 0.2;   //move players top to the bottom edge of roof tile
		   velocityY = 0;   // stop it from goin up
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
    void draw(RenderWindow& window, int offset) override
    {
	   VeSprite.setPosition(x - offset, y);
	   window.draw(VeSprite);

	   if (Missiles->bulletCount <= 0) return;
	   for (int i = 0; i < Missiles->getAmmo(); i++)
	   {
		  if (Missiles->bullets[i] == nullptr || !Missiles->bullets[i]->getActive()) continue;
		  Missiles->bullets[i]->draw(window, offset);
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
	   attack(playerX, playerY + 32);
	   if (playerX > x) direction = 1;
	   else direction = 2;


	   //still


	   if(direction==1)
	   {
		  VeSprite.setTexture(rightTex);
		  VeSprite.setTextureRect(StillRect);
	   }
	   else
	   {
			 VeSprite.setTexture(leftTex);
			 VeSprite.setTextureRect(StillRect);
	   }


	    //shoot

	   if (canShoot)
	   {
		  frameSpeed++;
		  if (frameSpeed >= framesPerLoop)
		  {
			 frameSpeed = 0;
			 currentFrame++;
			 if (currentFrame >= frameCount)
				currentFrame = 0;
		  }
		  if (direction == 1)
		  {
			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(IntRect(xCoordsShoot[frameCount - currentFrame]+4, yCoordsShoot, widthsShoot[frameCount - currentFrame], heightsShoot));

		  }
		  else
		  {
			 VeSprite.setTexture(leftTex);
			 VeSprite.setTextureRect(IntRect(xCoordsShoot[currentFrame], yCoordsShoot, widthsShoot[currentFrame], heightsShoot));
		  }



	   }
	   else currentFrame = 0;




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


		  if (direction == 1)
		  {

			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(IntRect(xCoordsMoving[frameCount-currentFrame], yCoordsMoving, widthsMoving[frameCount-currentFrame], heightsMoving));
		  }
		  else
		  {
			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(IntRect(xCoordsMoving[ currentFrame], yCoordsMoving, widthsMoving[currentFrame], heightsMoving));
		  }

	   }













	   if (Missiles->bulletCount <= 0) return;
	   for (int i = 0; i < Missiles->getAmmo(); i++)
	   {
		  if (Missiles->bullets[i] == nullptr || !Missiles->bullets[i]->getActive()) continue;
		  Missiles->bullets[i]->update();
	   }

    }

    
    float getWidth() override { return width; }
    float getHeight() override { return height; }
    virtual fireArms* getWeapon() { return Missiles; }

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
protected:
    int xCoordsMoving[20] = { 9,75,139,206,271,336,400,469,533,600,669,734,799,863,930,996,1062,1128,1196,1260 };//last is for still
    int heightsMoving = 61;
    int yCoordsMoving = 94;
    int widthsMoving[20] = {
    63,63,64,62,62,63,66,64,66,65,61,61,61,64,62,61,62,63,61,64
    };
    IntRect StillRect{ 10,26,60,57 };

    int frameCount = 20;//use only 2 for animation loop but use last one for still/shooting
    int currentFrame = 0;
    int frameSpeed = 0;
    int framesPerLoop = 9;

public:
    virtual ~MetalSlugVe()
    {
    }
     float updateAim(float mouseX, float mouseY, int offset)override
    {
	    float run = (x - offset + pWidth / 2) - mouseX;
	    float rise = (y + pHeight / 2) - mouseY;




	    if (run == 0)
		   run = 1;



	    if (rise < 0)
		   rise = 0;

	    float angle = atan2(rise, run);

	    degrees = angle * (180.0f / 3.1415927);

	    /* if (run <= 0)
		{
		    direction = 1;
		}
		else direction = 2;*/



/*	    if (direction == 2)
	    {
		   if (degrees <= 0)
		   {
			  degrees = 0;
		   }
		   else if (degrees > 90)
		   {
			  degrees = 90;
		   }

	    }
	    else if (direction == 1)
	    {
		   if (degrees > 180)
		   {
			  degrees = 180;
		   }
		   else if (degrees < 90)
			  degrees = 90;

	    }*/



	    //setting aimDir
	   // 0- horizontal left
	    //1- lower Upward left
	    //2- higher Upward left
	    // 3- Vertical from right
	    // 4- vertical from left
	    //5- higher Upward right
	    //6-lower Upward right
	    //7- horizontal right

	    if (degrees >= 0 && degrees < 22.5)
	    {
		   aimDir = 7;
	    }
	    else if (degrees >= 22.5 && degrees < 45.0)
	    {
		   aimDir = 6;
	    }
	    else if (degrees >= 45 && degrees < 67.5)
	    {
		   aimDir = 5;
	    }
	    else if (degrees >= 67.5 && degrees < 90)
	    {
		   aimDir = 4;
	    }
	    else if (degrees >= 90 && degrees < 112.5)
	    {
		   aimDir = 3;
	    }
	    else if (degrees >= 112.5 && degrees < 135.0)
	    {
		   aimDir = 2;
	    }
	    else if (degrees >= 135.0 && degrees < 157.5)
	    {
		   aimDir = 1;
	    }
	    else if (degrees >= 157.5 && degrees <= 180)
	    {
		   aimDir = 0;
	    }



	    //cout << pHeight<<endl;
	  //  cout << aimDir << "  " << degrees << " " <<direction<<" " << endl;
	    return degrees;

    }


    void update(float MouseX, float MouseY, int offset) override
    {

	   if (Passenger != nullptr)
	   {
		  Passenger->setX(x);
		  Passenger->setY(y);
		  Passenger->setAlive();

	   }
	   currentGun = 0;
	   float angle = updateAim(MouseX, MouseY, offset);
	   Player::update(MouseX, MouseY, offset);
	   
	   if (weapon->bulletCount <= 0) return;
	   for (int i = 0; i < 25; i++)
	   {
		  if (weapon->bullets[i] == nullptr || !(weapon->bullets[i]->getActive())) continue;

		  weapon->bullets[i]->update();

	   }

	   if (!moving)
	   {
		  if (direction == 1)
		  {
			 VeSprite.setTexture(rightTex);
			 VeSprite.setTextureRect(StillRect);
			 
		  }
		  else if (direction == 2)
		  {
			 VeSprite.setTexture(leftTex);
			 VeSprite.setTextureRect(StillRect);
		  }
		  return;
	   }
		  frameSpeed++;
		  if (frameSpeed >= framesPerLoop)
		  {
			 frameSpeed = 0;
			 currentFrame++;
			 if (currentFrame >= frameCount)
				currentFrame = 0;
		  }
	


	   if (direction == 1)
	   {
		  VeSprite.setTexture(rightTex);
		  VeSprite.setTextureRect(IntRect(xCoordsMoving[currentFrame], yCoordsMoving, widthsMoving[currentFrame], heightsMoving));
	   }
	   else
	   {
		  VeSprite.setTexture(leftTex);
		  VeSprite.setTextureRect(IntRect(xCoordsMoving[frameCount-currentFrame], yCoordsMoving, widthsMoving[frameCount - currentFrame], heightsMoving));
	   }


    }

    void virtual  draw(RenderWindow& window, int offset) {
    
	   VeSprite.setPosition(x - offset, y);
	   window.draw(VeSprite);
    
	   for (int i = 0; i < weapon->getAmmo(); i++)
	   {
		  if (weapon->bullets[i] == nullptr||!weapon->bullets[i]->getActive())
			 continue;

		  weapon->bullets[i]->draw(window, offset);
	   }
    
    }

    MetalSlugVe(float xx,float yy) :playerVehicles("MetalSlug",xx,yy)
    {
	   pistol = new Pistol(6);
	   rightTex.loadFromFile("Sprites/Enemies/slugRight.png");
	   leftTex.loadFromFile("Sprites/Enemies/slugLeft.png");
	   VeSprite.setTexture(leftTex);
	   VeSprite.setTextureRect(StillRect);
	   VeSprite.setScale(2.f, 2.f);
	   pHeight = heightsMoving * 2.f;
	   pWidth = StillRect.width * 2.f;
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
