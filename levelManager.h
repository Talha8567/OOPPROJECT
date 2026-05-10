#pragma once
using namespace std;
#include "metalSlug.h"
#include "enemies.h"
#include"Vehicles.h"

class levelManager
{
private:
    int currentLevel;
    int currentScore;
    int targetLevelScore;
    int enemyCount;
    int maxEnemyCount;
    enemies** activeEnemies;
    enemies* enemyList[250];

    playerVehicles* playerVehicle[6];
    int vehicleCount=0;
    int maxVehicles = 6;
    int currentEnemyCount = 0;
    Clock levelChangeDelay;
    bool delayActivated = false;
    bool levelStarted = false;
    bool batch2spawned = false;
    bool batch3spawned = false;

    int rebelBatchSize = 0;
    int shieldedBatchSize = 0;
    int bazookaBatchSize = 0;
	int grenadeBatchSize;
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
    void spawnEnemyFromPara();
    void setVehicle(int i,Player* p);
    int getVehicleCount();
    playerVehicles* getVehicle(int i)
    {
	   return playerVehicle[i];
    }

};
void levelManager::setVehicle(int i,Player* p)
{
    playerVehicle[i] = (playerVehicles*)p;
}
int levelManager::getVehicleCount()
{
    return vehicleCount;
}

