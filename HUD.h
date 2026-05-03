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
	}

	void draw(RenderWindow& window);
	void updateColors(float hp, int ammo);
	void update(int hp, int ammo, int currentPlayer);
	void drawPaused(RenderWindow& window);
};

void HUD::drawPaused(RenderWindow& window)
{
	window.draw(gamePaused);
}
void HUD::update(int hp, int ammo, int currentPlayer)
{
	scoreText.setString(to_string(score));
	hpText.setString(to_string(hp));
	if (hp > 30)
		hpText.setFillColor(Color::Green);
	else if (hp > 15)
		hpText.setFillColor(Color::Yellow);
	else
		hpText.setFillColor(Color::Red);

	if (ammo >= 100000)
		ammoText.setString("INF");
	else
		ammoText.setString(to_string(ammo));

	if (currentPlayer == 0)
		currentPlayerText.setString("marco rossi");
	else if (currentPlayer == 1)
		currentPlayerText.setString("tarma");
	else if (currentPlayer == 2)
		currentPlayerText.setString("eri kasamoto");
	else if (currentPlayer == 3)
		currentPlayerText.setString("fio germi");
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
	//window.draw(currentPlayerLabel);
}