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
    enemies* enemies;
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

public:
    void run();
    metalSlug();
    void applyGravity(char** lvl, int cell_size, int height, int width);
    void updateWorld();
    void drawWorld(RenderWindow& window, int offset);
};

metalSlug::metalSlug() : lvl(nullptr), window(VideoMode(1600, 900), "Metal Slug by Talha and Maaz", Style::Close), currentPlayer(0)
{
    players[0] = new MarcoRossi();
    players[1] = new Tarma();
    players[2] = new EriKasamoto();
    players[3] = new FiolinaGermi();

    window.setFramerateLimit(60);
    lvl = new char* [height];
    for (int i = 0; i < height; i += 1)
    {
        lvl[i] = new char[width] {'\0'};
    }
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            lvl[j][i] = 'a';
            //air
        }
    }

    for (int i = 0; i < width; i++)
    {
        lvl[height - 2][i] = 'g';
        lvl[height - 1][i] = 'd';
    }

    for (int i = 0; i < width; i++)
    {
        // ground floor
        lvl[height - 2][i] = 'g';
        lvl[height - 1][i] = 'd';
    }

    // wall to walk into from the right
    for (int j = height - 3; j < height - 2; j++)
        lvl[j][20] = 'g';

    // wall to walk into from the left
    for (int j = height - 3; j < height - 2; j++)
        lvl[j][30] = 'g';

    // gap between walls - player should be able to walk through
    // walls at 20 and 30 with open space between them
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

    //music
/*    music.openFromFile("Sprites\\Music\\2.ogg");
    music.setVolume(25);
    music.play();
    music.setLoop(true);
    offset = 0;*/


    enemies = new RebelSoldier(6 * 64, 7 * 64);
}

void metalSlug::applyGravity(char** lvl, int cell_size, int height, int width)
{
    players[currentPlayer]->gravity(lvl, cell_size, height, width);
    enemies->gravity(lvl, cell_size);
}

void metalSlug::updateWorld()
{

    players[currentPlayer]->update(MouseX,MouseY,offset);

    players[currentPlayer]->updateBulltes();
    players[currentPlayer]->drawAndUpdateGrenade(window,offset);

    enemies->gravity(lvl, cell_size);

}

void metalSlug::drawWorld(RenderWindow& window, int offset)
{
    drawBackground();
    drawTiles();


   // players[currentPlayer]->updateAim(MouseX, MouseY,offset);
    players[currentPlayer]->draw(window, offset);
    enemies->updateAndDraw(window,players[currentPlayer]->getX(), players[currentPlayer]->getY()+ players[currentPlayer]->getHeight()/2, lvl, offset);
    players[currentPlayer]->drawBullets(window, offset);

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
        }
        if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();
        if (Keyboard::isKeyPressed(Keyboard::D))
        {
            players[currentPlayer]->moveRight(width, cell_size, lvl, height);
        }
        if (Keyboard::isKeyPressed(Keyboard::A))
        {
            players[currentPlayer]->moveLeft(width, cell_size, lvl, height);
        }
        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            players[currentPlayer]->jump();
        }
        if (Keyboard::isKeyPressed(Keyboard::Space))
        {
            shoot = true;
        }


        window.clear();

        applyGravity(lvl, cell_size, height, width);


                   
       if (shoot)
       {
         players[currentPlayer]->shootBullets();
       }

    /*   if (upCollide(players[currentPlayer]->getX(), players[currentPlayer]->getY(), players[currentPlayer]->getvelX(), players[currentPlayer]->getvelY(), players[currentPlayer]->getWidth(), players[currentPlayer]->getHeight()))
        {
            players[currentPlayer]->setVelY(0);
        }*/
        offset = getScreenOffset(players[currentPlayer]->getX(), players[currentPlayer]->getY(), width, cell_size);
        updateWorld();
        drawWorld(window, offset);

   
   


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

