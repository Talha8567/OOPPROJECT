#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include"Weapons.h"
#include "bullet.h"
using namespace sf;

class Player
{
protected:
    float x;
    float y;
    float speed;
    float hp;
    bool onGround;
    Texture playerTexture;
    float velocityY;
    float velocityX;
    float maxSpeedX;
    float maxSpeedY;
    float accelerationX;
    float accelerationY;
    float jumpStrength;
    Sprite playerSprite;
    Sprite topSprite;
    float pWidth;
    float pHeight;//both in pixels
    int direction; //1 for right, 2 for left
    int aimDir;
    bool moving;
    float degrees;
    int activeWeapon = 0;
    Pistol* pistol;
    Grenade** grenades;
    int grenadeCount = 0;
    bool alive;
    bool inVehicle = false;
    // Merged Dev Mode logic
    bool devMode = false;
    Clock mummyTimer;
    Clock zombieTimer;
    int ammoCount = 5; //SET THIS LATER FOR DIFFERENT CHARACTERS

    Clock spawnProtectionClock;
    bool spawnProtected = false;

    int lives = 2;
    int gunCount = 0;
    
    char status='N';
    bool knifing;
    float zSpeed;
    float nSpeed;
public:
    fireArms* weapon;
    fireArms* guns[5];//0 for pistol, 1 for hmg, 2 for rocket

    int currentGun;
    virtual void setStatus(char x)
    {
        status = x;
        if (status == 'Z')
        {
            speed = zSpeed;
            zombieTimer.restart();
        }
        if (status == 'M')
        {
            mummyTimer.restart();
        }
    }
    virtual char getStatus()
    {
        return status;


    }
    void setKnifing(bool x)
    {
        knifing = x;
    }
    virtual bool getKnifing()
    {
        return knifing;
    }
    virtual ~Player()
    {
        for (int i = 0; i < 5; i++)
        {
            if (guns[i] == nullptr)
                continue;
            delete guns[i];
        }

        if (grenades == nullptr)
            return;
        for (int i = 0; i < grenadeCount; i++)
        {
            if (grenades[i] == nullptr)
                continue;
            delete grenades[i];

        }
        delete[] grenades;
        if (pistol != nullptr)
            delete pistol;
    }

    virtual bool isVehicle()
    {
        return 0;
    }
    virtual Player* returnPassenger()
    {
        return nullptr;
    }
    virtual bool occupied()
    {
        return 0;
    }
    void setVelX(float x)
    {
        velocityX = x;
    }
    void setVelY(float y)
    {
        velocityY = y;
    }
    void setDevMode(bool val)
    {
        devMode = val;
    }
    float getWidth()
    {
        return pWidth;
    }
    float getHeight()
    {
        return pHeight;
    }
    float getvelX()
    {
        return velocityX;
    }
    float getvelY()
    {
        return velocityY;
    }
    Pistol* getPistol()
    {
        return pistol;
    }
    int getDirection() 
    { 
        return direction; 
    }
    void activateSpawnProtection()
    {
        spawnProtectionClock.restart();
        spawnProtected = true;
    }

    bool getVehicle()
    {
        return inVehicle;
    }
    void setVehicle(bool x)
    {
        inVehicle = x;
    }

