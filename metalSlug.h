#pragma once
#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "player.h"
#include "menu.h"
#include "Weapons.h"
#include"enemies.h"
#include "HUD.h"
#include "levelManager.h"
#include "collectibles.h"
#include "fusionCompanion.h"
using namespace std;
using namespace sf;


class metalSlug
{
private:
    Player* players[4];
    int currentPlayer;
    RenderWindow window;
    const int cell_size = 64;
    const int height = 14;
    const int width = 110;//should change to 160 and height to 40
    char** lvl;
    Music music;
    Texture wallTex1;
    Sprite wallSprite1;
    Sprite wallSprite2;
    Texture wallTex2;
    Sprite bgSprite1;
    Sprite bgSprite2;
    Texture bgDirt1;
    Texture bgPlains1;
    bool devMode = false;
    int screenOffset = 0;
    int screen_x = 1600;
    int screen_y = 900;
    int offset = 0;
    float MouseX = 0;
    float MouseY = 0;
    //int offset;
    int getScreenOffset(const float player_x, const float player_y, const int width, const int cell_size);
    void drawBackground();
    void drawTiles();
    bool upCollide(float x, float y, float dx, float dy, float width, float height);

    int score = 0;
    HUD hud;
    int vehicleIdx = 0;

    Clock switchClock;
    Clock deathClock;
    bool deathTimerStarted;
    bool gamePaused;
    bool keyPressed;

    Clock grenadeThrow;


    int currentLevel = 1;
    int targetLevelScore = 0;

    levelManager lvlManager;
    bool level2Loaded = false;
    bool level3Loaded = false;

    Explosion** explosions;
    int explosionCount;

    collectible* collectibles[50];
    int collectibleCount = 0;

    bool powSpawned = false;

    Clock collectibleClock;
    Clock switchGunClock;

    Clock enteringVehicleClock;

    fusionCompanion* fc;
    bool fcSpawnable = true;
public:
    void run();
    metalSlug();
    void applyGravity(char** lvl, int cell_size, int height, int width);
    void updateWorld();
    void drawWorld(RenderWindow& window, int offset, bool, int);
    void checkCollisions();
    void bulletCollisionWithEnemy(Player* p, enemies* e);
    void bulletCollisionWithPlayer(Player* p, bullet* b);
    void createLevel(int level);
    void loadBackgroundSprites();
    void playMusic();
    void collisionWithTiles(bullet* b);
    void cleanupExplosions();
    int getSlot();
    void checkForEnteringVehicle();
    void cheeckForVehicleDeath();
    virtual ~metalSlug();

};



void metalSlug::cleanupExplosions()
{
    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr) continue;

        if (explosions[i]->getActive() == false)
        {
            delete explosions[i];
            explosions[i] = nullptr;
        }
    }

}
void metalSlug::playMusic()
{
    //music
    music.openFromFile("Sprites\\Music\\2.ogg");
    music.setVolume(25);
    //music.play();
    music.setLoop(true);
}

int metalSlug::getSlot()
{
    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr)
            return i;
    }
    return -1;
}

void metalSlug::loadBackgroundSprites()
{
    //background sprite
    bgPlains1.loadFromFile("Sprites\\BackgroundSprites\\finalbg.png");
    bgSprite1.setTexture(bgPlains1);


    bgDirt1.loadFromFile("Sprites\\BackgroundSprites\\DirtTile.png");
    bgSprite2.setTexture(bgDirt1);
    bgSprite2.setScale((width * cell_size) / (bgDirt1.getSize().x), (screen_y) / ((bgDirt1.getSize().y)));
    //grass block
    wallTex1.loadFromFile("Sprites/blocks/grass_block_side.png");
    wallSprite1.setTexture(wallTex1);
    //dirt block
    wallTex2.loadFromFile("Sprites/blocks/deepslate_top.png");
    wallSprite2.setTexture(wallTex2);

}


