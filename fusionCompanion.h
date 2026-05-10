#pragma once
#include "player.h"
#include "enemies.h"

class fusionCompanion : public Player
{
private:
    Sprite fcSprite;
    Texture fcRight;
    Texture fcLeft;
    Clock activatedTime;
    bool active;
public:
    fusionCompanion(float xx, float yy) : Player(xx, yy), active(false)
    {
        fcRight.loadFromFile("Sprites\\fc\\fcRight.png");
        fcLeft.loadFromFile("Sprites\\fc\\fcLeft.png");
        hp = 50;
        speed = 3;
        jumpStrength = 12;//a bit higher than the normal player so it can jump higher and easily

        pWidth = fcRight.getSize().x * 0.2f;
        pHeight = fcRight.getSize().y * 0.2f;
        fcSprite.setTexture(fcRight);

    }

    bool getActive() { return active; }
    void setActive(bool val) { active = val; }
    void setDirection(int dir) { direction = dir; }
    void resetTimer() { activatedTime.restart(); }
    bool hasExpired()
    {
        if (activatedTime.getElapsedTime().asSeconds() > 30.0f)
            return true;
        else return false;
    }

    void draw(RenderWindow& window, int offset)
    {
        if (!active)return;
        fcSprite.setPosition(x - offset, y);
        fcSprite.setScale(0.2f, 0.2f);
        window.draw(fcSprite);
    }

    void shoot(int enemyCount, enemies** activeEnemies, int offset)
    {
        if (!active) return;
        if (enemyCount == 0) return;

        enemies* nearestEnemy = nullptr;
        float closest = 10000000;
        int nearestIndex = -1;

        for (int i = 0; i < enemyCount; i++)
        {
            if (activeEnemies[i] == nullptr || activeEnemies[i]->isAlive() == false) continue;

            float distanceX = x - activeEnemies[i]->getX();
            float distanceY = y - activeEnemies[i]->getY();
            float distance = sqrt(distanceX * distanceX + distanceY * distanceY);

            if (distance < closest && distance < 800)
            {
                closest = distance;
                nearestEnemy = activeEnemies[i];
                nearestIndex = i;
            }
        }

        if (nearestEnemy == nullptr || nearestIndex == -1) return;


        float targetX = nearestEnemy->getX() + nearestEnemy->getWidth() / 2;
        float targetY = nearestEnemy->getY() + nearestEnemy->getHeight() / 2;

        float run = (x + pWidth / 2) - targetX;
        float rise = (y + pHeight / 2) - targetY;

        if (run == 0)
            run = 1;



        if (rise < 0)
            rise = 0;

        float angle = atan2(rise, run);
        degrees = angle * (180.0f / 3.1415927);

        if (degrees < 90)
            direction = 2; 
        else
            direction = 1; 

        if (direction == 1) fcSprite.setTexture(fcRight);
        else fcSprite.setTexture(fcLeft);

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

        shootBullets();
    }

    void update(float playerX, float playerY, int offset) override
    {
        if (active == false) return;
        x += velocityX;
        velocityX *= 0.9f;

        if (velocityX > -0.5f && velocityX < 0.5f)
        {
            velocityX = 0;
            moving = false;
        }

        if (velocityX > 0) direction = 1;
        else if (velocityX < 0) direction = 2;

        if (direction == 1)
            fcSprite.setTexture(fcRight);
        else if (direction == 2)
            fcSprite.setTexture(fcLeft);
    }
};