    Player(int xx = 380, int yy = 300, int h = 100, int sped = 3,float jumpStrength=10) : x(xx), y(yy), hp(h), speed(sped), onGround(false), jumpStrength(jumpStrength), maxSpeedX(8), maxSpeedY(15), velocityY(0)
        , accelerationX(1.5f), accelerationY(0.5f), velocityX(0), moving(false), direction(2)
    {
        playerTexture.loadFromFile("Sprites\\Character.png");
        playerSprite.setTexture(playerTexture);
        playerSprite.setScale(0.2f, 0.2f);
        pWidth = playerTexture.getSize().x * 0.2f;
        pHeight = playerTexture.getSize().y * 0.2f;
        activeWeapon = 0;//for pistol 1 for Weapon and 2 for knife
        alive = true;

        lives = 2;
        guns[0] = new Pistol();
        guns[1] = nullptr;
        guns[2] = nullptr;
        guns[3] = nullptr;
        guns[4] = nullptr;
        currentGun = 0;
        gunCount = 1;
        weapon = guns[currentGun];
        pistol = nullptr;
        
        grenades = nullptr;
        grenadeCount = 10; //base value
        grenades = new Grenade * [grenadeCount];
        for (int i = 0; i < grenadeCount; i++)
        {
            grenades[i] = new Grenade(x, y, direction,1);
        }

        zSpeed = speed / 2;
        nSpeed = speed;
        status = 'N';
    }
    void setX(float xx)
    {
        x = xx;
    }
    int getGunCount() { return gunCount; }
    void setGunCount(int c) { gunCount = c; }
    void setY(float yy)
    {
        y = yy;
    }
    void setSpeed(int s)
    {
        speed = s;
    }
    void setHp(int h)
    {
        hp = h;
    }
    float getX()
    {
        return x;
    }
    float getY()
    {
        return y;
    }
    float getHp()
    {
        return hp;
    }
    float getSpeed()
    {
        return speed;
    }
    bool PlayerGrounded()
    {
        return onGround;
    }
    virtual Grenade* getGrenade(int i)
    {
        if (grenades == nullptr)
            return nullptr;
        return grenades[i];
    }
    virtual int getGrenadeCount()
    {
        return grenadeCount;
    }

    void moveRight(int width, int cell_size, char** lvl, int height);
    void moveLeft(int width, int cell_size, char** lvl, int height);
    void jump();
    virtual void update(float x, float y, int offset);
    void gravity(char** lvl, int cell_size, int lvlHeight, int lvlWidth);
    virtual void draw(RenderWindow& window, int offset);
    virtual float updateAim(float x, float y, int offset);
    void shootBullets();
    void updateBulltes();
    void drawBullets(RenderWindow& window, int offset);
    void throwGrenade();

    void drawGrenades(RenderWindow& window, int offset);
    void updateGrenades();
    void takeDamage(int d);
    bool isAlive();
    void setAlive();
    fireArms* getWeapon()
    {
        return weapon;
    }

    void addGrenades(int count);
    void switchGun();

    int getLives()
    {
        return lives;
    }

    int getRemainingGrenades();
};

int Player::getRemainingGrenades()
{
    int count = 0;

    for (int i = 0; i < grenadeCount; i++)
    {
        if (grenades[i] == nullptr) continue;
        if (grenades[i]->getThrown() == false && grenades[i]->getActive() == true)//count greandes that have bnot bene thrown and are active
            count++;
    }
    return count;
}
void Player::switchGun()
{   
    if (gunCount <= 1) return;

    currentGun = (currentGun + 1) % gunCount;
    weapon = guns[currentGun];

}
void Player::addGrenades(int count)
{
    if (count == 0) return;

    Grenade** newGrenades = new Grenade * [grenadeCount + count];

    for (int i = 0; i < grenadeCount; i++)
        newGrenades[i] = grenades[i];

    for (int i = grenadeCount; i < grenadeCount + count; i++)
        newGrenades[i] = new Grenade(x, y, direction, true);

    delete[] grenades;

    grenades = newGrenades;
    grenadeCount = grenadeCount + count;
}
void Player::setAlive()
{
    hp = 100;
}
bool Player::isAlive()
{
    if (lives > 0)
        return true;
    else return false;
}

