#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
using namespace sf;

void menu(RenderWindow& window, int& currentMenu)
{
	Texture spriteCampaign, spriteSurvival, spriteExit;
	Sprite campaign, exit, survival;

	spriteCampaign.loadFromFile("Sprites\\menuSprites\\menuCampaignSprite.png");
	spriteSurvival.loadFromFile("Sprites\\menuSprites\\menuSurvivalSprite.png");
	spriteExit.loadFromFile("Sprites\\menuSprites\\menuExitSprite.png");

	campaign.setTexture(spriteCampaign);
	exit.setTexture(spriteExit);
	survival.setTexture(spriteSurvival);


	window.clear();
	Event e;

	while (window.isOpen())
	{
		while (window.pollEvent(e))
		{
			if (e.type == Event::Closed) window.close();
			if (e.type == Event::KeyPressed)
			{
				if (e.key.code == Keyboard::Escape) window.close();
				if (e.key.code == Keyboard::Enter) return;
				if (e.key.code == Keyboard::Down)
				{
					currentMenu++;
					if (currentMenu >= 4) currentMenu = 1;
				}
				if (e.key.code == Keyboard::Up)
				{
					currentMenu--;
					if (currentMenu <= 0) currentMenu = 3;
				}
			}
		}

		window.clear();
		if (currentMenu == 1) window.draw(survival);
		else if (currentMenu == 2) window.draw(campaign);
		else if (currentMenu == 3) window.draw(exit);
		window.display();
	}

}

void survivalMenu(RenderWindow& window, int& currentPlayer)
{
	window.clear();
	Texture spriteMarco, spriteTarma, spriteEri, spriteFio;
	Sprite marco, tarma, fio, eri;

	spriteMarco.loadFromFile("Sprites\\menuSprites\\menuMarcoSprite.png");
	spriteTarma.loadFromFile("Sprites\\menuSprites\\menuTarmaSprite.png");
	spriteEri.loadFromFile("Sprites\\menuSprites\\menuEriSprite.png");
	spriteFio.loadFromFile("Sprites\\menuSprites\\menuFioSprite.png");

	marco.setTexture(spriteMarco);
	tarma.setTexture(spriteTarma);
	eri.setTexture(spriteEri);
	fio.setTexture(spriteFio);


	Event e;

	while (window.isOpen())
	{
		while (window.pollEvent(e))
		{
			if (e.type == Event::Closed) window.close();
			if (e.type == Event::KeyPressed)
			{
				if (e.key.code == Keyboard::Escape) window.close();
				if (e.key.code == Keyboard::Enter) return;
				if (e.key.code == Keyboard::Left)
				{
					currentPlayer--;
					if (currentPlayer < 0) currentPlayer = 3;
				}
				if (e.key.code == Keyboard::Right)
				{
					currentPlayer++;
					if (currentPlayer >= 4) currentPlayer = 0;
				}
			}
		}

		window.clear();
		if (currentPlayer == 0) window.draw(marco);
		else if (currentPlayer == 1) window.draw(tarma);
		else if (currentPlayer == 2) window.draw(eri);
		else if (currentPlayer == 3) window.draw(fio);
		window.display();
	}
}


void gameOverMenu(RenderWindow& window, int& choice)
{
	Texture gameOverExit;
	Texture gameOverAgain;
	Sprite backGroundExit;
	Sprite backGroundAgain;

	gameOverExit.loadFromFile("Sprites\\menuSprites\\gameOverExit.png");
	gameOverAgain.loadFromFile("Sprites\\menuSprites\\gameOverAgain.png");
	backGroundAgain.setTexture(gameOverAgain);
	backGroundExit.setTexture(gameOverExit);


	Event e;
	while (window.isOpen())
	{
		while (window.pollEvent(e))
		{
			if (e.type == Event::Closed)
				window.close();
			if (e.key.code == Keyboard::Escape)
				window.close();

			if (e.type == Event::KeyPressed)
			{
				if (e.key.code == Keyboard::Enter)
					return;

				if (e.key.code == Keyboard::Up || e.key.code == Keyboard::Down)
				{
					choice++;
					if (choice > 2) choice = 1;
				}
			}
		}

		window.clear();
		if (choice == 1)
			window.draw(backGroundAgain);
		else
			window.draw(backGroundExit);
		window.display();
	}
}