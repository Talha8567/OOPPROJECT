#pragma once
class HUD
{
private:
	Font font;
	Font font2;

	Text hpLabel;//TEXT FOR HP:
	Text hpText;// TEXT FOR number of health points(hp)
	Text scoreLabel;
	Text scoreText;
	Text ammoLabel;
	Text ammoText;
	Text currentPlayerLabel;
	Text currentPlayerText;
	int& score;
	Text gamePaused;
	Sprite level1;
	Sprite level2;
	Sprite level3;
	Texture level1Tex, level2Tex, level3Tex;
	Sprite devModeSp;
	Texture devModeTex;

	Sprite activeGun;
	Texture texPistol, texRPG, texHMG;
public:
	HUD(int& scoree) : score(scoree)
	{
		font.loadFromFile("Sprites\\FONTS\\font2.otf");
		font2.loadFromFile("Sprites\\FONTS\\font1.otf");
		hpLabel.setFont(font);
		hpLabel.setString("HP:");
		hpLabel.setPosition(8, 8);
		hpLabel.setCharacterSize(60);
		hpText.setFont(font);
		hpText.setCharacterSize(60);
		hpText.setPosition(150, 8);

		ammoLabel.setFont(font);
		ammoLabel.setString("Ammo:");
		ammoLabel.setPosition(8, 65);
		ammoLabel.setCharacterSize(60);
		ammoText.setFont(font);
		ammoText.setCharacterSize(60);
		ammoText.setPosition(320, 60);

		scoreLabel.setFont(font);
		scoreLabel.setString("Score:");
		scoreLabel.setPosition(8, 125);
		scoreLabel.setCharacterSize(60);
		scoreText.setFont(font);
		scoreText.setCharacterSize(60);
		scoreText.setPosition(320, 125);

		////////////////////////////////////////////////////////////
		currentPlayerLabel.setFont(font);
		currentPlayerLabel.setString("current player:");
		currentPlayerLabel.setPosition(8, 180);
		currentPlayerLabel.setCharacterSize(60);
		currentPlayerText.setFont(font);
		currentPlayerText.setCharacterSize(60);
		currentPlayerText.setFillColor(Color::White);
		currentPlayerText.setPosition(8, 180);

		gamePaused.setFont(font2);
		gamePaused.setString("game paused");
		gamePaused.setPosition(380, 420);
		gamePaused.setFillColor(Color::Red);
		gamePaused.setCharacterSize(140);

		level1Tex.loadFromFile("Sprites\\levelTextSprites\\level1.png");
		level1.setTexture(level1Tex);
		level2Tex.loadFromFile("Sprites\\levelTextSprites\\level2.png");
		level2.setTexture(level2Tex);
		level3Tex.loadFromFile("Sprites\\levelTextSprites\\level3.png");
		level3.setTexture(level3Tex);

		devModeTex.loadFromFile("Sprites\\devMode.png");
		devModeSp.setTexture(devModeTex);

		texPistol.loadFromFile("Sprites\\gunSprites\\pistol.png");
		texHMG.loadFromFile("Sprites\\gunSprites\\hmg.png");
		texRPG.loadFromFile("Sprites\\gunSprites\\rpg.png");
	}

	void draw(RenderWindow& window);
	void updateColors(float hp, int ammo);
	void update(int hp, int ammo, int currentPlayer, Player* players[4], char* type);
	void drawPaused(RenderWindow& window);
	void drawLevel1(RenderWindow& window);
	void drawLevel2(RenderWindow& window);
	void drawLevel3(RenderWindow& window);
	void devModeDraw(RenderWindow& window);
};
void HUD::devModeDraw(RenderWindow& window)
{
	devModeSp.setPosition(500, -50);
	devModeSp.setScale(0.3f, 0.3f);
	window.draw(devModeSp);
}

void HUD::drawLevel1(RenderWindow& window)
{
	level1.setPosition(1230, 8);
	level1.setScale(0.3f, 0.3f);
	window.draw(level1);
}

void HUD::drawLevel2(RenderWindow& window)
{
	level2.setPosition(1230, 8);
	level2.setScale(0.3f, 0.3f);
	window.draw(level2);
}
void HUD::drawLevel3(RenderWindow& window)
{
	level3.setPosition(1230, 8);
	level3.setScale(0.3f, 0.3f);
	window.draw(level3);
}
void HUD::drawPaused(RenderWindow& window)
{
	window.draw(gamePaused);
}
void HUD::update(int hp, int ammo, int currentPlayer, Player* players[4], char* type)
{
	scoreText.setString(to_string(score));
	hpText.setString(to_string(hp));
	if (hp > 30)
		hpText.setFillColor(Color::Green);
	else if (hp > 15)
		hpText.setFillColor(Color::Yellow);
	else
		hpText.setFillColor(Color::Red);

	if (ammo >= 1000)
		ammoText.setString("INF");
	else
		ammoText.setString(to_string(ammo));

	if (currentPlayer == 0)
	{
		{
			if (players[currentPlayer]->isAlive())
			{
				currentPlayerText.setString("marco rossi");
				currentPlayerText.setFillColor(Color::White);
			}
			else
			{
				currentPlayerText.setString("marco rossi");
				currentPlayerText.setFillColor(Color::Red);

			}
		}
	}
	else if (currentPlayer == 1)
	{
		if (players[currentPlayer]->isAlive())
		{
			currentPlayerText.setString("tarma");
			currentPlayerText.setFillColor(Color::White);
		}
		else
		{
			currentPlayerText.setString("tarma");
			currentPlayerText.setFillColor(Color::Red);

		}
	}
	else if (currentPlayer == 2)
	{
		if (players[currentPlayer]->isAlive())
		{
			currentPlayerText.setString("eri kasamoto");
			currentPlayerText.setFillColor(Color::White);
		}
		else
		{
			currentPlayerText.setString("eri kasamoto");
			currentPlayerText.setFillColor(Color::Red);

		}
	}
	else if (currentPlayer == 3)
	{
		if (players[currentPlayer]->isAlive())
		{
			currentPlayerText.setString("fio germi");
			currentPlayerText.setFillColor(Color::White);
		}
		else
		{
			currentPlayerText.setString("fio germi");
			currentPlayerText.setFillColor(Color::Red);

		}
	}

	if (strCmp(type, "Pistol"))
	{
		activeGun.setTexture(texPistol, true);
	}
	else if (strCmp(type, "HMG"))
	{
		activeGun.setTexture(texHMG, true);
	}
	else if (strCmp(type, "RocketLauncher"))
	{
		activeGun.setTexture(texRPG, true);
	}
	activeGun.setPosition(8, 800);
	activeGun.setScale(0.3f, 0.3f);
}
void HUD::draw(RenderWindow& window)
{
	window.draw(hpLabel);
	window.draw(ammoLabel);
	window.draw(scoreLabel);
	window.draw(hpText);
	window.draw(ammoText);
	window.draw(scoreText);
	window.draw(currentPlayerText);
	window.draw(activeGun);
}