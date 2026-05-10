#pragma once
#include "metalSlug.h"

class collectible
{
protected:
	float x, y;
	bool active;
	Sprite sp;
	Texture texR;
	Texture texL;
	char type[50];
public:
    virtual ~collectible()
    {

    }
	collectible(float xx, float yy) : x(xx), y(yy), active(true) {}
	virtual bool isInRange(float, float) = 0;
	virtual void update(float, float) {}
	virtual void draw(RenderWindow& window, int) {}
	bool isActive()
	{
		return active;
	}
	char* getType()
	{
		return type;
	}

	void setActive(bool val) 
	{ 
		active = val; 
	}
	float getX() 
	{ 
		return x; 
	}
	float getY() 
	{ 
		return y; 
	}

	virtual void gravity(char** lvl, int, int, int) {}
};



class POW :public collectible
{
private:
	bool free;
	int height;
	int width;
	float velocityY = 0;
	bool onGround = false;
public:
    virtual ~POW()
    {

    }
	POW(float xx, float yy) : collectible(xx, yy), free(false)
	{
		texR.loadFromFile("Sprites\\collectibles\\powRight.png");
		texL.loadFromFile("Sprites\\collectibles\\powLeft.png");
		strCpy("POW", type);
		type[3] = '\0';
		sp.setTexture(texL);
	}
	float inRange = 100; //100 pixels
	void update(float playerX, float playerY) override
	{
		if (playerX > x)
			sp.setTexture(texR);
		else if (playerX < x)
			sp.setTexture(texL);
	}
	void draw(RenderWindow& window, int offset) override
	{	
		if (!active) return;
		sp.setPosition(x - offset, y);
		sp.setScale(2.0f, 2.0f);
		window.draw(sp);
	}
	bool isInRange(float playerX, float playerY) override
	{
		float distanceX = playerX - x;
		float distanceY = playerY - y;

		float dx2 = distanceX * distanceX;
		float dy2 = distanceY * distanceY;
		float r2 = inRange * inRange;

		if (dx2 + dy2 < r2)
		{
			return true;
		}
		else return false;
	}

	void gravity(char** lvl, int cell_size, int lvlWidth, int lvlHeight) override
	{	

		height = sp.getTexture()->getSize().y * sp.getScale().y;
		width = sp.getTexture()->getSize().x * sp.getScale().x;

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
};

class supplyCrate : public collectible
{
private:
	int grenadeCount;
	int height;
	int width;
	float velocityY = 0;
	bool onGround = false;
	char weaponInside[25];
	int ammoCount = 0;
public:
    virtual ~supplyCrate()
    {

    }
	supplyCrate(float xx, float yy) : collectible(xx, yy) 
	{
		texR.loadFromFile("Sprites\\collectibles\\supplyCrate.png");
		sp.setTexture(texR);
		sp.setScale(0.07f, 0.07f);
		grenadeCount = rand() % 3 + 3;
		strCpy("crate", type);
		type[5] = '\0';

		int gun = rand() % 100;
		if (gun > 10)
		{
			if (gun % 2 == 0)
			{
				strCpy("HMG", weaponInside);
				ammoCount = 100;
			}
			else
			{
				strCpy("RocketLauncher", weaponInside);
				ammoCount = 10;
			}
		}
	}

	char* getWeaponType() { return weaponInside; }
	int getAmmo() { return ammoCount; }


	void draw(RenderWindow& window, int offset)
	{
		if (!active) return;
		sp.setPosition(x - offset, y);
		window.draw(sp);
	}
	int inRange = 100;
	bool isInRange(float playerX, float playerY) override
	{
		float distanceX = playerX - x;
		float distanceY = playerY - y;

		float dx2 = distanceX * distanceX;
		float dy2 = distanceY * distanceY;
		float r2 = inRange * inRange;

		if (dx2 + dy2 < r2)
		{
			return true;
		}
		else return false;
	}

	int getGrenadeCount()
	{
		return grenadeCount;
	}

	void gravity(char** lvl, int cell_size, int lvlWidth, int lvlHeight) override
	{

		height = sp.getTexture()->getSize().y * sp.getScale().y;
		width = sp.getTexture()->getSize().x * sp.getScale().x;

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
};

