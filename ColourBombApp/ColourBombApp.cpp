// ColourBombApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

enum class State {Menu, Playing};

void onRectangleClicked(int rectangleId) {
    // rectangleId: 0 for left square, 1 for right square
    if (rectangleId == 0) {
        std::cout << "Left rectangle clicked\n";
    }
    else if (rectangleId == 1) {
        std::cout << "Right rectangle clicked\n";
    }
}

void centreText(sf::Text& text, const sf::RectangleShape& button) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f });

    sf::FloatRect btn = button.getGlobalBounds();
    text.setPosition({ btn.position.x + btn.size.x / 2.f,
        btn.position.y + btn.size.y/2.f});
}

struct Menu {
	sf::RectangleShape tutorialBtn,playBtn,exitBtn;
	sf::Text tutorialBtnTxt, playBtnTxt, exitBtnTxt;

    Menu(const sf::Font& font) :
        tutorialBtnTxt(font, "Tutorial", 24),
        playBtnTxt(font, "Play", 24),
        exitBtnTxt(font, "Exit", 24)
    {
        tutorialBtn.setSize({280.f,50.f});
        tutorialBtn.setPosition({ 275.f,100.f });
        tutorialBtn.setFillColor(sf::Color::Blue);

        playBtn.setSize({ 280.f,50.f });
        playBtn.setPosition({ 275.f,250.f });
        playBtn.setFillColor(sf::Color::Blue);

        exitBtn.setSize({ 280.f,50.f });
        exitBtn.setPosition({ 275.f,400.f });
        exitBtn.setFillColor(sf::Color::Blue);

        centreText(tutorialBtnTxt, tutorialBtn);
        centreText(playBtnTxt, playBtn);
        centreText(exitBtnTxt, exitBtn);

    }

    void draw(sf::RenderWindow& window) {
        window.draw(tutorialBtn);
        window.draw(tutorialBtnTxt);
        window.draw(playBtn);
        window.draw(playBtnTxt);
        window.draw(exitBtn);
        window.draw(exitBtnTxt);
    }

    void handleClick(sf::Vector2f pos, sf::RenderWindow& window, State& state) {
        if (tutorialBtn.getGlobalBounds().contains(pos))
            std::cout << "Tutorial Clicked\n";//test msg for console

        else if (playBtn.getGlobalBounds().contains(pos))
            state = State::Playing;

        else if (exitBtn.getGlobalBounds().contains(pos))
            window.close();
    }

};

struct Game {
	sf::RectangleShape redSqrZone, blackSqrZone;

    Game() {
		redSqrZone.setSize({ 50.f, 50.f });
		redSqrZone.setPosition({ 100.f, 275.f });
		redSqrZone.setFillColor(sf::Color::Red);

		blackSqrZone.setSize({ 50.f, 50.f });
		blackSqrZone.setPosition({ 650.f, 275.f });
		blackSqrZone.setFillColor(sf::Color::Black);
	    }

	void draw(sf::RenderWindow& window) {
		window.draw(redSqrZone);
		window.draw(blackSqrZone);
	}

	void handleClick(sf::Vector2f pos) {
		if (redSqrZone.getGlobalBounds().contains(pos))
			onRectangleClicked(0);
		else if (blackSqrZone.getGlobalBounds().contains(pos))
			onRectangleClicked(1);
	}
};


int main(){
    sf::RenderWindow window(sf::VideoMode({800,600}),"Colour Bombs");
    State state = State::Menu;
    sf::Font font("assets/GoogleSans.ttf");

    Menu menu(font);
    Game game;
   
	//run the program as long as the window is open
	while (window.isOpen()) {
		//check all the window's events that were triggered since the last iteration of the loop (without this the page becomes unresponsive)
        while (const std::optional event = window.pollEvent()) {
            //close the window if the user presses the close button
            if (event->is<sf::Event::Closed>())
                window.close();

            // Handle mouse click events
            if (event->is<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

                if (state == State::Menu)
                    menu.handleClick(pos, window, state);
                else if (state == State::Playing)
                    game.handleClick(pos);

            }

            window.clear(sf::Color::White);

            if (state == State::Menu)
                menu.draw(window);
            else if (state == State::Playing)
                game.draw(window);



            window.display();
        }
    }
}