void Player::takeDamage(int damage)
{
    if (devMode)return;

    if (spawnProtected == true)
    {
        if (spawnProtectionClock.getElapsedTime().asSeconds() < 2.0f)
        {
            return;
        }
        spawnProtected = false;
    }
    hp -= damage;

    if (hp <= 0)
    {
        lives--;
        if (lives > 0)
        {
            hp = 100;
            activateSpawnProtection();
        }
        else
        {
            hp = 0;
            alive = false;
        }
    }
}
void Player::throwGrenade()
{
    if (grenades == nullptr)
    {
        return;
    }

    float xSpawn = x + pWidth / 2;
    float ySpawn = y + pHeight / 2;

    for (int i = 0; i < grenadeCount; i++)
    {
        if (grenades[i] == nullptr || grenades[i]->getThrown() || grenades[i]->getActive() != true)
            continue;

        grenades[i]->throwGrenade(xSpawn, ySpawn, degrees);

        return;
    }
}
void Player::shootBullets()
{

    float bulletSpeed = 34;
    float xSpawn = 0, ySpawn = 0;
    ySpawn = y + pHeight / 3;
    xSpawn = x + pWidth / 2;

    float rad = degrees * (3.1415927f / 180.0f);
    float velX = -bulletSpeed * cos(rad);
    float velY = bulletSpeed * -sin(rad);

    if (weapon->shoot())
    {
        weapon->spawnBullet(xSpawn, ySpawn, direction, velX, velY, true);
    }

    if (weapon->inf == false && weapon->ammoCount <= 0)//if current gun runts out of ammo then, it switches to pistol
    {
        currentGun = 0;
        weapon = guns[currentGun];
    }

}
void Player::updateGrenades() {
    if (grenades == nullptr)
        return;

    for (int i = 0; i < grenadeCount; i++)
    {
        if (grenades[i]->getThrown() == false || grenades[i]->getActive() == false)
            continue;
        grenades[i]->update();

    }
}
void Player::drawGrenades(RenderWindow& window, int offset)
{
    for (int i = 0; i < grenadeCount; i++)
    {
        {
            if (grenades[i]->getThrown() == false || grenades[i]->getActive() == false)
                continue;
            grenades[i]->draw(window, offset);
        }
    }
}

void Player::drawBullets(RenderWindow& window, int offset)
{
    for (int i = 0; i < 3; i++)
    {
        if (guns[i] == nullptr)return;

        for (int j = 0; j < guns[i]->getAmmo(); j++)
        {
            if (guns[i]->bullets[j] == nullptr || guns[i]->bullets[j]->getActive() == false) continue;
            guns[i]->bullets[j]->draw(window, offset);
        }
    }
}
void Player::updateBulltes()
{


    for (int i = 0; i < 3; i++)
    {
        if (guns[i] == nullptr) continue;

        if (guns[i]->bullets == nullptr) continue;
        for (int j = 0; j < guns[i]->getAmmo(); j++)
        {
            if (guns[i]->bullets[j] == nullptr || guns[i]->bullets[j]->getActive() == false) continue;

            guns[i]->bullets[j]->update();
        }
    }

}
void Player::update(float MouseX, float MouseY, int offset)
{
    x += velocityX;
    velocityX *= 0.9f;

    if (velocityX > -0.5f && velocityX < 0.5f)
    {
        velocityX = 0;
        moving = false;
    }

    if (status == 'Z')
        speed = zSpeed;
    
    if (status == 'Z' && zombieTimer.getElapsedTime().asSeconds() > 10)
    {
        status == 'N';
    }
    if (status == 'M' && mummyTimer.getElapsedTime().asSeconds() > 10)
    {
        status = 'N';
    }

    if (status == 'N')
        speed = nSpeed;
  


}

void Player::draw(RenderWindow& window, int offset)
{

}
void Player::moveRight(int width, int cell_size, char** lvl, int height)// width = level width
{
    int Pwidth = getWidth();
    int Pheight = getHeight();
    int rightLimit = width * cell_size - Pwidth * 1.5f;

    int right_col = ((int)(x + Pwidth) / cell_size);
    int player_row = (int)(y + Pheight/2) / cell_size;

    if (player_row < 0) player_row = 0;
    if (player_row >= height)player_row = height - 1;

    bool canMoveRight;
    if (lvl[player_row][right_col] == 'a')
        canMoveRight = true;
    else canMoveRight = false;

    bool wall;
    char top_right = lvl[player_row][int(x + velocityX+Pwidth) / 64];

    if (top_right != 'a')
        wall = true;
    else wall = false;



    if (x < rightLimit && canMoveRight)
    {
        velocityX += accelerationX;
        if (velocityX > maxSpeedX)velocityX = maxSpeedX;
        moving = true;
    }
    else
    {
        if (wall)
        {
            char above = lvl[player_row-1][int(x+velocityX+pWidth) / 64];// to check if top is clear, if yes and it is in ground then it will jump over the block
            if (above == 'a' && onGround)
            {
                velocityY = -10; //to jump off the block
            }
            else
            {
                velocityX = 0;
                moving = false;
            }
        }



    }

    direction = 1;

}

