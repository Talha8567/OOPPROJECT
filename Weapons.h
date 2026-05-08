#pragma once
#include"metalSlug.h"
#include"bullet.h"
using namespace sf;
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
class Weapon {
public:
    char weaponType[25];

    Weapon(const char* type)
    {
        strCpy(type, weaponType);
    }
};

class fireArms :public Weapon
{
public:
    int ammoCount;
    int maxAmmo;
    float fireRate = 4;
    int damageperBullet = 3;
    Clock shootTracker;
    bullet** bullets=nullptr;
    int bulletCount = 0;
    bool firstShoot = 1;
<<<<<<< HEAD
    bool inf = 0;
=======

    bool devMode = false;
>>>>>>> ba57ead7d389aa53e840ce7665421460787739f8
    //defaults for pistol
    fireArms(int ammoCount, float fireRate, int damageperBullet, const char* type,bool inf) :maxAmmo(ammoCount), ammoCount(ammoCount), fireRate(fireRate), damageperBullet(damageperBullet)
        , Weapon(type),inf(inf)
    {
        bulletCount = 0;
    }
    virtual int getAmmo()
    {
        return maxAmmo;
    }

    void refillAmmo()
    {
        ammoCount = maxAmmo;

    }
    virtual void spawnBullet(float xx, float yy, int dir,float sX,float sY,bool friendly) = 0;
    virtual bool shoot()
    {

        if (ammoCount <= 0 && !inf)
            return 0;

        if (ammoCount <= 0 && inf)
        {
            for (int i = 0; i < maxAmmo; i++)
            {
                if (bullets[i] == nullptr || bullets[i]->getActive())
                    continue;

                delete bullets[i];
                bullets[i] = nullptr;
                ammoCount++;
            }


        }


        if (firstShoot)
        {
            shootTracker.restart();
            firstShoot = false;

            if (strCmp(weaponType, "Pistol"))
            {
                if (bulletCount == ammoCount - 3)
                {
                    bulletCount = 10;
                    //then cleanup all but last ten bullets.
                }
            }

            ammoCount--;
            firstShoot = false;
            return 1;

        }
        Time t = shootTracker.getElapsedTime();

        float currentFireRate = fireRate;
        if (devMode)
        {
            currentFireRate = fireRate * 15;
        }

        if (t.asMilliseconds() < (1000 / (currentFireRate)))
        {
            return 0;
        }

        if (strCmp(weaponType, "Pistol"))
        {
            if (bulletCount == ammoCount - 3)
            {
                bulletCount = 10;
                //then cleanup all but last ten bullets.
            }
        }
        ammoCount--;
        shootTracker.restart();
  
        return 1;
    }

    void setDevMode(bool val)
    {
        devMode = val;
    }
};


class Pistol :public fireArms
{
public:

    int pistolAmmo = 25;

