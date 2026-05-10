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
    bool devMode=false;
    bool inf = 0;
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

        Time t = shootTracker.getElapsedTime();
        float currentFireRate = devMode ? fireRate * 15 : fireRate;

        if (!firstShoot && t.asMilliseconds() < (1000 / currentFireRate))
        {
            return 0;
        }

        ammoCount--;
        shootTracker.restart();
        firstShoot = false; 

        if (strCmp(weaponType, "Pistol"))
        {
            if (bulletCount == ammoCount - 3)
            {
                bulletCount = 10;
            }
        }

        return 1;
    }

    void setDevMode(bool val)
    {
        devMode = val;
    }
    virtual ~fireArms()
    {
        for (int i = 0; i < maxAmmo; i++)
        {
            if (bullets[i] == nullptr)
                continue;
            delete[] bullets[i];
            bullets[i] = nullptr;
        }
        delete[] bullets;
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
    virtual ~Pistol()
    {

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
    virtual ~RocketLauncher(){}
                      
};

/*class FlameShot :public fireArms
{
protected:
    Clock firingTimer;
    bullet* prevB;
public:
    FlameShot(bool inf = 0) :fireArms(15, 1, 5, "RocketLauncher", inf)
    {
        bullets = new bullet * [maxAmmo];
        for (int i = 0; i < maxAmmo; i++)
        {
            bullets[i] = nullptr;
        }
        bulletCount = maxAmmo;
        firingTimer.restart();
        prevB = nullptr;
    }
    virtual void spawnBullet(float xx, float yy, int dir, float speedX, float speedY, bool friendly) override
    {
        for (int i = 0; i < maxAmmo; i++)
        {
            if (bullets[i] == nullptr)
            {
                if(firingTimer.getElapsedTime().asSeconds() >= 1)
                {
                    if (prevB != nullptr)
                    {
                        delete prevB;
                        prevB = nullptr;
                    }

                    bullets[i] = new flameShotBullets(xx, yy, dir, speedX, speedY, friendly, inf);
                    bullets[i]->setActive(1);

                    prevB = bullets[i];
                    return;



                }

    
                return;
            }
        }
    }
    virtual int getAmmo() override
    {
        return maxAmmo;
    }
    virtual ~FlameShot(){}
};*/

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
    virtual ~LaserGun(){}
};


class HMG :public fireArms
{
public:
    HMG(bool inf = 0) :fireArms(100, 8, 3, "HMG", inf) 
    {

        bullets = new bullet * [maxAmmo];
        for (int i = 0; i < maxAmmo; i++)
        {
            bullets[i] = nullptr;
        }
    }

    virtual int getAmmo()
    {
        return maxAmmo;
    }
    virtual void spawnBullet(float xx, float yy, int dir, float speedX, float speedY, bool friendly) override
    {
        for (int i = 0; i < maxAmmo; i++)
        {
            if (bullets[i] == nullptr)
            {
                bullets[i] = new pistolBullet(xx, yy, dir, speedX, speedY, friendly, inf);
                bullets[i]->setActive(true);
                return;
            }
            else if (bullets[i]->getActive() == false)
            {
                delete bullets[i];
                bullets[i] = new pistolBullet(xx, yy, dir, speedX, speedY, friendly, inf);
                bullets[i]->setActive(true);
                return;
            }
        }
    }
    virtual ~HMG(){}
};