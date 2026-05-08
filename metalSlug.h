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

    Clock switchClock;
    Clock deathClock;
    bool deathTimerStarted;
    bool gamePaused;
    bool keyPressed;

    int currentLevel = 1;
    int targetLevelScore = 0;

    levelManager lvlManager;
    bool level2Loaded = false;
    bool level3Loaded = false;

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
};

void metalSlug::playMusic()
{
    //music
    music.openFromFile("Sprites\\Music\\2.ogg");
    music.setVolume(25);
    //music.play();
    music.setLoop(true);
}

void metalSlug::loadBackgroundSprites()
{
    //background sprite
    bgPlains1.loadFromFile("Sprites\\BackgroundSprites\\Plain1.png");
    bgSprite1.setTexture(bgPlains1);
    bgSprite1.setScale((width * cell_size) / (bgPlains1.getSize().x), (screen_y / 2) / ((bgPlains1.getSize().y)));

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

        for (int i = 0; i < width; i++)
        {
            lvl[height - 2][i] = 'g';
            lvl[height - 1][i] = 'd';
        }

        for (int i = 0; i < width; i++)
        {
            // ground floor

            lvl[height - 2][i] = 'g';
            lvl[height - 3][i] = 'g';
            lvl[height - 1][i] = 'd';
        }
        lvl[height - 4][23] = 'g';
        // wall to walk into from the right
        for (int j = height - 3; j < height - 2; j++)
            lvl[j][20] = 'g';

        // wall to walk into from the left
        for (int j = height - 3; j < height - 2; j++)
            lvl[j][30] = 'g';

        // gap between walls - player should be able to walk through
        // walls at 20 and 30 with open space between them
    }
}
metalSlug::metalSlug() : lvl(nullptr), window(VideoMode(1600, 900), "Metal Slug by Talha and Maaz", Style::Close), currentPlayer(0), hud(score), gamePaused(false), keyPressed(false), deathTimerStarted(false)
{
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

    Pistol* gunPistol = p->getPistol();
    for (int i = 0; i < 25; i++)
    {   
        bullet* b = gunPistol->bullets[i];
        if (b == nullptr || !b->getActive() || !b->getFriendly()) continue;

        float bullet_x = b->getX();
        float bullet_y = b->getY();
        float bullet_height = b->getHeight();
        float bullet_width = b->getWidth();

        bool collided = false;
        if ((bullet_x < enemy_x + enemy_width) && (bullet_x + bullet_width > enemy_x) && (bullet_y + bullet_height > enemy_y) && (bullet_y < enemy_y + enemy_height))
            collided = true;


        if (isShielded && collided)
        {
            if (((b->getInitialX() > enemy_x+enemy_width/2 && e->getDirection() == 1)
                || (b->getInitialX() < enemy_x+enemy_width/2 && e->getDirection() == 2)) && (b->getInitialY() > enemy_y))
            {
 
                collided=false;
                


            }
        }

        if (collided)
        {
            e->takeDamage(b->getDamage());

            if (!e->isAlive())// if enemy is dead than, add score 
            {
                lvlManager.addScore(e);
            }
            b->setActive(false,lvl,width,height);
        }
        
    }
    // add later on for more guns - we can just change to weapons and use thru virtual funcs

    fireArms* weapon = p->getWeapon();
    if (weapon == nullptr)
        return;
    for (int i = 0; i < weapon->getAmmo(); i++)
    {
        bullet* b = weapon->bullets[i];
        if (b == nullptr || !b->getActive() || !b->getFriendly()) continue;

        float bullet_x = b->getX();
        float bullet_y = b->getY();
        float bullet_height = b->getHeight();
        float bullet_width = b->getWidth();

        bool collided = false;
        if ((bullet_x < enemy_x + enemy_width) && (bullet_x + bullet_width > enemy_x) && (bullet_y + bullet_height > enemy_y) && (bullet_y < enemy_y + enemy_height))
            collided = true;

        if (isShielded)
        {
            if (((b->getInitialX() > enemy_x && e->getDirection() == 1)
                || (b->getInitialX() < enemy_x && e->getDirection() == 2)) && (b->getInitialY() > enemy_y))
            {
                if(collided)
                    b->setActive(false, lvl, width, height);//explosion for rpg 

                collided = false;
            }
        }
        if (collided)
        {
            e->takeDamage(b->getDamage());
            if (!e->isAlive())
            {
                lvlManager.addScore(e);// to update the score accordingly depending on the enemy killed
            }
            b->setActive(false, lvl, width, height);//explosion for rpg 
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
        b->setActive(false,lvl,width,height);
    }
}

void metalSlug::checkCollisions()
{
    Player* p = players[currentPlayer];
    if (p->isAlive() == false) return;

    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {   
        if (lvlManager.getEnemies()[i] == nullptr) continue;

        if (lvlManager.getEnemies()[i]->isAlive() == false) continue;


        bulletCollisionWithEnemy(p, lvlManager.getEnemies()[i]);

        fireArms* enemy_gun = lvlManager.getEnemies()[i]->getWeapon();

        if (enemy_gun == nullptr) continue;

        for (int j = 0; j < enemy_gun->getAmmo(); j++)
        {
            bulletCollisionWithPlayer(p, enemy_gun->bullets[j]);
        }
    }
}

void metalSlug::applyGravity(char** lvl, int cell_size, int height, int width)
{
    players[currentPlayer]->gravity(lvl, cell_size, height, width);
}

void metalSlug::updateWorld()
{

    players[currentPlayer]->update(MouseX,MouseY,offset);

    Player* p = players[currentPlayer];
    p->updateBulltes();
    p->drawAndUpdateGrenade(window,offset);

    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {   
        if (lvlManager.getEnemies()[i] == nullptr)continue;
        if (p->isAlive())
        {
            lvlManager.getEnemies()[i]->update(p->getX()+p->getWidth()/2, p->getY() + p->getHeight() / 2, lvl, cell_size);
        }
        else
        {
            lvlManager.getEnemies()[i]->gravity(lvl, cell_size);
        }

    }
    if (devMode)
    {
        for (int i = 0; i < 4; i++)
        {
            if (players[i]->isAlive() == false)
            {
                players[i]->setAlive();
                players[currentPlayer]->activateSpawnProtection();
            }

            players[i]->setDevMode(true);
        }

        for (int i = 0; i < 4; i++)
        {
            players[currentPlayer]->setAlive();
            players[currentPlayer]->activateSpawnProtection();
            if (players[currentPlayer]->getWeapon() == nullptr)continue;
            players[currentPlayer]->getWeapon()->setDevMode(true);
        }
    }
    checkCollisions();
    hud.update(p->getHp(), p->getPistol()->ammoCount, currentPlayer, players);
}

void metalSlug::drawWorld(RenderWindow& window, int offset, bool gamePaused, int level)
{
    drawBackground();
    drawTiles();

    if (players[currentPlayer]->isAlive())
    {
        players[currentPlayer]->draw(window, offset);
        players[currentPlayer]->drawBullets(window, offset);
    }
    // enemies
    for (int i = 0; i < lvlManager.getEnemyCount(); i++)
    {   
        if (lvlManager.getEnemies()[i] == nullptr) continue;
        if (!lvlManager.getEnemies()[i]->isAlive()) continue;
        lvlManager.getEnemies()[i]->draw(window, offset);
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
    Event ev;
    
    while (window.isOpen())
    {
        bool shoot = 0;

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

            if(ev.type == Event::KeyPressed)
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
                    } 
                    while (!players[currentPlayer]->isAlive() && attempts < 4);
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
            }
            if (Keyboard::isKeyPressed(Keyboard::A))
            {
                players[currentPlayer]->moveLeft(width, cell_size, lvl, height);
            }
            if (Keyboard::isKeyPressed(Keyboard::Space))
            {
                players[currentPlayer]->jump();
            }
            if (Mouse::isButtonPressed(Mouse::Left))
            {
                shoot = true;
            }
            if (Keyboard::isKeyPressed(Keyboard::Z))
            {
                if (switchClock.getElapsedTime().asSeconds() > 0.5f)
                {
                    int attempts = 0;

                    do 
                    {
                        currentPlayer++;
                        if (currentPlayer >= 4)
                            currentPlayer = 0;

                        attempts++;
                    } 
                    while (!players[currentPlayer]->isAlive() && attempts < 4);

                    switchClock.restart();
                }
            }
            
            if (lvlManager.isLevelComplete())
            {
                if (currentLevel == 1)
                {
                    level2Loaded = true;
                    currentLevel = 2;
                }
                else if (currentLevel == 2)
                {
                    level3Loaded = true;
                    currentLevel = 3;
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
            if (shoot)
            {
                players[currentPlayer]->shootBullets();
            }
            applyGravity(lvl, cell_size, height, width);
            offset = getScreenOffset(players[currentPlayer]->getX(), players[currentPlayer]->getY(), width, cell_size);
            updateWorld();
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
                wallSprite1.setPosition(j * cell_size-offset%cell_size, i * cell_size);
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

    bgSprite2.setPosition(0, screen_y / 2);
    window.draw(bgSprite2);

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

