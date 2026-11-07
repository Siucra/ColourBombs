// ColourBombApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

enum class State {Menu, Playing};

void centreText(sf::Text& text, const sf::RectangleShape& button) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f });

    sf::FloatRect btn = button.getGlobalBounds();
    text.setPosition({ btn.position.x + btn.size.x / 2.f,
        btn.position.y + btn.size.y/2.f});
}

void drawMenu() {
    //main menu
    sf::Font font("assets/GoogleSans.ttf");


    sf::RectangleShape tutorialBtn({ 280.f, 50.f }); //size
    tutorialBtn.setPosition({ 275, 100 });//position
    tutorialBtn.setFillColor(sf::Color::Blue);

    sf::Text tutorialBtnTxt(font);
    tutorialBtnTxt.setString("Tutorial");
    tutorialBtnTxt.setCharacterSize(24);
    tutorialBtnTxt.setFillColor(sf::Color::White);

    centreText(tutorialBtnTxt, tutorialBtn);



    sf::RectangleShape playBtn({ 280.f, 50.f });
    playBtn.setPosition({ 275, 250 }); //position
    playBtn.setFillColor(sf::Color::Blue);


    sf::RectangleShape exitBtn({ 280.f, 50.f });
    exitBtn.setPosition({ 275, 400 }); //position
    exitBtn.setFillColor(sf::Color::Red);


    sf::RenderWindow window(sf::VideoMode({ 800,600 }), "Menu");

    //run the program as long as the window is open
    while (window.isOpen()) {
        //check all the window's events that were triggered since the last iteration of the loop (without this the page becomes unresponsive)
        while (const std::optional event = window.pollEvent())
        {
            //close the window if the user presses the close button
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::White);
        window.draw(tutorialBtn);
        window.draw(tutorialBtnTxt);
        window.draw(playBtn);
        window.draw(exitBtn);
        window.display();

    }

}


int main()
{
    drawMenu();
    sf::RenderWindow window(sf::VideoMode({800,600}),"Colour Bombs");
    State state = State::Menu;

    sf::RectangleShape rectangleLeft({ 50.f, 50.f });
    rectangleLeft.setPosition({ 100.f, 275.f });//position
    rectangleLeft.setFillColor(sf::Color::Magenta);

    sf::RectangleShape rectangleRight({ 50.f, 50.f });
    rectangleRight.setPosition({ 650.f, 275.f }); //position
    rectangleRight.setFillColor(sf::Color::Black);
   
    //run the program as long as the window is open
    while (window.isOpen()) {
		//check all the window's events that were triggered since the last iteration of the loop (without this the page becomes unresponsive)
        while (const std::optional event = window.pollEvent())
        {
			//close the window if the user presses the close button
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::White);
        window.draw(rectangleLeft);
        window.draw(rectangleRight);
        window.display();

    }
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