void metalSlug::createLevel(int level)
{
    if (level <= 0) return;

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            lvl[i][j] = 'a';

    if (level == 1)
    {
        for (int j = 0; j < width; j++)
        {
            int h = 11; 

            if (j < 10) h = 11;

            else if (j == 11) h = 10;
            else if (j == 12) h = 9;
            else if (j >= 13 && j <= 20) h = 8; 
            else if (j == 21) h = 9;
            else if (j == 22) h = 10;
            else if (j == 23) h = 11;

            else if (j == 35) h = 12;
            else if (j >= 36 && j <= 42) h = 13; 
            else if (j == 43) h = 12;
            else if (j == 44) h = 11;


            else if (j >= 60 && j <= 85) 
            {  
                if (j == 60 || j == 85) h = 10;
                else if (j == 61 || j == 84) h = 9;
                else if (j == 62 || j == 83) h = 8;
                else if (j == 63 || j == 82) h = 7;
                else h = 6; 
            }

            else if (j >= 90 && j <= 95) h = 9;  
            else if (j >= 100 && j <= 105) h = 12; 
            else h = 11;

            for (int i = h; i < height; i++)
            {
                if (i == height - 1)
                    lvl[i][j] = 'd';
                else if (i == h || i == h + 1)
                    lvl[i][j] = 'g';
                else
                    lvl[i][j] = 'd';
            }
        }
    }
}

metalSlug::metalSlug() : lvl(nullptr), window(VideoMode(1600, 900), "Metal Slug by Talha and Maaz", Style::Close), currentPlayer(0), hud(score), gamePaused(false), keyPressed(false), deathTimerStarted(false)
{
    srand(time(nullptr));

    players[0] = new MarcoRossi();
    players[1] = new Tarma();
    players[2] = new EriKasamoto();
    players[3] = new FiolinaGermi();

    for (int i = 0; i < 4; i++)
    {
        players[i]->activateSpawnProtection();
    }
    window.setFramerateLimit(60);
    lvl = new char* [height];
    for (int i = 0; i < height; i += 1)
    {
        lvl[i] = new char[width] {'\0'};
    }
    explosionCount = 10;
    explosions = new Explosion * [explosionCount];
    for (int i = 0; i < explosionCount; i++)
        explosions[i] = nullptr;

    fc = new fusionCompanion(0, 0);

    offset = 0;
    createLevel(currentLevel);
    loadBackgroundSprites();
    playMusic();

    lvlManager.loadLevel1();
}

void metalSlug::bulletCollisionWithEnemy(Player* p, enemies* e)
{
    bool isShielded = false;
    isShielded = (strCmp(e->getType(), "ShieldedSoldier"));

    float enemy_x = e->getX();
    float enemy_y = e->getY();
    float enemy_width = e->getWidth();
    float enemy_height = e->getHeight();

    for (int i = 0; i < 3; i++)
    {
        if (p->guns[i] == nullptr) continue;

        for (int j = 0; j < p->guns[i]->getAmmo(); j++)
        {
            bullet* b = p->guns[i]->bullets[j];

            if (b == nullptr || !b->getActive() || !b->getFriendly()) continue;

            collisionWithTiles(b);
            if (!b->getActive()) continue;

            float bullet_x = b->getX();
            float bullet_y = b->getY();
            float bullet_height = b->getHeight();
            float bullet_width = b->getWidth();

            bool collided = false;
            if ((bullet_x < enemy_x + enemy_width) && (bullet_x + bullet_width > enemy_x) && (bullet_y + bullet_height > enemy_y) && (bullet_y < enemy_y + enemy_height))
                collided = true;

            bool blocks = false;
            if (isShielded && collided)
            {
                if (((b->getInitialX() > enemy_x + enemy_width / 2 && e->getDirection() == 1)
                    || (b->getInitialX() < enemy_x + enemy_width / 2 && e->getDirection() == 2)) && (b->getInitialY() > enemy_y))
                {
                    blocks = true;
                }
            }

            if (collided)
            {
                if (!blocks)
                    e->takeDamage(b->getDamage(),1);

                if (!e->isAlive())
                {
                    lvlManager.addScore(e);
                }

                int idx = getSlot();
                if (idx == -1)
                {
                    delete explosions[0];
                    explosions[0] = nullptr;
                    idx = 0;
                }
                explosions[idx] = b->setActive(false, lvl, width, height);
            }
        }
    }

    // explosion
    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr || explosions[i]->getActive() == false || explosions[i]->canDamage() == false
            || explosions[i]->getFriendly() == false)continue;

        float expX = explosions[i]->getX();
        float expY = explosions[i]->getY();
        float expRadX = explosions[i]->getRadiusX() * cell_size;
        float expRadY = explosions[i]->getRadiusY() * cell_size;

        float topLeftX = expX - expRadX;
        float topLeftY = expY - expRadY;

        bool overlap = false;
        overlap = (topLeftX < enemy_width + enemy_x) && (expX + expRadX > enemy_x) && (topLeftY < enemy_height + enemy_y)
            && (expY + expRadY > enemy_y);

        if (overlap)
        {
            e->takeDamage(explosions[i]->getDamage(),0);
            if (e->isAlive() == false)
            {
                lvlManager.addScore(e);
            }
        }
    }

    // grenades
    for (int i = 0; i < p->getGrenadeCount(); i++)
    {
        if (p->getGrenade(i) == nullptr)
            continue;
        Grenade* g = p->getGrenade(i);

        if (!(g->getActive() && g->getThrown()))
            continue;
        float greX = g->getX();
        float greY = g->getY();
        float greHeight = g->getHeight();
        float greWidth = g->getWidth();

        bool collided = false;
        if ((greX < enemy_x + enemy_width) && (greX + greWidth > enemy_x) && (greY + greHeight > enemy_y) && (greY < enemy_y + enemy_height))
            collided = true;

        if (collided)
        {
            int idx = getSlot();
            if (idx == -1)
            {
                delete explosions[0];
                explosions[0] = nullptr;
                idx = 0;
            }
            explosions[idx] = g->setActive(false, lvl, width, height);
        }
    }
}