    Pistol(int fireRate=4) :fireArms(25, fireRate, 3, "Pistol",1) {

        bullets = new bullet*[pistolAmmo];
        for (int i = 0; i < pistolAmmo; i++)
        {
            bullets[i] = nullptr;
        }
        bulletCount = pistolAmmo;
    }
    virtual void spawnBullet(float xx, float yy, int dir,float velX,float velY,bool friendly) override
    {
        for (int i = 0; i < maxAmmo; i++)
        {                           //for non-inf this will increase linearly; earier wont be null, later will be
            if (bullets[i] == nullptr)
            {
                bullets[i] = new pistolBullet(xx, yy, dir, velX, velY, friendly,inf);
                bullets[i]->setActive(true);
                return;
            }
        }
    }
    virtual int getAmmo() override
    {
        return pistolAmmo;
    }

};
class HMG :public fireArms
{
public:
    HMG(bool inf=0) :fireArms(100, 8, 3,"HMG",inf) {

        bullets = new bullet * [ammoCount];
        for (int i = 0; i < ammoCount; i++)
        {
            bullets[i] = nullptr;
        }
    }
    virtual void spawnBullet(float xx, float yy, int dir,float speedX,float speedY, bool friendly) override
    {
  /*      bullets[bulletCount] = new (xx, yy, dir);
        bullets[bulletCount]->setActive(true);*/

        bulletCount++;
    }
};
class RocketLauncher :public fireArms
{
private:
    int rocketAmmo=15;
public:
    RocketLauncher(bool inf=0) :fireArms(15, 0.5, 5, "RocketLauncher",inf)
    {
        bullets = new bullet * [maxAmmo];
        for (int i = 0; i < maxAmmo; i++)
        {
            bullets[i] = nullptr;
        }
        bulletCount = maxAmmo;
    }
    virtual void spawnBullet(float xx, float yy, int dir,float speedX, float speedY, bool friendly) override
    {
        for (int i = 0; i < maxAmmo; i++)
        {
            if (bullets[i] == nullptr)
            {
                bullets[i] = new rocketBullet(xx, yy, dir, speedX, speedY, friendly,inf);
                bullets[i]->setActive(true);
                return;
            }
        }
    }
    virtual int getAmmo() override
    {
        return maxAmmo;
    }
                      
};

class FlameShot :public fireArms
{
public:
    //let fire every half a second
    //if 2 hp per second, then 1 per half second
    FlameShot(bool inf=0) :fireArms(125, 50, 1, "FlameShot",inf)
    {
        bullets = new bullet * [ammoCount];
        for (int i = 0; i < ammoCount; i++)
        {
            bullets[i] = nullptr;
        }

    }
    virtual void spawnBullet(float xx, float yy, int dir, float speedX, float speedY, bool friendly) override {
        //flamebullet needed before implementation
        bulletCount++;
    }
};

class LaserGun :public fireArms
{
public:

    LaserGun(bool inf=0) :fireArms(4, 0.5, 1000, "LaserGun",inf)
    {
        bullets = new bullet * [ammoCount];
        for (int i = 0; i < ammoCount; i++)
        {
            bullets[i] = nullptr;
        }
    }
    virtual void spawnBullet(float xx, float yy, int dir, float speedX, float speedY, bool friendly) override
    {
        bulletCount++;
        //no bullet yet
    }
};


/*class Grenade :public Weapon {
public:
    int blastRadius = 3;
    int damage = 5;
    bool active = 0;
    Texture texR;
    Sprite grenadeSprite;
    float x=0, y=0, velocityX=0, velocityY=0, accX=0, accY=0;
    
    void throwGrenade(float iniX, float iniY, float angle)
    {
        x = iniX;
        y = iniY;

        active = 1;

        //angle is in degrees(probably)


        float rad = (angle)* (3.1415927/180.f );
        velocityX=- 23 * cos(rad);
        velocityY= - 23 * sin(rad);//negative because we want it go upwards

        //initial velocity through components
        accX = 0;
        accY =0.02f;  
        //tweak this value it is supposed to represent gravity in projectile motion

        texR.loadFromFile("Sprites\\ammoSprites\\grenadeSprite.png");
        grenadeSprite.setTexture(texR);




    }
    void update() 
    {
        x += velocityX;

        if (x < 0 || x>110*64) active = false;

        velocityY += accY;
        y += velocityY;
    }
    void draw(RenderWindow& window, int offset)
    {
        grenadeSprite.setPosition(x - offset, y);
        grenadeSprite.setScale(0.1f, 0.1f);
        window.draw(grenadeSprite);
    }
    Grenade(const char* type="Grenade") :blastRadius(3), damage(5), Weapon(type)
    {

    }
};
class fireGrenade :public Grenade {
public:
    int fireRadius = 3;
    int poolDur = 10;
    fireGrenade() :Grenade("fireGrenade"), fireRadius(3), poolDur(10)
    {

    }


};*/