void Player::moveLeft(int width, int cell_size, char** lvl, int height)// width = level width
{
    int leftlimit = cell_size;
    int Pwidth = getWidth();
    int Pheight = getHeight();

    int right_col = (int)(x-1) / cell_size;
    right_col--;

    int player_row = (int)(y + Pheight / 2) / cell_size;

    if (player_row < 0) player_row = 0;
    if (player_row >= height)player_row = height - 1;
    bool canMoveLeft;

    if (lvl[player_row][right_col] == 'a')
        canMoveLeft = true;
    else canMoveLeft = false;
    bool wall;
    char top_left = lvl[player_row][int(x + velocityX) / 64];

    if (top_left != 'a')
        wall = true;
    else wall = false;

    if (x > leftlimit && canMoveLeft)
    {
        velocityX -= accelerationX;
        if (velocityX < -maxSpeedX)velocityX = -maxSpeedX;
        moving = true;
    }
    else
    {
        if (wall)
        {
            char above = lvl[player_row-1][int(x) / 64];// to check if top is clear, if yes and it is in ground then it will jump over the block
            if (above == 'a' && onGround)
            {
                velocityY = -10; //to jump off the block
            }
            else
            {
                velocityX = 0;
                moving = false;
            }
        }

    }

    direction = 2;
}

void Player::jump()
{
    if (onGround)
    {
        velocityY = -jumpStrength;
        onGround = false;
    }
}


void Player::gravity(char** lvl, int cell_size, int height, int width)// height/ width are height and width of level 
{
    float offset_y = y;
    offset_y += velocityY;
    // int Pheight = getHeight();
    // int Pwidth = getWidth();

    int bottomRow = (int)(offset_y + pHeight) / cell_size;
    int midCol = (int)(x + pWidth / 2) / cell_size;
    int leftCol = (int)(x) / cell_size;
    int rightCol = (int)(x + pWidth) / cell_size;

    if (bottomRow >= height) bottomRow = height - 1;
    if (bottomRow < 0)       bottomRow = 0;
    if (leftCol >= width)   leftCol = width - 1;
    if (leftCol < 0)        leftCol = 0;
    if (rightCol >= width)   rightCol = width - 1;
    if (rightCol < 0)        rightCol = 0;

    char bottom_mid_down = lvl[bottomRow][midCol];
    char bottom_left_down = lvl[bottomRow][leftCol];
    char bottom_right_down = lvl[bottomRow][rightCol];

    int top_mid_row = (int)(offset_y / cell_size);
    int top_mid_col = (int)(x + pWidth / 2) / cell_size;

    if (top_mid_row < 0) top_mid_row = 0;
    if (top_mid_row >= height)  top_mid_row = height - 1;

    char top_mid = lvl[top_mid_row][top_mid_col];
    if (bottom_mid_down == 'g' || bottom_mid_down == 'd' || bottom_left_down == 'g' || bottom_left_down == 'd' || bottom_right_down == 'g' || bottom_right_down == 'd')
    {
        onGround = true;
        int block = ((int)(offset_y + pHeight) / cell_size) * cell_size; // to make the player go on top of the tile if player is slightly clipping the block edge (offset + pheight / cellsize calculates the tile which it currently is in then multiplying it find the coordinates of the top of the tile)
        float targetblock = block - pHeight;
        y += (targetblock - y) * 0.2;
        velocityY = 0;
    }
    else
    {
        onGround = false;
        y = offset_y;
    }


    if (top_mid == 'd' || top_mid == 'g')
    {
        int blockBottom = ((int)(offset_y) / cell_size + 1) * cell_size;
        y = blockBottom;
        velocityY = 0;
    }

    int rowblockabove = offset_y / cell_size; // row index of the block above the player
    if (rowblockabove == 0)  // to check if the block above the player is the roof or not . if its 0 it means player is in the top row and right above the player is the roof
    {
        int roofblock = (rowblockabove + 1) * cell_size; // gives us the point of the lower edge of the roof block and tells us where to stop
        y -= (roofblock - y) * 0.2; // move players top to the bottom edge of roof tile
        velocityY = 0;  // stop it from goin up
    }

    if (!onGround)
    {
        velocityY += accelerationY;
        if (velocityY > maxSpeedY) velocityY = maxSpeedY;
    }
    else
    {
        velocityY = 0;
    }
}