void metalSlug::bulletCollisionWithPlayer(Player* p, bullet* b)
{
    if (b == nullptr || !b->getActive()) return;

    float player_x = p->getX();
    float player_y = p->getY();
    float player_width = p->getWidth();
    float player_height = p->getHeight();
    float bullet_x = b->getX();
    float bullet_y = b->getY();
    float bullet_width = b->getWidth();
    float bullet_height = b->getHeight();

    bool collided = false;
    if ((bullet_x < player_x + player_width) && (bullet_x + bullet_width > player_x) && (bullet_y + bullet_height > player_y) && (bullet_y < player_y + player_height))
        collided = true;

    if (collided)
    {

        int damage = b->getDamage();
        p->takeDamage(damage);
        int idx = getSlot();
        if (idx == -1)
        {
            delete explosions[0];
            explosions[0] = nullptr;
            idx = 0;
        }
        explosions[idx] = b->setActive(false, lvl, width, height);
    }
}

void metalSlug::checkCollisions()
{
    Player* p = players[currentPlayer];
    if (p->isAlive() == false) return;

    // explosion checks
    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr || explosions[i]->getActive() == false || explosions[i]->canDamage() == false
            || explosions[i]->getFriendly() == true) continue;

        float expX = explosions[i]->getX();
        float expY = explosions[i]->getY();
        float expRadX = explosions[i]->getRadiusX() * cell_size;
        float expRadY = explosions[i]->getRadiusY() * cell_size;

        float LeftX = expX - expRadX;
        float topY = expY - expRadY;

        bool overlap = false;
        overlap = (LeftX < p->getWidth() + p->getX()) && (expX + expRadX > p->getX()) && (topY < p->getHeight() + p->getY())
            && (expY + expRadY > p->getY());

        if (overlap)
        {
            p->takeDamage(explosions[i]->getDamage());
        }
    }

    for (int i = 0; i < 3; i++)
    {
        if (p->guns[i] != nullptr)
        {
            for (int j = 0; j < p->guns[i]->getAmmo(); j++)
            {
                if (p->guns[i]->bullets[j] != nullptr && p->guns[i]->bullets[j]->getActive())
                {
                    collisionWithTiles(p->guns[i]->bullets[j]);
                }
            }
        }
    }

    // grenades against tiles
    for (int i = 0; i < p->getGrenadeCount(); i++)
    {
        if (p->getGrenade(i) != nullptr)
        {
            Grenade* g = p->getGrenade(i);
            if (!(g->getActive() && g->getThrown()))
                continue;
            collisionWithTiles(g);
        }
    }

    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {
        if (lvlManager.getEnemies()[i] == nullptr) continue;
        if (lvlManager.getEnemies()[i]->isAlive() == false) continue;
        bulletCollisionWithEnemy(p, lvlManager.getEnemies()[i]);
        
        if (fc->getActive() == true)
        {
            bulletCollisionWithEnemy(fc, lvlManager.getEnemies()[i]);
        }

        fireArms* enemy_gun = lvlManager.getEnemies()[i]->getWeapon();

        if (enemy_gun != nullptr)
        {
            for (int j = 0; j < enemy_gun->getAmmo(); j++)
            {
                collisionWithTiles(enemy_gun->bullets[j]);
                bulletCollisionWithPlayer(p, enemy_gun->bullets[j]);
            }
        }

        // enemy grenades
        for (int j = 0; j < lvlManager.getEnemies()[i]->getGrenadeCount(); j++)
        {
            Grenade* g = lvlManager.getEnemies()[i]->getGrenades(j);

            if (g == nullptr || !g->getActive() || !g->getThrown()) continue;
            collisionWithTiles(g);
            bulletCollisionWithPlayer(p, g);
        }


        //collision against players - for knife and for mummy/zombie
        enemies* e = lvlManager.getEnemies()[i];
        float enemy_x = e->getX();
        float enemy_y = e->getY();
        float enemy_width = e->getWidth();
        float enemy_height = e->getHeight();
        float player_x = p->getX();
        float player_y = p->getY();
        float player_width = p->getWidth();
        float player_height = p->getHeight();
        bool collided = false;

        if ((player_x < enemy_x + enemy_width) && (player_x + player_width > enemy_x) && (player_y + player_height > enemy_y) && (player_y < enemy_y + enemy_height))
            collided = true;
        if(collided)
        {
            p->setStatus(e->getStatusEffect());

            if (p->getKnifing())
            {
                e->takeDamage(2);
            }


        }

    }
}

