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

	Text gc;//grenade count
	Text gcl;//grenade count label
	Sprite gcS;//grenade count sprite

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
		hpLabel.setCharacterSize(40);
		hpText.setFont(font);
		hpText.setCharacterSize(40);
		hpText.setPosition(120, 8);

		ammoLabel.setFont(font);
		ammoLabel.setString("Ammo:");
		ammoLabel.setPosition(8, 65);
		ammoLabel.setCharacterSize(40);
		ammoText.setFont(font);
		ammoText.setCharacterSize(40);
		ammoText.setPosition(220, 65);

		scoreLabel.setFont(font);
		scoreLabel.setString("Score:");
		scoreLabel.setPosition(8, 125);
		scoreLabel.setCharacterSize(40);
		scoreText.setFont(font);
		scoreText.setCharacterSize(40);
		scoreText.setPosition(220, 125);

		////////////////////////////////////////////////////////////
		currentPlayerLabel.setFont(font);
		currentPlayerLabel.setString("current player:");
		currentPlayerLabel.setPosition(8, 180);
		currentPlayerLabel.setCharacterSize(40);
		currentPlayerText.setFont(font);
		currentPlayerText.setCharacterSize(40);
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

		gcl.setString("Grenades:");
		gcl.setCharacterSize(40);
		gcl.setPosition(8, 230);
		gc.setFont(font);
		gc.setCharacterSize(40);
		gcl.setFont(font);
		gc.setPosition(350, 230);
		gcl.setFillColor(Color::White);
	}

	void draw(RenderWindow& window);
	void updateColors(float hp, int ammo);
	void update(int hp, int ammo, int currentPlayer, Player* players[4], char* type, int gCount);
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
void HUD::update(int hp, int ammo, int currentPlayer, Player* players[4], char* type, int gCount)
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
	{
		ammoText.setString("INF");
		ammoText.setFillColor(Color::White);
	}
	else
	{
		if (ammo > 0)
		{
			ammoText.setString(to_string(ammo));
			ammoText.setFillColor(Color::White);
		}
		else
		{
			ammoText.setString(to_string(ammo));
			ammoText.setFillColor(Color::Red);
		}
	}

	if (currentPlayer == 0)
	{	
		currentPlayerText.setString("marco rossi");
		if (players[0]->getLives() == 2)
			currentPlayerText.setFillColor(Color::White);
		else
			currentPlayerText.setFillColor(Color::Red);
	}
	else if (currentPlayer == 1)
	{	
		currentPlayerText.setString("tarma");
		if (players[1]->getLives() == 2)
			currentPlayerText.setFillColor(Color::White);
		else
			currentPlayerText.setFillColor(Color::Red);
	}
	else if (currentPlayer == 2)
	{
		currentPlayerText.setString("eri kasamoto");
		if (players[2]->getLives() == 2)
			currentPlayerText.setFillColor(Color::White);
		else
			currentPlayerText.setFillColor(Color::Red);
	}
	else if (currentPlayer == 3)
	{
		currentPlayerText.setString("fio germi");
		if (players[3]->getLives() == 2)
			currentPlayerText.setFillColor(Color::White);
		else
			currentPlayerText.setFillColor(Color::Red);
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

	gc.setString(to_string(gCount));

	if (gCount <= 0)
	{
		gc.setFillColor(Color::Red);
	}
	else
	{
		gc.setFillColor(Color::White);
	}

	gcl.setFillColor(Color::White);
	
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
	window.draw(gcl);
	window.draw(gc);
}