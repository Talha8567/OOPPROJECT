#pragma once
#include "metalSlug.h"

void strCpy(const char* name, char arr[])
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
}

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
public:
	enemies(float xx = 0, float yy = 0, float h = 0, int batch = 0, int pf = 0, int sped = 0, int ac = 0, int rc = 0, bool hasSh = false, bool hasBa = false, bool hasGe = false, int gernadeC = 0) :
		x(xx), y(yy), hp(h), batchSize(batch), pistolFireRate(pf), speed(sped), ammoCount(ac), rocketCount(rc), hasShield(hasSh),
		hasBazooka(hasBa), hasGernade(hasGe), gernadeCount(gernadeC)
	{
	}

	virtual void gravity() {}
	virtual void takeDamage(char direction[], int damage) {}
	virtual void die() {}
	virtual void move() = 0;
	virtual void attack() = 0;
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
public:
	RebelSoldier(float xx = 0, float yy = 0) :
		infantry(xx, yy, 2, rand() % 3 + 2, 5, 10, 0, false, false, false, 0)
	{
		strCpy("RebelSoldier", type);
	}
	void move() override {}
	void attack() override {}
};

class ShieldedSoldier : public infantry
{
public:
	ShieldedSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 5, rand() % 2 + 1, 5, 10, 0, true, false, false, 0)
	{
		strCpy("ShieldedSoldier", type);
	}
	void move() override {}
	void attack() override {}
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
};

class BazookaSoldier : public infantry
{
public:
	BazookaSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 2, rand() % 2 + 1, 2, 0, 5, false, true, false, 0)
	{
		strCpy("BazookaSoldier", type);
	}
	void move() override {}
	void attack() override {}
};

class GrenadeSoldier : public infantry
{
public:
	GrenadeSoldier(float xx = 0, float yy = 0)
		: infantry(xx, yy, 2, rand() % 2 + 1, 3, 0, 0, false, false, true, 5)
	{
		strCpy("GrenadeSoldier", type);
	}
	void move() override {}
	void attack() override {}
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
};

class undead : public enemies
{
protected:
	char type[20];
public:
	undead(float xx = 0, float yy = 0, int hp = 0, int batch = 0, int speed = 0)
		: enemies(xx, yy, hp, batch, 0, speed, 0, 0, false, false, false, 0) { }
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

	void move() override;
	void attack() override;
	void takeDamage(char direction[], int damage) override;
	void die() override;
};

class Zombie : public undead
{
public:
	Zombie(float xx = 0, float yy = 0) : undead(xx, yy, 5, rand() % 3 + 3, 2)  
	{ 
		strCpy("Zombie", type); 
	}

	void move() override;
	void attack() override;
};