void metalSlug::collisionWithTiles(bullet* b)
{

    if (b == nullptr || b->getActive() == false)
        return;


    float bX = b->getX();
    float bY = b->getY();
    float bWidth = b->getWidth();
    float bHeight = b->getHeight();


    if (bX < 0 || bX + bWidth>width * cell_size || bY<0 || bY + bHeight>height * cell_size)
    {
        b->setActive(false, lvl, width, height);
        return;
    }

    char leftTop = lvl[int(bY / cell_size)][int(bX / cell_size)];
    char rightTop = lvl[int(bY / cell_size)][int((bX + bWidth) / cell_size)];
    char leftBot = lvl[int((bY + bHeight) / cell_size)][int(bX / cell_size)];
    char rightBot = lvl[int((bY + bHeight) / cell_size)][int((bX + bWidth) / cell_size)];
    bool collide = false;
    if (leftTop != 'a' || rightTop != 'a' || leftBot != 'a' || rightBot != 'a')
        collide = true;

    /*    bool collide = false;

        if (bY + bHeight / 2 > height * cell_size || bY + bHeight / 2 < 0 || bX + bWidth / 2 < 0 || bX + bWidth / 2 > width * cell_size)
        {
            b->setActive(false, lvl, width, height);
            return;
        }
        char middle = lvl[int((bY + bHeight / 2) / cell_size)][int((bX + bWidth / 2) / cell_size)];

        if ( middle!= 'a')
            collide = true;*/


    if (collide)
    {
        int idx = getSlot();
        if (idx == -1)
        {
            delete explosions[0];
            explosions[0] = nullptr;
            idx = 0;
        }
        explosions[idx] = b->setActive(false, lvl, width, height);
    }

}


void metalSlug::cheeckForVehicleDeath()
{
    if (!players[currentPlayer]->isVehicle())
        return;

    if (players[currentPlayer]->isAlive())
        return;




    players[currentPlayer] = players[currentPlayer]->returnPassenger();




}