int levelManager::getCurrentScore()
{
    return currentScore;
}
levelManager::~levelManager()
{
    if (playerVehicle != nullptr)
    {
	   for (int i = 0; i < maxVehicles; i++)
	   {
		  if (playerVehicle[i] == nullptr)
			 continue;
		  delete playerVehicle[i];
	   }
    }



    if (enemyCount == 0) return;

    if (activeEnemies == nullptr)
	   return;
    for (int i = 0; i < maxEnemyCount; i++)
    {
	   if (activeEnemies[i] == nullptr)
		  continue;
	   delete activeEnemies[i];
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
    maxEnemyCount = 250;
    activeEnemies = new enemies * [maxEnemyCount];

    for (int i = 0; i < maxEnemyCount; i++)
	   activeEnemies[i] = nullptr;

    for (int i = 0; i < maxEnemyCount; i++)
	   enemyList[i] = nullptr;

    vehicleCount = 0;
    for (int i = 0; i < maxVehicles; i++)
    {
	   playerVehicle[i] = nullptr;
    }
    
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
	else if (strCmp(type, "GrenadeSoldier")) currentScore += 100;
	else if (strCmp(type, "Paratrooper")) currentScore += 25;
	else if (strCmp(type, "MummyWarrior")) currentScore += 150;
	else if (strCmp(type, "Zombie")) currentScore += 100;

    //add more for different enemy types
}

void levelManager::spawnEnemyFromPara()
{
    for (int i = 0; i < enemyCount; i++)
    {
	   if (activeEnemies[i] == nullptr || !activeEnemies[i]->isAlive())
		  continue;
	   if (activeEnemies[i]->isLanded())
	   {
		  enemies* e=activeEnemies[i]->getEnemy();
		  delete activeEnemies[i];
		  activeEnemies[i] = e;
		 
	   }
    }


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
    levelStarted = false;
    batch2spawned = false;
    batch3spawned = false;
    delayActivated = false;

    int biome1 = 300;

    activeEnemies[enemyCount++] = new RebelSoldier(biome1, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome1 + 200, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome1 + 400, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome1 + 600, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new Paratrooper(biome1 + 800, 0);


    activeEnemies[enemyCount++] = new MummyWarrior(biome1 + 1000, 300);


    activeEnemies[enemyCount++] = new RebelSoldier(biome1 + 1400, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome1 + 1600, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome1 + 1800, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome1 + 2000, 300);
    targetLevelScore += 100;


    activeEnemies[enemyCount++] = new MummyWarrior(biome1 + 2200, 300);

    playerVehicle[vehicleCount++] = new MetalSlugVe(biome1 + 100, 120);

    int biome2 = biome1 + 2500;

    activeEnemies[enemyCount++] = new RebelSoldier(biome2, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome2 + 200, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome2 + 400, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome2 + 600, 300);
    targetLevelScore += 100;

    activeEnemies[enemyCount++] = new Zombie(biome2 + 800, 300);
    activeEnemies[enemyCount++] = new Zombie(biome2 + 1000, 300);

    activeEnemies[enemyCount++] = new RebelSoldier(biome2 + 1400, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome2 + 1600, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome2 + 1800, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome2 + 2000, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new Zombie(biome2 + 2200, 300);
    activeEnemies[enemyCount++] = new Zombie(biome2 + 2400, 300);

    int biome3 = biome2 + 2000;

    activeEnemies[enemyCount++] = new RebelSoldier(biome3, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome3 + 200, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome3 + 400, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome3 + 600, 300);
    targetLevelScore += 100;

    activeEnemies[enemyCount++] = new flyingTara(biome3 + 800, 128);

    activeEnemies[enemyCount++] = new RebelSoldier(biome3 + 1200, 300);
    targetLevelScore += 50;
    activeEnemies[enemyCount++] = new ShieldedSoldier(biome3 + 1400, 300);
    targetLevelScore += 75;
    activeEnemies[enemyCount++] = new BazookaSoldier(biome3 + 1600, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new GrenadeSoldier(biome3 + 1800, 300);
    targetLevelScore += 100;

    activeEnemies[enemyCount++] = new flyingTara(biome3 + 2000, 128);
}

void levelManager::loadLevel2()
{
    currentLevel = 2;

    int biome1 = 600;
    int biome2 = biome1 + 1800;
    int biome3 = biome2 + 1800;

    if (!levelStarted)
    {
        currentScore = 0;

        RebelSoldier tempRebel;
        ShieldedSoldier tempShielded;
        BazookaSoldier tempBazooka;
        GrenadeSoldier tempGrenade;

        rebelBatchSize = tempRebel.getBatchSize();
        shieldedBatchSize = tempShielded.getBatchSize();
        bazookaBatchSize = tempBazooka.getBatchSize();
        grenadeBatchSize = tempGrenade.getBatchSize();

        levelStarted = true;
        enemyCount = 0;
        currentEnemyCount = 0;

        for (int i = 0; i < maxEnemyCount; i++)
            activeEnemies[i] = nullptr;

        batch2spawned = false;
        batch3spawned = false;
        delayActivated = false;

        targetLevelScore = ((rebelBatchSize * 9) * 50) + ((shieldedBatchSize * 9) * 75) + ((bazookaBatchSize * 9) * 100) + ((grenadeBatchSize * 9) * 100);

        int startX = 600;

        for (int i = 0; i < rebelBatchSize; i++)
        {
            activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < shieldedBatchSize; i++)
        {
            activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < bazookaBatchSize; i++)
        {
            activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < grenadeBatchSize; i++)
        {
            activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        activeEnemies[enemyCount] = new MummyWarrior(startX + 1600, 300);
        enemyCount++;
        currentEnemyCount++;

        startX += 1800;

        for (int i = 0; i < rebelBatchSize; i++)
        {
            activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < shieldedBatchSize; i++)
        {
            activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < bazookaBatchSize; i++)
        {
            activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        activeEnemies[enemyCount] = new Paratrooper(startX + 900, 300);
        int number = activeEnemies[enemyCount]->getCarriedNumber();
        enemyCount++;
        currentEnemyCount++;

        for (int i = 0; i < activeEnemies[enemyCount - 1]->getEnemy()->getBatchSize(); i++)
        {
            activeEnemies[enemyCount] = new Paratrooper(startX + 900 + i * 120, 300, number);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < grenadeBatchSize; i++)
        {
            activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        activeEnemies[enemyCount] = new Zombie(startX + 1600, 300);
        enemyCount++;
        currentEnemyCount++;
        activeEnemies[enemyCount] = new Zombie(startX + 1750, 300);
        enemyCount++;
        currentEnemyCount++;

        startX += 1800;


        for (int i = 0; i < rebelBatchSize; i++)
        {
            activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < shieldedBatchSize; i++)
        {
            activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < bazookaBatchSize; i++)
        {
            activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        for (int i = 0; i < grenadeBatchSize; i++)
        {
            activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
            enemyCount++;
            currentEnemyCount++;
        }

        activeEnemies[enemyCount] = new flyingTara(biome3 + 100, 128);
        enemyCount++;
        currentEnemyCount++;

        activeEnemies[enemyCount] = new flyingTara(biome3 + 400, 128);
        enemyCount++;
        currentEnemyCount++;

        activeEnemies[enemyCount] = new bradley(biome1 + 600, 100);
        enemyCount++;
        currentEnemyCount++;
    }

    //removing dead enemies
    for (int i = 0; i < currentEnemyCount; i++)
    {
        if (activeEnemies[i] != nullptr && !activeEnemies[i]->isAlive())
        {
            delete activeEnemies[i];
            activeEnemies[i] = nullptr;
        }
    }

    bool allDead = true;

    for (int i = 0; i < currentEnemyCount; i++)
    {
        if (activeEnemies[i] != nullptr && activeEnemies[i]->isAlive())
        {
            allDead = false;
            break;
        }
    }

    //batch 2
    if (allDead && !batch2spawned)
    {
        if (!delayActivated)
        {
            levelChangeDelay.restart();
            delayActivated = true;
        }

        if (levelChangeDelay.getElapsedTime().asSeconds() > 1.5f)
        {
            currentEnemyCount = 0;
            enemyCount = 0;

            for (int i = 0; i < maxEnemyCount; i++)
                activeEnemies[i] = nullptr;

            int startX = 900;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            activeEnemies[enemyCount] = new MummyWarrior(startX + 1600, 300);
            enemyCount++;
            currentEnemyCount++;

            startX += 1800;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }


            activeEnemies[enemyCount] = new Zombie(startX + 1600, 300);
            enemyCount++;
            currentEnemyCount++;
            activeEnemies[enemyCount] = new Zombie(startX + 1750, 300);
            enemyCount++;
            currentEnemyCount++;

            startX += 1800;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            delayActivated = false;
            batch2spawned = true;

            activeEnemies[enemyCount] = new flyingTara(biome3 + 500, 128);
            enemyCount++;
            currentEnemyCount++;

            activeEnemies[enemyCount] = new flyingTara(biome3 + 800, 128);
            enemyCount++;
            currentEnemyCount++;

            activeEnemies[enemyCount] = new bradley(biome2 + 600, 100);
            enemyCount++;
            currentEnemyCount++;
        }
    }
    //batch 3
    if (allDead && batch2spawned && !batch3spawned)
    {
        if (!delayActivated)
        {
            levelChangeDelay.restart();
            delayActivated = true;
        }

        if (levelChangeDelay.getElapsedTime().asSeconds() > 1.5f)
        {
            currentEnemyCount = 0;
            enemyCount = 0;

            for (int i = 0; i < maxEnemyCount; i++)
                activeEnemies[i] = nullptr;

            int startX = 1200;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            activeEnemies[enemyCount] = new MummyWarrior(startX + 1600, 300);
            enemyCount++;
            currentEnemyCount++;

            startX += 1800;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            activeEnemies[enemyCount] = new Zombie(startX + 1600, 300);
            enemyCount++;
            currentEnemyCount++;
            activeEnemies[enemyCount] = new Zombie(startX + 1750, 300);
            enemyCount++;
            currentEnemyCount++;

            startX += 1800;

            for (int i = 0; i < rebelBatchSize; i++)
            {
                activeEnemies[enemyCount] = new RebelSoldier(startX + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < shieldedBatchSize; i++)
            {
                activeEnemies[enemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < bazookaBatchSize; i++)
            {
                activeEnemies[enemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            for (int i = 0; i < grenadeBatchSize; i++)
            {
                activeEnemies[enemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
                enemyCount++;
                currentEnemyCount++;
            }

            activeEnemies[enemyCount] = new flyingTara(biome3 + 1000, 128);
            enemyCount++;
            currentEnemyCount++;

            activeEnemies[enemyCount] = new flyingTara(biome3 + 1300, 128);
            enemyCount++;
            currentEnemyCount++;

            delayActivated = false;
            batch3spawned = true;
        }
    }
}