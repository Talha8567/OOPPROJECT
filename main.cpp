#include <iostream>
#include <fstream>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "metalSlug.h"
#include "menu.h"
using namespace sf;
using namespace std;

int screen_x = 1600;
int screen_y = 900;


int main()
{
    metalSlug game;
    game.run();
    
    return 0;
}