void metalSlug::applyGravity(char** lvl, int cell_size, int height, int width)
{
    players[currentPlayer]->gravity(lvl, cell_size, height, width);

    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i] == nullptr || collectibles[i]->isActive() == false) continue;

        collectibles[i]->gravity(lvl, cell_size, width, height);
    }
    for (int i = 0; i < lvlManager.getVehicleCount(); i++)
    {

        playerVehicles* p = lvlManager.getVehicle(i);
        if (p == nullptr || !p->isAlive())
            continue;
        p->gravity(lvl, cell_size, height, width);
    }
    
}
void metalSlug::updateWorld()
{
    cheeckForVehicleDeath();
    for (int i = 0; i < lvlManager.getVehicleCount(); i++)
    {

        playerVehicles* p = lvlManager.getVehicle(i);
        if (p == nullptr || !p->isAlive() || !p->occupied())
            continue;

        p->update(MouseX, MouseY, offset);
        p->updateBulltes();
        p->updateGrenades();
     
    }

    players[currentPlayer]->update(MouseX, MouseY, offset);

    Player* p = players[currentPlayer];
    p->updateBulltes();
    p->updateGrenades();

    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {
        if (lvlManager.getEnemies()[i] == nullptr || !lvlManager.getEnemies()[i]->isAlive()) continue;
        if (p->isAlive())
        {
            lvlManager.getEnemies()[i]->update(p->getX() + p->getWidth() / 2, p->getY() + p->getHeight() / 2, lvl, cell_size);
        }
        else
        {
            lvlManager.getEnemies()[i]->gravity(lvl, cell_size, height, width);
        }
    }

    if (devMode)
    {
        for (int i = 0; i < 4; i++)
        {
            if (players[i]->isAlive() == false)
            {
                players[i]->setAlive();
                players[i]->activateSpawnProtection();
            }
            players[i]->setDevMode(true);
        }

        players[currentPlayer]->setAlive();
        if (players[currentPlayer]->getWeapon() != nullptr)
        {
            players[currentPlayer]->getWeapon()->setDevMode(true);
        }
    }
    else
    {
        for (int i = 0; i < 4; i++)
        {
            players[i]->setDevMode(false);
            if (players[i]->getWeapon() != nullptr)
                players[i]->getWeapon()->setDevMode(false);
        }
    }

    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr || explosions[i]->getActive() == false) continue;
        explosions[i]->update();
    }

    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i] == nullptr) continue;

        char* type = collectibles[i]->getType();
        if (strCmp("POW", type))
        {
            collectibles[i]->update(players[currentPlayer]->getX(), players[currentPlayer]->getY());
        }
    }

    checkCollisions();

    lvlManager.spawnEnemyFromPara();

    int currentAmmo = 0;
    char* wType = (char*)"Pistol"; 

    if (p->getWeapon() != nullptr)
    {
        wType = p->getWeapon()->weaponType;
        if (strCmp(wType, (char*)"Pistol"))
        {
            currentAmmo = 2000;
        }
        else
        {
            currentAmmo = p->getWeapon()->ammoCount;
        }
    }

    hud.update(p->getHp(), currentAmmo, currentPlayer, players, wType, p->getRemainingGrenades());

    if (fc->getActive() == true)
    {
        if (fc->hasExpired())
        {
            fc->setActive(false);
        }
        else
        {
            fc->gravity(lvl, cell_size, height, width);
            fc->update(players[currentPlayer]->getX(), players[currentPlayer]->getY(), offset);
            fc->updateBulltes();
            int enemyCount = lvlManager.getEnemyCount();
            enemies** enemy = lvlManager.getEnemies();

            fc->shoot(enemyCount, enemy, offset);
        }
    }
}

void metalSlug::checkForEnteringVehicle()
{
    for (int i = 0; i < lvlManager.getVehicleCount(); i++)
    {
        playerVehicles* p;
        p = lvlManager.getVehicle(i);
        if (p == nullptr || !p->isAlive())
            continue;
        
        float distX = p->getX() - players[currentPlayer]->getX();

        float distY = p->getY() -players[currentPlayer]->getY();

        float dist = sqrt(distX * distX + distY * distY);


        if (dist > 200)
            continue;

        Player* temp = p;
        p->enterVehicle(players[currentPlayer]);
        players[currentPlayer] = temp;
        vehicleIdx = i;
       // players[currentPlayer]->


    }
}

void metalSlug::drawWorld(RenderWindow& window, int offset, bool gamePaused, int level)
{
    drawBackground();
    drawTiles();

    if (players[currentPlayer]->isAlive())
    {
        players[currentPlayer]->draw(window, offset);
        players[currentPlayer]->drawBullets(window, offset);
        players[currentPlayer]->drawGrenades(window, offset);
    }
    // enemies
    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {
        if (lvlManager.getEnemies()[i] == nullptr) continue;
        if (!lvlManager.getEnemies()[i]->isAlive()) continue;
        lvlManager.getEnemies()[i]->draw(window, offset);
    }
    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr || explosions[i]->getActive() == false)continue;
        explosions[i]->draw(window, offset);
    }

    for (int i = 0; i < lvlManager.getVehicleCount(); i++)
    {
        playerVehicles* p;
        p = lvlManager.getVehicle(i);
        if (p == nullptr || !p->isAlive())
            continue;
        p->draw(window, offset);


    }

    hud.draw(window);
    if (gamePaused)
    {
        hud.drawPaused(window);
    }
    if (currentLevel == 1)
    {
        hud.drawLevel1(window);
    }
    else if (currentLevel == 2)
    {
        hud.drawLevel2(window);
    }
    else if (currentLevel == 3)
    {
        hud.drawLevel3(window);
    }

    if (devMode)
    {
        hud.devModeDraw(window);
    }

    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i] == nullptr) continue;
        collectibles[i]->draw(window, offset);
    }

    if(fc->getActive()==true)
    {
        fc->draw(window, offset);
        fc->drawBullets(window, offset);
    }
}