class MarcoRossi :public Player
{
public:
    // data variables for animation

    //for MARCO:
    //LEGS:

    int marco_frameXLegsRight[4] = { 12, 74, 144, 190 };
    int marco_widthLegsRight[4] = { 50, 58, 34, 45 };
    int marco_frameXLegsLeft[4] = { 177, 117, 71, 12 };
    int marco_widthLegsLeft[4] = { 59, 58, 34, 45 };
    int marco_frameHeightLegs = 50;
    Texture marco_movingRightLegs;
    Texture marco_movingLeftLegs;
    int marco_frameCountLegs = 4;
    int currentFrameLegs = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;
    //TOP:
    Texture marco_movingRightTop;
    Texture marco_movingLeftTop;
    MarcoRossi()
    {

        marco_movingLeftLegs.loadFromFile("Sprites\\marcoRossiSprites\\marcoRossiLegsLeft.png");
        marco_movingRightLegs.loadFromFile("Sprites\\marcoRossiSprites\\marcoRossiLegsRight.png");
        marco_movingRightTop.loadFromFile("Sprites\\marcoRossiSprites\\marcoRossiTopRight.png");// hieght = 22, width = 37
        marco_movingLeftTop.loadFromFile("Sprites\\marcoRossiSprites\\marcoRossiTopLeft.png");
        grenadeCount -= 2;

    }

    void update(float MouseX, float MouseY, int offset) override
    {
        float angle = updateAim(MouseX, MouseY, offset);
        Player::update(MouseX, MouseY, offset);

        if (moving)
        {
            frameSpeed += 1;
            if (frameSpeed >= framesPerLoop)
            {
                frameSpeed = 0; currentFrameLegs++;
                if (currentFrameLegs >= marco_frameCountLegs)
                {
                    currentFrameLegs = 0;
                }
            }
        }

        float upperSize = 0;
        float lowerSize = 0;
        if (direction == 1)
        {
            playerSprite.setTexture(marco_movingRightLegs);
            playerSprite.setTextureRect(IntRect(marco_frameXLegsRight[currentFrameLegs], 0, marco_widthLegsRight[currentFrameLegs], marco_frameHeightLegs));
            topSprite.setTexture(marco_movingRightTop);
            upperSize += marco_movingRightTop.getSize().y;
            lowerSize += marco_frameHeightLegs;
        }
        else
        {
            playerSprite.setTexture(marco_movingLeftLegs);
            playerSprite.setTextureRect(IntRect(marco_frameXLegsLeft[currentFrameLegs], 0, marco_widthLegsLeft[currentFrameLegs], marco_frameHeightLegs));
            topSprite.setTexture(marco_movingLeftTop);
            upperSize += marco_movingLeftTop.getSize().y;
            lowerSize += marco_frameHeightLegs;
        }
        playerSprite.setScale(1.5f, 1.5f);
        topSprite.setScale(3.0f, 3.0f);
        upperSize *= topSprite.getScale().y;
        lowerSize *= playerSprite.getScale().y;

        pHeight = upperSize + lowerSize - 65;
        pWidth = 58;
        //should i do this?



    }
    void draw(RenderWindow& window, int offset) override
    {
        static int marco_topOffsetLeftX[4] = { 0, 5, 20, 10 };
        playerSprite.setPosition(x - offset, y);
        float leg_height = marco_frameHeightLegs * playerSprite.getScale().y;

        if (direction == 1)
            topSprite.setPosition(x - offset - 7, y - leg_height + 16);
        else
            topSprite.setPosition(x - offset - 20 - marco_topOffsetLeftX[currentFrameLegs], y - leg_height + 15);

        window.draw(topSprite);
        window.draw(playerSprite);
    }
};

class Tarma : public Player
{
public:

    int tarma_frameXLegsRight[6] = { 4, 41, 80, 116, 151, 192 };
    int tarma_widthLegsRight[6] = { 21, 26, 16, 19, 30, 19 };
    int tarma_frameHeightLegs = 20;

