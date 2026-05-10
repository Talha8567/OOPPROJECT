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
    enemies* enemyList[100];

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
    maxEnemyCount = 100;
    activeEnemies = new enemies * [maxEnemyCount];

    for (int i = 0; i < maxEnemyCount; i++)
	   activeEnemies[i] = nullptr;

    for (int i = 0; i < 100; i++)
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



    int biome1 = 600;

    //batch 1
    activeEnemies[enemyCount++] = new RebelSoldier(biome1, 300);
    targetLevelScore += 50;

    activeEnemies[enemyCount++] = new ShieldedSoldier(biome1 + 150, 300);
    targetLevelScore += 75;

    activeEnemies[enemyCount++] = new BazookaSoldier(biome1 + 300, 300);
    targetLevelScore += 100;
    activeEnemies[enemyCount++] = new Paratrooper(biome1 + 300, 0);
    targetLevelScore += 0;

/*    enemyList[currentEnemyCount] = new Paratrooper(biome1 + 900, 300);

    int number = enemyList[currentEnemyCount]->getCarriedNumber();
    activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];


    for (int i = 0; i < activeEnemies[enemyCount - 1]->getEnemy()->getBatchSize(); i++)
    {
	   enemyList[currentEnemyCount] = new Paratrooper(biome1 + 900 + i * 120, 300, number);
	   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
    }*/

	activeEnemies[enemyCount++] = new GrenadeSoldier(biome1 + 450, 300);
	targetLevelScore += 100;
	activeEnemies[enemyCount++] = new MummyWarrior(biome1 + 450, 300);
	activeEnemies[enemyCount++] = new Zombie(biome1 + 450, 300);
	targetLevelScore += 100;


    playerVehicle[vehicleCount++] = new MetalSlugVe(biome1 + 100, 120);


    //batch 2
    activeEnemies[enemyCount++] = new RebelSoldier(biome1 + 500, 300);
    targetLevelScore += 50;

    activeEnemies[enemyCount++] = new ShieldedSoldier(biome1 + 650, 300);
    targetLevelScore += 75;

    activeEnemies[enemyCount++] = new BazookaSoldier(biome1 + 800, 300);
    targetLevelScore += 100;

	activeEnemies[enemyCount++] = new GrenadeSoldier(biome1 + 950, 300);
	targetLevelScore += 100;


    int biome2 = biome1 + 1800;

    //batch1 
    activeEnemies[enemyCount++] = new RebelSoldier(biome2, 300);
    targetLevelScore += 50;

    activeEnemies[enemyCount++] = new ShieldedSoldier(biome2 + 150, 300);
    targetLevelScore += 75;

    activeEnemies[enemyCount++] = new BazookaSoldier(biome2 + 300, 300);
    targetLevelScore += 100;

	activeEnemies[enemyCount++] = new GrenadeSoldier(biome2 + 450, 300);
	targetLevelScore += 100;

    //batch 2
    activeEnemies[enemyCount++] = new RebelSoldier(biome2 + 500, 300);
    targetLevelScore += 50;

    activeEnemies[enemyCount++] = new ShieldedSoldier(biome2 + 650, 300);
    targetLevelScore += 75;

    activeEnemies[enemyCount++] = new BazookaSoldier(biome2 + 800, 300);
    targetLevelScore += 100;

	activeEnemies[enemyCount++] = new GrenadeSoldier(biome2 + 950, 300);
	targetLevelScore += 100;


    int biome3 = biome2 + 1800;

    activeEnemies[enemyCount++] = new RebelSoldier(biome3, 300);
    targetLevelScore += 50;

    activeEnemies[enemyCount++] = new ShieldedSoldier(biome3 + 150, 300);
    targetLevelScore += 75;

    activeEnemies[enemyCount++] = new BazookaSoldier(biome3 + 300, 300);
    targetLevelScore += 100;

	activeEnemies[enemyCount++] = new GrenadeSoldier(biome3 + 450, 300);
	targetLevelScore += 100;

	activeEnemies[enemyCount++] = new flyingTara(biome3 + 100, 128);
	activeEnemies[enemyCount++] = new flyingTara(biome3 + 1500, 128);
}
void levelManager::loadLevel2()
{
    currentLevel = 2;
	int biome1 = 600;
	int biome2 = biome1 + 1800;
	int biome3 = biome2 + 1800;

    //batch 1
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

	   batch2spawned = false;
	   batch3spawned = false;
	   delayActivated = false;

	   targetLevelScore = ((rebelBatchSize * 9) * 50) + ((shieldedBatchSize * 9) * 75) + ((bazookaBatchSize * 9) * 100) + ((grenadeBatchSize * 9) * 100);



	   int startX = 600;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

		  }
	   

	   for (int i = 0; i < shieldedBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new ShieldedSoldier(startX + 450 + i * 120, 300);

		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   for (int i = 0; i < bazookaBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new BazookaSoldier(startX + 900 + i * 120, 300);

		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   for (int i = 0; i < grenadeBatchSize; i++)
	   {
		   enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
		   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   startX += 1800;

	   for (int i = 0; i < rebelBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new RebelSoldier(startX + i * 120, 300);

		  activeEnemies[enemyCount++] =  enemyList[currentEnemyCount++];

	   }

	   for (int i = 0; i < shieldedBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new ShieldedSoldier(startX + 450 + i * 120, 300);

		  activeEnemies[enemyCount++] =  enemyList[currentEnemyCount++];
	   }
	   
	   //lone paratrooper to learn batchsize
	   enemyList[currentEnemyCount] = new Paratrooper(startX + 900 , 300);

	   int number = enemyList[currentEnemyCount]->getCarriedNumber();
	   activeEnemies[enemyCount++] =enemyList[currentEnemyCount++];

	 
	   for (int i = 0; i < activeEnemies[enemyCount-1]->getEnemy()->getBatchSize(); i++)
	   {
		  enemyList[currentEnemyCount] = new Paratrooper(startX + 900 + i * 120, 300,number);
		  activeEnemies[enemyCount++] =enemyList[currentEnemyCount++];
	   }

	   for (int i = 0; i < grenadeBatchSize; i++)
	   {
		   enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
		   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   startX += 1800;

	   for (int i = 0; i < rebelBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new RebelSoldier(startX + i * 120, 300);

		  activeEnemies[enemyCount++] =  enemyList[currentEnemyCount++];

	   }

	   for (int i = 0; i < shieldedBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new ShieldedSoldier(startX + 450 + i * 120, 300);

		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   for (int i = 0; i < bazookaBatchSize; i++)
	   {
		  enemyList[currentEnemyCount] =  new BazookaSoldier(startX + 900 + i * 120, 300);

		  activeEnemies[enemyCount++] =  enemyList[currentEnemyCount++];
	   }

	   for (int i = 0; i < grenadeBatchSize; i++)
	   {
		   enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
		   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }

	   enemyList[currentEnemyCount] = new flyingTara(biome1 + 100, 128);
	   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

	   enemyList[currentEnemyCount] = new flyingTara(biome1 + 400, 128);
	   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

	   enemyList[currentEnemyCount] = new bradley(biome1 + 600, 100);
	   activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
    }

    //removing dead enemies
    for (int i = 0; i < currentEnemyCount; i++)
    {
	   if (enemyList[i] != nullptr)
	   {
		  if (!enemyList[i]->isAlive())
		  {
			 delete enemyList[i];
			 enemyList[i] = nullptr;
			 activeEnemies[i] = nullptr;
		  }
	   }
    }

    bool allDead = true;

    for (int i = 0; i < currentEnemyCount; i++)
    {
	   if (enemyList[i] != nullptr)
	   {
		  if (enemyList[i]->isAlive())
		  {
			 allDead = false;
			 break;
		  }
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


		  int startX = 900;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }
		  startX += 1800;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }
		  startX += 1800;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }
		  delayActivated = false;
		  batch2spawned = true;

		  enemyList[currentEnemyCount] = new flyingTara(biome2 + 100, 128);
		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

		  enemyList[currentEnemyCount] = new flyingTara(biome2 + 400, 128);
		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

		  enemyList[currentEnemyCount] = new bradley(biome2 + 600, 100);
		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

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



		  int startX = 1200;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  startX += 1800;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  startX += 1800;

		  for (int i = 0; i < rebelBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new RebelSoldier(startX + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < shieldedBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new ShieldedSoldier(startX + 450 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < bazookaBatchSize; i++)
		  {
			 enemyList[currentEnemyCount] = new BazookaSoldier(startX + 900 + i * 120, 300);

			 activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }

		  for (int i = 0; i < grenadeBatchSize; i++)
		  {
			  enemyList[currentEnemyCount] = new GrenadeSoldier(startX + 1350 + i * 120, 300);
			  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
		  }
		  delayActivated = false;
		  batch3spawned = true;
		  enemyList[currentEnemyCount] = new flyingTara(biome3 + 100, 128);
		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];

		  enemyList[currentEnemyCount] = new flyingTara(biome3 + 400, 128);
		  activeEnemies[enemyCount++] = enemyList[currentEnemyCount++];
	   }
    }
}