void metalSlug::run()
{


    int currentMenu = 1; //1 for survival, 2 for campaign, 3 for exit
    currentPlayer = 2; //0 for marcoRossi, 1 for tarma, 2 for eriKasamotom, 3 for fiolinaGermi
    menu(window, currentMenu);
    if (currentMenu == 3) return;
    else if (currentMenu == 1)
    {
        survivalMenu(window, currentPlayer);
    }
    Clock knifingtimer;
    knifingtimer.restart();



    Event ev;
    bool firstThrow = true;

    while (window.isOpen())
    {
        bool shoot = 0;
        players[currentPlayer]->setKnifing(0);

        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
            {
                window.close();
            }
            if (ev.type == Event::MouseMoved)
            {
                MouseX = ev.mouseMove.x;
                MouseY = ev.mouseMove.y;
            }

            if (ev.type == Event::KeyPressed)
            {
                if (ev.key.code == Keyboard::P)
                {
                    if (!keyPressed)
                    {
                        gamePaused = !gamePaused;
                        keyPressed = true;
                    }
                }
                if (ev.key.code == Keyboard::BackSlash)
                {
                  
                    if (devMode) devMode = false;
                    else devMode = true;

                    for (int i = 0; i < 4; i++)
                    {
                        if (players[i]->getWeapon() != nullptr)
                        {
                            players[i]->getWeapon()->setDevMode(devMode);
                        }
                    }
                }
            }
        }

        keyPressed = false;
        if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();
        if (!gamePaused)
        {
            int deadCount = 0;
            for (int i = 0; i < 4; i++)
            {
                if (!players[i]->isAlive())
                    deadCount++;
            }

            if (deadCount == 4)
            {
                int choice = 1;
                gameOverMenu(window, choice);

                if (choice == 1)
                {
                    window.close();
                    metalSlug game2;
                    game2.run();
                    return;
                }
                else
                {
                    window.close();
                    return;
                }
            }

            if (!players[currentPlayer]->isAlive())
            {
                if (!deathTimerStarted)
                {
                    deathClock.restart();
                    deathTimerStarted = true;
                }
                if (deathClock.getElapsedTime().asSeconds() > 1.5f)
                {
                    int attempts = 0;

                    do
                    {
                        currentPlayer++;
                        if (currentPlayer >= 4)
                            currentPlayer = 0;

                        attempts++;
                    } while (!players[currentPlayer]->isAlive() && attempts < 4);
                    deathTimerStarted = false;
                }

                applyGravity(lvl, cell_size, height, width);
                offset = getScreenOffset(players[currentPlayer]->getX(), players[currentPlayer]->getY(), width, cell_size);
                updateWorld();

                window.clear();
                drawWorld(window, offset, gamePaused, currentLevel);
                window.display();

                continue;
            }
            if (Keyboard::isKeyPressed(Keyboard::D))
            {
                players[currentPlayer]->moveRight(width, cell_size, lvl, height);
                //fc copies movement
                if (fc->getActive())
                {
                    fc->moveRight(width, cell_size, lvl, height);
                    fc->setDirection(1);
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::A))
            {
                players[currentPlayer]->moveLeft(width, cell_size, lvl, height);
                //fc copies movement
                if (fc->getActive())
                {
                    fc->moveLeft(width, cell_size, lvl, height);
                    fc->setDirection(2);
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::Space))
            {
                players[currentPlayer]->jump();
                //fc copies movement
                if (fc->getActive())
                {
                    fc->jump();
                }
            }
            if (Mouse::isButtonPressed(Mouse::Left))
            {
                if (players[currentPlayer]->getStatus() == 'M')
                    shoot = false;
                else
                shoot = true;

            }
            if (Keyboard::isKeyPressed(Keyboard::K))
            {
                if (!players[currentPlayer]->isVehicle() && knifingtimer.getElapsedTime().asSeconds() > 0.5f)
                {
                    players[currentPlayer]->setKnifing(1);
                    knifingtimer.restart();
                }
                else
                {
                    players[currentPlayer]->setKnifing(0);
                }

            }
            if (Keyboard::isKeyPressed(Keyboard::C))
            {


                if (switchGunClock.getElapsedTime().asSeconds() > 0.3f && !players[currentPlayer]->isVehicle())
                {
                    players[currentPlayer]->switchGun();
                    switchGunClock.restart();
                }
            }

            if (Keyboard::isKeyPressed(Keyboard::Tab))
            {
                if (fc->getActive() == false && fcSpawnable)
                {
                    fc->setActive(true);
                    fc->resetTimer();

                    if (players[currentPlayer]->getDirection() == 1)
                    {
                        fc->setX(players[currentPlayer]->getX() - 100);
                    }
                    else if (players[currentPlayer]->getDirection() == 2)
                    {
                        fc->setX(players[currentPlayer]->getX() + 100);
                    }
                    fc->setY(players[currentPlayer]->getY());
                    fcSpawnable = false;
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::F))
            {
                if (collectibleClock.getElapsedTime().asSeconds() > 0.4)
                {
                    //to check if there is pow close, if yes , then free him

                    for (int i = 0; i < collectibleCount; i++)
                    {
                        if (collectibles[i] == nullptr || collectibles[i]->isActive() == false) continue;

                        char* type = collectibles[i]->getType();
                        if (strCmp(type, "POW"))
                        {
                            //pow

                            if (collectibles[i]->isInRange(players[currentPlayer]->getX(), players[currentPlayer]->getY()))
                            {
                                //spawn new supplyCrate dropped bvy the pow
                                if (collectibleCount < 48)
                                {
                                    collectibles[collectibleCount] = new supplyCrate(players[currentPlayer]->getX(), players[currentPlayer]->getY());
                                    collectibleCount++;
                                }
                                collectibles[i]->setActive(false);

                                collectibleClock.restart();
                                break;
                            }
                        }
                        else if (strCmp(type, "crate"))
                        {
                            //suply crate
                            if (collectibles[i]->isInRange(players[currentPlayer]->getX(), players[currentPlayer]->getY()))
                            {
                                Player* p = players[currentPlayer];
                                supplyCrate* crate = (supplyCrate*)collectibles[i];
                                char* newWeapon = crate->getWeaponType();
                                int newAmmo = crate->getAmmo();
                                int count = crate->getGrenadeCount();

                                int existinIdx = -1;
                                for (int j = 0; j < p->getGunCount(); j++)//to see if the new picked up gun is already in the inventory of the player, if yes the add ammo to it otherwise add the gun to inventory
                                {
                                    if (strCmp(p->guns[j]->weaponType, newWeapon))
                                    {
                                        existinIdx = j;
                                        break;
                                    }
                                }

                                if (existinIdx != -1)
                                {
                                    p->guns[existinIdx]->ammoCount += newAmmo;
                                    p->weapon = p->guns[existinIdx];
                                }
                                else if (existinIdx == -1 && p->getGunCount()<5)
                                {   
                                    int slot = p->getGunCount();
                                    if (strCmp(newWeapon, "HMG"))
                                    {
                                        p->guns[slot] = new HMG(false);
                                    }
                                    else if (strCmp(newWeapon, "RocketLauncher"))
                                    {
                                        p->guns[slot] = new RocketLauncher(false);
                                    }

                                    if (p->guns[slot] != nullptr)
                                    {
                                        p->guns[slot]->ammoCount = newAmmo;
                                        p->setGunCount(slot + 1);
                                        p->weapon = p->guns[slot];
                                    }
                                }
                                players[currentPlayer]->addGrenades(count);
                                collectibles[i]->setActive(false);

                                collectibleClock.restart();
                                break;
                            }
                        }

                    }
                }
            }

            if (Keyboard::isKeyPressed(Keyboard::E))
            {
                if (enteringVehicleClock.getElapsedTime().asSeconds() > 1 && !players[currentPlayer]->isVehicle())
                {
                    checkForEnteringVehicle();
                    enteringVehicleClock.restart();
                }
                if (enteringVehicleClock.getElapsedTime().asSeconds() > 1 && players[currentPlayer]->isVehicle())
                {
                    players[currentPlayer] = players[currentPlayer]->returnPassenger();
                    enteringVehicleClock.restart();
                }



            }
            if (Keyboard::isKeyPressed(Keyboard::Z))
            {
                if (switchClock.getElapsedTime().asSeconds() > 0.5f && !players[currentPlayer]->isVehicle())
                {
                    int attempts = 0;

                    do
                    {
                        currentPlayer++;
                        if (currentPlayer >= 4)
                            currentPlayer = 0;

                        attempts++;
                    } while (!players[currentPlayer]->isAlive() && attempts < 4);

                    switchClock.restart();
                }
            }

            if (lvlManager.isLevelComplete())
            {
                if (currentLevel == 1 && powSpawned==false)
                {
                    level2Loaded = true;
                    currentLevel = 2;

                    for (int i = 0; i < 4; i++)
                    {
                        players[i]->setX(64);
                        players[i]->setY(120);
                        players[i]->setAlive();
                    }

                    int groundY = 100;
                    collectibles[collectibleCount++] = new POW(1700, groundY);
                    collectibles[collectibleCount++] = new POW(2950, groundY);
                    collectibles[collectibleCount++] = new POW(4000, groundY);
                    powSpawned = true;
                    fcSpawnable = true;
                }
                else if (currentLevel == 2)
                {
                    level3Loaded = true;
                    currentLevel = 3;
                    fcSpawnable = true;
                }
            }
            if (currentLevel == 2)
            {
                lvlManager.loadLevel2();
            }
            if (currentLevel == 3)
            {
                //lvlManager.loadLevel3();
            }

            if (Keyboard::isKeyPressed(Keyboard::G))
            {
                if ((grenadeThrow.getElapsedTime().asSeconds() > 2 || firstThrow == true)&& !players[currentPlayer]->isVehicle()
                    && !(players[currentPlayer]->getStatus() == 'M'))
                {
                    grenadeThrow.restart();
                    players[currentPlayer]->throwGrenade();
                    firstThrow = false;
                }

            }

            if (shoot)
            {
                players[currentPlayer]->shootBullets();
            }
            applyGravity(lvl, cell_size, height, width);
            offset = getScreenOffset(players[currentPlayer]->getX(), players[currentPlayer]->getY(), width, cell_size);

            updateWorld();
            cleanupExplosions();
        }

        score = lvlManager.getCurrentScore();
        window.clear();
        drawWorld(window, offset, gamePaused, currentLevel);
        window.display();
    }
}