    int tarma_frameXLegsLeft[6] = { 17, 47, 93, 132, 161, 203 };
    int tarma_widthLegsLeft[6] = { 19, 30, 19, 16, 26, 21 };
    int tarma_topOffsetLeftX[6] = { -45, -30, -45, -55, -30, -45 };

    Texture tarma_movingRightLegs;
    Texture tarma_movingLeftLegs;
    Texture tarma_movingRightTop;
    Texture tarma_movingLeftTop;

    int tarma_frameCountLegs = 6;
    int currentFrameLegs = 0;
    int frameSpeed = 0;
    int framesPerLoop = 8;

    Tarma()
    {
        tarma_movingRightLegs.loadFromFile("Sprites\\tarmaSprites\\tarmaLegsRight.png");
        tarma_movingLeftLegs.loadFromFile("Sprites\\tarmaSprites\\tarmaLegsLeft.png");
        tarma_movingRightTop.loadFromFile("Sprites\\tarmaSprites\\tarmaTopRight.png");
        tarma_movingLeftTop.loadFromFile("Sprites\\tarmaSprites\\tarmaTopLeft.png");
    }

    void update(float MouseX, float MouseY, int offset) override
    {
        float angle = updateAim(MouseX, MouseY, offset);
        Player::update(MouseX, MouseY, offset);

        if (moving)
        {
            frameSpeed += 1;
            if (frameSpeed >= framesPerLoop)
            {
                frameSpeed = 0;
                currentFrameLegs++;
                if (currentFrameLegs >= tarma_frameCountLegs)
                    currentFrameLegs = 0;
            }
        }
        float upperSize = 0;
        float lowerSize = 0;
        if (direction == 1)
        {
            playerSprite.setTexture(tarma_movingRightLegs);
            playerSprite.setTextureRect(IntRect(tarma_frameXLegsRight[currentFrameLegs], 0, tarma_widthLegsRight[currentFrameLegs], tarma_frameHeightLegs));
            topSprite.setTexture(tarma_movingRightTop);
            upperSize += tarma_movingRightTop.getSize().y;
            lowerSize += tarma_frameHeightLegs;
        }
        else
        {
            playerSprite.setTexture(tarma_movingLeftLegs);
            playerSprite.setTextureRect(IntRect(tarma_frameXLegsLeft[currentFrameLegs], 0, tarma_widthLegsLeft[currentFrameLegs], tarma_frameHeightLegs));
            topSprite.setTexture(tarma_movingLeftTop);
            upperSize += tarma_movingRightTop.getSize().y;
            lowerSize += tarma_frameHeightLegs;

        }
        playerSprite.setScale(3.3f, 3.3f);
        topSprite.setScale(3.0f, 3.0f);
        upperSize *= topSprite.getScale().y;
        lowerSize *= playerSprite.getScale().y;

        pHeight = upperSize + lowerSize - 85;
    }

    void draw(RenderWindow& window, int offset) override
    {
        playerSprite.setPosition(x - offset, y);
        float leg_height = tarma_frameHeightLegs * playerSprite.getScale().y;

        if (direction == 1)
            topSprite.setPosition(x - offset - 7, y - leg_height - 10);
        else
            topSprite.setPosition(x - offset + tarma_topOffsetLeftX[currentFrameLegs], y - leg_height - 10);

        window.draw(topSprite);
        window.draw(playerSprite);
    }
};

