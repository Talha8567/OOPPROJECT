#pragma once
#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include "player.h"
#include "menu.h"

using namespace std;
using namespace sf;

class metalSlug
{
private:
	Player player;
	RenderWindow window;
	const int cell_size = 64;
	const int height = 14;
	const int width = 110;
	char** lvl;
	Music music;
	Texture wallTex1;
	Sprite wallSprite1;
	int screenOffset = 0;
	int screen_x = 1600;
	int screen_y = 900;
	int getScreenOffset(const float player_x, const float player_y, const int width, const int cell_size);
public:
	void run();
	metalSlug();
};

metalSlug::metalSlug() : lvl(nullptr), window(VideoMode(1600, 900), "Metal Slug by Talha and Maaz", Style::Close)
{
	window.setFramerateLimit(60);
	lvl = new char* [height];
	for (int i = 0; i < height; i += 1)
	{
		lvl[i] = new char[width] {'\0'};
	}

	lvl[11][5] = 'g';
	lvl[11][6] = 'g';
	lvl[11][7] = 'g';
	lvl[11][8] = 'g';

	wallTex1.loadFromFile("Sprites/blocks/grass_block_side.png");
	wallSprite1.setTexture(wallTex1);

	music.openFromFile("Sprites\\Music\\2.ogg");
	music.setVolume(25);
	music.play();
	music.setLoop(true);
}

void metalSlug::run()
{	
	int currentMenu = 1; //1 for survival, 2 for campaign, 3 for exit
	int currentPlayer = 1; //1 for marcoRossi, 2 for tarma, 3 for eriKasamotom, 4 for fiolinaGermi
	menu(window, currentMenu);
	if (currentMenu == 3) return;
	else if (currentMenu == 1)
	{
		survivalMenu(window, currentPlayer);
	}

	Event ev;
	while (window.isOpen())
	{	
		while (window.pollEvent(ev))
		{
			if (ev.type == Event::Closed)
			{
				window.close();
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape)) window.close();
		if (Keyboard::isKeyPressed(Keyboard::Right))
		{
			player.moveRight();
		}
		if (Keyboard::isKeyPressed(Keyboard::Left))
		{
			player.moveLeft();
		}
		if (Keyboard::isKeyPressed(Keyboard::Up))
		{
			player.jump();
		}
		player.gravity();
		player.update();

		window.clear();
		int offset = getScreenOffset(player.getX(), player.getY(), width, cell_size);
		player.draw(window,offset);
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

    if (deltaOffset + screen_x > width*cell_size)
	   deltaOffset = width*cell_size - (screen_x);


    deltaOffset = deltaOffset - offset;

    offset += (deltaOffset) * 0.2f;

    return (int)offset;

}