int metalSlug::getScreenOffset(const float player_x, const float player_y, const int width, const int cell_size)
{
    static float offset = 0;
    //keep track of offset
    int playerCol = player_x;
    //track everything in pixels not columns

    if (playerCol < (screen_x) / 2.0f)
        offset = 0;


    //center around player
    float sightDist = 2;
    //controls how far ahead player can see once it starts moving
    int deltaOffset = playerCol - (screen_x) / sightDist;

    if (deltaOffset < 0)
        deltaOffset = 0;
    //clamping

    if (deltaOffset + screen_x > width * cell_size)
        deltaOffset = width * cell_size - (screen_x);


    deltaOffset = deltaOffset - offset;

    offset += (deltaOffset) * 0.1f;

    return (int)offset;

}

void metalSlug::drawTiles()
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j + offset / cell_size > width) //not sure this is necessary (will look into it later)
                continue;
            if (lvl[i][j + offset / cell_size] == 'g')
            {
                wallSprite1.setPosition(j * cell_size - offset % cell_size, i * cell_size);
                window.draw(wallSprite1);
            }
            else if (lvl[i][j + offset / cell_size] == 'd')
            {

                wallSprite2.setPosition(j * cell_size - offset % cell_size, i * cell_size);
                window.draw(wallSprite2);

            }

        }
    }


}

