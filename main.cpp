// Chaos Game - Sierpinski Triangle
// Partner 1: Your Name
// Partner 2: Partner Name

// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;

	Font font;
	if (!font.loadFromFile("arial.ttf"))
	{
		cout << "Error loading font" << endl;
	}
	Text instructions;
	instructions.setFont(font);
	instructions.setCharacterSize(24);
	instructions.setFillColor(Color::White);
	instructions.setPosition(10.f, 10.f);
	instructions.setString("Click 3 vertices of a triangle");

	srand(static_cast<unsigned>(time(nullptr)));

	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
				if (event.mouseButton.button == sf::Mouse::Left)
				{
				    std::cout << "the left button was pressed" << std::endl;
				    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
				    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
				    if(vertices.size() < 3)
				    {
						vertices.push_back(Vector2f(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)));
				    }
				    else if(vertices.size() == 3 && points.size() == 0)
				    {
						points.push_back(Vector2f(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)));
				    }
				}
		    }
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		if(points.size() > 0 && vertices.size() == 3)
		{
		    for (int i = 0; i < 200; ++i)
		    {
				Vector2f current = points.back();
				int index = rand() % 3;
				Vector2f v = vertices[index];
				Vector2f newPoint(
					(current.x + v.x) / 2.f,
					(current.y + v.y) / 2.f
				);
				points.push_back(newPoint);
		    }
		}

		if (vertices.size() < 3)
		{
			instructions.setString("Click 3 vertices of a triangle");
		}
		else if (vertices.size() == 3 && points.size() == 0)
		{
			instructions.setString("Click a 4th point to start the chaos game");
		}
		else
		{
			instructions.setString("Chaos game running... Press ESC to quit");
		}
	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();

		for(int i = 0; i < static_cast<int>(vertices.size()); i++)
		{
		    RectangleShape rect(Vector2f(10.f,10.f));
		    rect.setPosition(Vector2f(vertices[i].x - 5.f, vertices[i].y - 5.f));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}

		for (int i = 0; i < static_cast<int>(points.size()); i++)
		{
			RectangleShape pointShape(Vector2f(2.f, 2.f));
			pointShape.setPosition(points[i].x, points[i].y);
			pointShape.setFillColor(Color::Green);
			window.draw(pointShape);
		}

		window.draw(instructions);

		window.display();
	}
}
