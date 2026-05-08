#pragma once
using namespace std;
#include "metalSlug.h"
#include "enemies.h"

class levelManager
{
private:
	int currentLevel;
	int currentScore;
	int targetLevelScore;
	int enemyCount;
	int maxEnemyCount;
	enemies** activeEnemies;
public:
	levelManager();
	~levelManager();
	void addScore(enemies* e);
	bool isLevelComplete();
	enemies** getEnemies();
	int getEnemyCount();
	void loadLevel1();
	void loadLevel2();
	void loadLevel3();
	int getCurrentScore();
};

int levelManager::getCurrentScore()
{
	return currentScore;
}
levelManager::~levelManager()
{
	if (enemyCount == 0) return;

	for (int i = 0; i < enemyCount; i++)
	{
		delete[] activeEnemies[i];
	}
	delete[] activeEnemies;
}
levelManager::levelManager()
{
	currentLevel = 1;
	activeEnemies = nullptr;
	currentScore = 0;
	targetLevelScore = 0;
	enemyCount = 0;
	maxEnemyCount = 100;
	activeEnemies = new enemies * [maxEnemyCount];
}

enemies** levelManager::getEnemies()
{
	return activeEnemies;
}

int levelManager::getEnemyCount()
{
	return enemyCount;
}

bool levelManager::isLevelComplete()
{	
	if (currentScore >= targetLevelScore)
		return true;
	else return false;
}

void levelManager::addScore(enemies* e)
{
	const char* type = e->getType();
	if (strCmp(type, "RebelSoldier")) currentScore += 50;
	else if (strCmp(type, "ShieldedSoldier")) currentScore += 75;
	else if (strCmp(type, "BazookaSoldier")) currentScore += 100;
	//add more for different enemy types
}

void levelManager::loadLevel1()
{	
	for (int i = 0; i < enemyCount; i++)
	{
		delete activeEnemies[i];
		activeEnemies[i] = nullptr;
	}

	currentLevel = 1;
	currentScore = 0;
	targetLevelScore = 0;
	enemyCount = 0;

	activeEnemies[enemyCount++] = new RebelSoldier(500, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new RebelSoldier(750, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new RebelSoldier(1200, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new RebelSoldier(1400, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new ShieldedSoldier(1650, 300);
	targetLevelScore += 75;

	activeEnemies[enemyCount++] = new RebelSoldier(1900, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new ShieldedSoldier(2100, 300);
	targetLevelScore += 75;

	activeEnemies[enemyCount++] = new RebelSoldier(2500, 300);
	targetLevelScore += 50;

	activeEnemies[enemyCount++] = new BazookaSoldier(2900, 300);
	targetLevelScore += 100;
	activeEnemies[enemyCount++] = new GrenadeSoldier(500, 300);
	targetLevelScore += 100;
}