class EriKasamoto :public Player
{
private:
    Sprite eriSpriteUpper;
    Sprite eriSpriteLower;
    Texture eriSpriteSheet;
    IntRect defaultUpper;
    IntRect defaultLower;
    int upperFrameWidth;
    int lowerFrameWidth;
    int lowerFrameCount;
    int upperFrameCount;
    int pixelCoordsX[14] = { 68,96,127,153,178,202,230,265,297,326,347,372,399,431 };
    int frameWidths[14] = { 28,28,26,22,22,26,29,29,28,19,26,22,28,32 };

public:
    EriKasamoto() :Player()
    {
        eriSpriteSheet.loadFromFile("Sprites\\Eri Kasamoto.png");
        defaultUpper.top = 893;
        defaultUpper.left = 255;
        defaultUpper.width = 37;
        defaultUpper.height = 25;

        defaultLower.top = 572;
        defaultLower.left = 68;
        defaultLower.width = 392 / 14;
        defaultLower.height = 27;


        for (int i = 0; i < grenadeCount; i++)
            delete grenades[i];
        delete[] grenades;

        grenadeCount *= 2;
        grenades = new Grenade * [grenadeCount];
        for (int i = 0; i < grenadeCount; i++)
            grenades[i] = new Grenade(x, y, direction, 1);

        lowerFrameCount = 14;
        upperFrameCount = 1;
        lowerFrameWidth = 392 / lowerFrameCount;
        upperFrameWidth = 37;

        eriSpriteUpper.setTexture(eriSpriteSheet);
        eriSpriteUpper.setTextureRect(defaultUpper);
        eriSpriteUpper.setScale(64.0f / upperFrameWidth, 64.0f / defaultUpper.height);



        eriSpriteLower.setTexture(eriSpriteSheet);
        eriSpriteLower.setTextureRect(defaultLower);
        eriSpriteLower.setScale(64.0f / lowerFrameWidth, 64.0f / defaultLower.height);

        pWidth = upperFrameWidth * eriSpriteUpper.getScale().x;
        pHeight = defaultUpper.height * eriSpriteUpper.getScale().y + defaultLower.height * eriSpriteLower.getScale().y - 10;



    }



    void draw(RenderWindow& window, int offset) override {
        int negativeOffset = 0;
        int correction = 10;
        if (eriSpriteLower.getScale().x < 0)
        {
            negativeOffset = pWidth;
            correction = -10;
        }

        eriSpriteLower.setPosition(x - offset + negativeOffset, y + pHeight / 2 - 8);
        window.draw(eriSpriteLower);


        eriSpriteUpper.setPosition(x + correction - offset + negativeOffset, y + 12);
        window.draw(eriSpriteUpper);



    }
    void update(float MouseX, float MouseY, int offset) override {

        float angle = updateAim(MouseX, MouseY, offset);
        Player::update(MouseX, MouseY, offset);




        float absScaleLower = (eriSpriteLower.getScale().x < 0) ? -eriSpriteLower.getScale().x : eriSpriteLower.getScale().x;
        float absScaleUpper = (eriSpriteUpper.getScale().x < 0) ? -eriSpriteUpper.getScale().x : eriSpriteUpper.getScale().x;


        int frameOffset = 0;
        if (velocityX < 0 || direction == 2)
        {
            //if towards left, mirror across y axis 
          //  frameOffset = lowerFrameWidth;
            eriSpriteLower.setScale(-absScaleLower, eriSpriteLower.getScale().y);
            eriSpriteUpper.setScale(-absScaleUpper, eriSpriteUpper.getScale().y);
        }
        else if (velocityX > 0 || direction == 1)
        {

            eriSpriteLower.setScale(absScaleLower, eriSpriteLower.getScale().y);
            eriSpriteUpper.setScale(absScaleUpper, eriSpriteUpper.getScale().y);


        }



        static int count = 0;


        int controlSpeed = 6;
        int multiplier = (count / controlSpeed) % lowerFrameCount;
        if (!moving)
        {
            multiplier = 0;
        }
        eriSpriteLower.setTextureRect(IntRect(pixelCoordsX[multiplier] + frameOffset, defaultLower.top, frameWidths[multiplier], defaultLower.height));

        if (moving)
            count++;
        if (count >= 14 * 5)
            count = 0;


    }

};