void metalSlug::drawBackground()
{
    bgSprite1.setPosition(0, 0);
    IntRect visibleBg(offset * 0.5f, 0, screen_x, screen_y);
    bgSprite1.setTextureRect(visibleBg);
    window.draw(bgSprite1);
}

bool metalSlug::upCollide(float x, float y, float dx, float dy, float width, float height)
{

    //dy has to be negative here otherwise upcollision is useless
    if (dy >= 0)
        return 0;

    float finalY = y + dy;


    if (y + dy < 0)
        dy = 0;
    //bound for height

    //find all relevant tiles (indexes)
    int topLeftX = x / cell_size;


    int topRightX = (x + width) / cell_size;


    for (int i = topLeftX; i <= topRightX; i++)
    {
        if (lvl[(int)(finalY / cell_size)][i] == 'a')
            continue;
        //lower edge of block
        float bx = i * cell_size;
        float byD = (int)(finalY / cell_size) * cell_size + cell_size;//move down by one unit size
        float by = (int)(finalY / cell_size) * cell_size;

        //add cellSize to bx for right corner of block
        float bxR = (bx + cell_size);


        bool overlap = (x < bxR) && (x + width > bx) && (finalY < byD) && (finalY + height > by);

        if (overlap)
        {
            return 1;
        }




    }
    return 0;
}

metalSlug::~metalSlug() {
    for (int i = 0; i < height; i++)
    {

        delete[] lvl[i];
        
    }
    delete[] lvl;

    for (int i = 0; i < 4; i++)
    {
        if(!players[i]->isVehicle())
        delete players[i];
    }

    for (int i = 0; i < explosionCount; i++)
    {
        if (explosions[i] == nullptr)
            continue;
        delete explosions[i];
    }
    delete[] explosions;

    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i] == nullptr)
            continue;

        delete collectibles[i];
    }

}
