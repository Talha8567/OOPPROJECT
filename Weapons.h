#pragma once
#include"metalSlug.h"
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
    int fireRate = 4;
    int damageperBullet = 3;
    Clock shootTracker;
    //defaults for pistol
    fireArms(int ammoCount, int fireRate, int damageperBullet, const char* type) :maxAmmo(ammoCount), ammoCount(ammoCount), fireRate(fireRate), damageperBullet(damageperBullet)
        , Weapon(type)
    {
    }


    void refillAmmo()
    {
        ammoCount = maxAmmo;

    }
    virtual bool shoot()
    {
        static bool firstShoot = true;
        if (firstShoot)
        {
            shootTracker.restart();
            firstShoot = false;
            return 1;

        }
        Time t = shootTracker.getElapsedTime();
        if (t.asMilliseconds() < (100 / fireRate))
        {
            return 0;
        }

        shootTracker.restart();
        return 1;
    }
};


class Pistol :public fireArms
{
public:


    Pistol() :fireArms(100000, 4, 3, "Pistol") {

    }


};