class FiolinaGermi :public Player
{
private:
    Sprite fioSpriteUpper;
    Sprite fioSpriteLower;
    Texture fioSpriteSheet;
    IntRect defaultUpper;
    IntRect defaultLower;
    int upperFrameWidth;
    int lowerFrameWidth;
    int lowerFrameCount;
    int upperFrameCount;
    int pixelCoordsX[12] = { 10,36,67,99,128,150,173,200,231,266,294,318 };
    int frameWidths[12] = { 23,25,28,25,19,21,23,27,31,24,19,21 };

public:
    FiolinaGermi() :Player()
    {
        fioSpriteSheet.loadFromFile("Sprites\\Fiolina Germi.png");
        defaultUpper.top = 999;
        defaultUpper.left = 241;
        defaultUpper.width = 36;
        defaultUpper.height = 20;

        defaultLower.top = 539;
        defaultLower.left = 10;
        defaultLower.width = 23;//only for first frame
        defaultLower.height = 28;//common for all frames

        grenadeCount -= 2;

        lowerFrameCount = 12;
        upperFrameCount = 1;
        lowerFrameWidth = 23;
        upperFrameWidth = 36;

        fioSpriteUpper.setTexture(fioSpriteSheet);
        fioSpriteUpper.setTextureRect(defaultUpper);
        fioSpriteUpper.setScale(64.0f / upperFrameWidth, 64.0f / defaultUpper.height);



        fioSpriteLower.setTexture(fioSpriteSheet);
        fioSpriteLower.setTextureRect(defaultLower);
        fioSpriteLower.setScale(64.0f / lowerFrameWidth, 64.0f / defaultLower.height);

        pWidth = upperFrameWidth * fioSpriteUpper.getScale().x;
        pHeight = defaultUpper.height * fioSpriteUpper.getScale().y + defaultLower.height * fioSpriteLower.getScale().y - 10;



    }



    void draw(RenderWindow& window, int offset) override {
        int negativeOffset = 0;
        int correction = 10;
        if (fioSpriteLower.getScale().x < 0)
        {
            negativeOffset = pWidth;
            correction = -10;
        }

        fioSpriteLower.setPosition(x - offset + negativeOffset, y + pHeight / 2 - 8);
        window.draw(fioSpriteLower);


        fioSpriteUpper.setPosition(x + correction - offset + negativeOffset, y + 12);
        window.draw(fioSpriteUpper);



    }
    void update(float MouseX, float MouseY, int offset) override {

        float angle = updateAim(MouseX, MouseY, offset);
        Player::update(MouseX, MouseY, offset);




        float absScaleLower = (fioSpriteLower.getScale().x < 0) ? -fioSpriteLower.getScale().x : fioSpriteLower.getScale().x;
        float absScaleUpper = (fioSpriteUpper.getScale().x < 0) ? -fioSpriteUpper.getScale().x : fioSpriteUpper.getScale().x;


        int frameOffset = 0;
        if (velocityX < 0 || direction == 2)
        {
            //if towards left, mirror across y axis 
          //  frameOffset = lowerFrameWidth;
            fioSpriteLower.setScale(-absScaleLower, fioSpriteLower.getScale().y);
            fioSpriteUpper.setScale(-absScaleUpper, fioSpriteUpper.getScale().y);
        }
        else if (velocityX > 0 || direction == 1)
        {

            fioSpriteLower.setScale(absScaleLower, fioSpriteLower.getScale().y);
            fioSpriteUpper.setScale(absScaleUpper, fioSpriteUpper.getScale().y);


        }



        static int count = 0;


        int controlSpeed = 6;
        int multiplier = (count / controlSpeed) % lowerFrameCount;
        if (!moving)
        {
            multiplier = 4;
        }
        fioSpriteLower.setTextureRect(IntRect(pixelCoordsX[multiplier] + frameOffset, defaultLower.top, frameWidths[multiplier], defaultLower.height));

        if (moving)
            count++;
        if (count >= 14 * 5)
            count = 0;


    }

};


float Player::updateAim(float mouseX, float mouseY, int offset)
{
    float run = (x - offset + pWidth / 2) - mouseX;
    float rise = (y + pHeight / 2) - mouseY;




    if (run == 0)
        run = 1;



    if (rise < 0)
        rise = 0;

    float angle = atan2(rise, run);

    degrees = angle * (180.0f / 3.1415927);

    /* if (run <= 0)
     {
         direction = 1;
     }
     else direction = 2;*/



    if (direction == 2)
    {
        if (degrees <= 0)
        {
            degrees = 0;
        }
        else if (degrees > 90)
        {
            degrees = 90;
        }

    }
    else if (direction == 1)
    {
        if (degrees > 180)
        {
            degrees = 180;
        }
        else if (degrees < 90)
            degrees = 90;

    }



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



    //cout << pHeight<<endl;
  //  cout << aimDir << "  " << degrees << " " <<direction<<" " << endl;
    return degrees;

}
