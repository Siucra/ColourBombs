// ColourBombApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include <vector>
#include <random>


enum class State {Menu, Playing, GameOver};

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

struct Ball {
	sf::CircleShape shape;
	float speed = 20.f;
	float delay = 0.f;
	bool inRed = false;
	bool inBlack = false;
	sf::Color color;
};

struct Game {
    sf::RectangleShape redSqrZone, blackSqrZone;
    std::vector<Ball>balls;

    int ballsInRed = 0; // counter for red balls in red zone
    int ballsInBlack = 0; // counter for black balls in black zone
    int totalRoundScore = 0; // total score for the round


    std::uniform_real_distribution<float> speedDist{ 8.f, 40.f };   // each ball picks its own
    std::uniform_real_distribution<float> delayDist{ 0.f, 3.f };

    sf::Text gameOverText;
	sf::Text scoreText;

    int dragIndex = -1;
    sf::Vector2f dragOffset;

    sf::Clock spawnClock;
    float nextSpawn = 0.f;
    bool started = false;

    std::mt19937 rng{ std::random_device{}() };
    std::uniform_real_distribution<float> gapDist{ 1.f, 5.f };
    std::uniform_real_distribution<float> xDist{ 160.f, 620.f };

    Game(const sf::Font& font) :gameOverText(font, "Game Over", 48), scoreText(font, "Score: 0", 24) {

        redSqrZone.setSize({ 150.f, 150.f });
        redSqrZone.setPosition({ 0.0f, 275.f });
        redSqrZone.setFillColor(sf::Color::Red);

        blackSqrZone.setSize({ 150.f, 150.f });
        blackSqrZone.setPosition({ 650.f, 275.f });
        blackSqrZone.setFillColor(sf::Color::Black);

        gameOverText.setFillColor(sf::Color::Black);
        sf::FloatRect tb = gameOverText.getLocalBounds();
        gameOverText.setOrigin({ tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f });
        gameOverText.setPosition({ 400.f, 100.f });

        scoreText.setFillColor(sf::Color::Black);
        sf::FloatRect tb2 = scoreText.getLocalBounds();
        scoreText.setOrigin({ tb2.position.x + tb2.size.x / 2.f, tb2.position.y + tb2.size.y / 2.f });
        scoreText.setPosition({ 400.f, 50.f });

    }

    void draw(sf::RenderWindow& window) {
        window.draw(redSqrZone);
        window.draw(blackSqrZone);
        for (const auto& ball : balls)
            window.draw(ball.shape);
        window.draw(scoreText);
    }

    void drawGameOver(sf::RenderWindow& window) {
        draw(window);
        //count score
        window.draw(gameOverText);
    }

    sf::Vector2f clampToWindow(sf::Vector2f pos, float r)const {
        const float w = 800.f, h = 600.f;
        pos.x = std::clamp(pos.x, 0.f, w - 2.f * r);
        pos.y = std::clamp(pos.y, 0.f, h - 2.f * r);
        return pos;
    }

    sf::Vector2f clampToRedBox(sf::Vector2f pos, float r)const {
        sf::FloatRect b = redSqrZone.getGlobalBounds();
        pos.x = std::clamp(pos.x, b.position.x, b.position.x + b.size.x-2.f*r);
        pos.y = std::clamp(pos.y, b.position.y, b.position.y + b.size.x - 2.f * r);
        return pos;
    }

    sf::Vector2f clampToBlackBox(sf::Vector2f pos, float r)const {
        sf::FloatRect b = blackSqrZone.getGlobalBounds();
        pos.x = std::clamp(pos.x, b.position.x, b.position.x + b.size.x - 2.f * r);
        pos.y = std::clamp(pos.y, b.position.y, b.position.y + b.size.x - 2.f * r);
        return pos;
    }

    bool overlapsOthers(sf::Vector2f pos, float r, int ignore = -1) const {
        sf::Vector2f c = pos + sf::Vector2f(r, r);
        for (int i = 0; i < (int)balls.size(); ++i) {
            if (i == ignore) continue;
            // Skip collision check if this ball is in the red box
            if (balls[i].inRed) continue;
            if (balls[i].inBlack) continue;
            float orad = balls[i].shape.getRadius();
            sf::Vector2f oc = balls[i].shape.getPosition() + sf::Vector2f(orad, orad);
            float dx = c.x - oc.x;
            float dy = c.y - oc.y;
            float minDist = r + orad;
            if (dx * dx + dy * dy < minDist * minDist)
                return true;
        }
        return false;
    }

    bool insideRed(const sf::CircleShape& ball)const {
        float r = ball.getRadius();
        sf::Vector2f p = ball.getPosition();
        sf::FloatRect b = redSqrZone.getGlobalBounds();

        return p.x >= b.position.x &&
            p.y >= b.position.y &&
            p.x + 2.f * r <= b.position.x + b.size.x &&
            p.y + 2.f * r <= b.position.y + b.size.y;
    }

    bool insideBlack(const sf::CircleShape& ball)const {
        float r = ball.getRadius();
        sf::Vector2f p = ball.getPosition();
        sf::FloatRect b = blackSqrZone.getGlobalBounds();

        return p.x >= b.position.x &&
            p.y >= b.position.y &&
            p.x + 2.f * r <= b.position.x + b.size.x &&
            p.y + 2.f * r <= b.position.y + b.size.y;
    }

    void handleClick(sf::Vector2f pos) {
        if (redSqrZone.getGlobalBounds().contains(pos))
            onRectangleClicked(0);
        else if (blackSqrZone.getGlobalBounds().contains(pos))
            onRectangleClicked(1);
    }

    void handlePress(sf::Vector2f pos) {
        for (int i = (int)balls.size() - 1;i >= 0;--i) {
            if (!balls[i].inRed && !balls[i].inBlack && balls[i].shape.getGlobalBounds().contains(pos)) {
                dragIndex = i;
                dragOffset = balls[i].shape.getPosition() - pos;
                break;
            }
        }
    }

    void handleMove(sf::Vector2f pos) {
        if (dragIndex == -1) return;
        
        auto& shape = balls[dragIndex].shape;
        float r = shape.getRadius();
        sf::Vector2f current = shape.getPosition();
        sf::Vector2f target = clampToWindow(pos + dragOffset,r);

        if (!overlapsOthers(target, r, dragIndex))
            shape.setPosition(target);
        else if (!overlapsOthers({ target.x, current.y }, r, dragIndex))
            shape.setPosition({ target.x, current.y });
        else if (!overlapsOthers({ current.x, target.y }, r, dragIndex))
            shape.setPosition({ current.x, target.y });
    }

	void handleRelease(State& state) {
		if (dragIndex != -1) {
			Ball& b = balls[dragIndex];
			if (insideRed(b.shape)) {
				b.inRed = true;

				// Game Over if BLACK ball is placed in RED zone
				if (b.color == sf::Color::Black) {
					state = State::GameOver;
				}
			}
			else if (insideBlack(b.shape)) {
				b.inBlack = true;
				// Game Over if MAGENTA ball is placed in BLACK zone
				if (b.color == sf::Color::Magenta) {
					state = State::GameOver;
				}
			}
		}
		dragIndex = -1;
	}

    bool touchingBlack(const sf::CircleShape& ball) const {
		float r = ball.getRadius();
		sf::Vector2f center = ball.getPosition() + sf::Vector2f(r, r); // center of the circle
		sf::FloatRect b = blackSqrZone.getGlobalBounds();

		//closest point on the rectangle to the circle's center
        float closestX = std::clamp(center.x, b.position.x, b.position.x + b.size.x);
		float closestY = std::clamp(center.y, b.position.y, b.position.y + b.size.y);

		float dx = center.x - closestX;
		float dy = center.y - closestY;
		return(dx * dx + dy * dy) < (r * r);
	}

	void clearRedZone() {
		for (const auto& ball : balls) {
			if (ball.inRed) {
				totalRoundScore += 10;
			}
		}
		for (int i = (int)balls.size() - 1; i >= 0; --i) {
			if (balls[i].inRed) {
				balls.erase(balls.begin() + i);
			}
		}
		ballsInRed = 0;
	}

	void clearBlackZone() {
		for (const auto& ball : balls) {
			if (ball.inBlack) {
				totalRoundScore += 10;
			}
		}
		for (int i = (int)balls.size() - 1; i >= 0; --i) {
			if (balls[i].inBlack) {
				balls.erase(balls.begin() + i);
			}
		}
		ballsInBlack = 0;
	}

	void updateScoreDisplay() {
		scoreText.setString("Score: " + std::to_string(totalRoundScore));
	}

	bool spawnBall() {
        const float r = 10.f;
        for (int attempt = 0;attempt < 50; ++attempt) {
            sf::Vector2f pos{ xDist(rng),0.f };
            if (!overlapsOthers(pos, r)) {
                Ball b;
                b.shape.setRadius(r);
                // Randomly choose between Black and Magenta
                sf::Color ballColor = (rng() % 2 == 0) ? sf::Color::Black : sf::Color::Magenta;
                b.color = ballColor;  // Store the color in the Ball struct
                b.shape.setFillColor(ballColor);
                b.shape.setPosition(pos);
                b.speed = speedDist(rng);
                b.delay = delayDist(rng);
                balls.push_back(b);
                return true;
            }
        }
        return false;
    }

    void update(float dt) {
        if (!started) {
            spawnClock.restart();
            started = true;
        }

        if (spawnClock.getElapsedTime().asSeconds() >= nextSpawn) {
            if (spawnBall()) {
                spawnClock.restart();
                nextSpawn = gapDist(rng);
            }
        }

        // Count balls in zones and clear if needed
        ballsInRed = 0;
        ballsInBlack = 0;
        for (const auto& ball : balls) {
            if (ball.inRed) ballsInRed++;
            if (ball.inBlack) ballsInBlack++;
        }

        if (ballsInRed >= 10) clearRedZone();
        if (ballsInBlack >= 10) clearBlackZone();

        // Update score display
        updateScoreDisplay();

        // moving + removing, going backwards so erasing is safe
        for (int i = (int)balls.size() - 1; i >= 0; --i) {
            if (i == dragIndex) continue;

            Ball& b = balls[i];
            if (b.inRed) continue;
            if (b.inBlack) continue;

            if (b.delay > 0.f) { 
                b.delay -= dt;
                continue;
            }
            ballsInRed = 0;
            ballsInBlack = 0;
            totalRoundScore = 0;

		//for loop to count the number of balls in red and black zones
			for (const auto& ball : balls) {
				if (ball.inRed && ball.color == sf::Color::Magenta) {
					ballsInRed++;
                    totalRoundScore++;
				}
				if (ball.inBlack && ball.color == sf::Color::Black) {
					ballsInBlack++;
                    totalRoundScore++;
				}
                if (ballsInRed >= 10) {
                    balls.erase(std::remove_if(balls.begin(), balls.end(), [](const Ball& b) {return b.inRed;}), balls.end());
                    ballsInRed = 0;
                }
                if (ballsInBlack >= 10) {
                    balls.erase(std::remove_if(balls.begin(), balls.end(), [](const Ball& b) {return b.inBlack;}), balls.end());
                    ballsInBlack = 0;
                }

			}


            float r = b.shape.getRadius();
            sf::Vector2f pos = b.shape.getPosition();
            sf::Vector2f next = clampToWindow({ pos.x, pos.y + b.speed * dt }, r);

            if (!overlapsOthers(next, r, i))
                b.shape.setPosition(next);
        }
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800,600 }), "Colour Bombs");
    State state = State::Menu;
    sf::Font font("assets/GoogleSans.ttf");
	sf::Clock frameClock;

    Menu menu(font);
    Game game(font);
 
    //run the program as long as the window is open
    while (window.isOpen()) {
        float dt = frameClock.restart().asSeconds();
        //check all the window's events that were triggered since the last iteration of the loop (without this the page becomes unresponsive)
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f pos = window.mapPixelToCoords(mouse->position);

                if (state == State::Menu)
                    menu.handleClick(pos, window, state);
                else if (state == State::Playing)
                    game.handlePress(pos);
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseMoved>()) {
                if (state == State::Playing)
                    game.handleMove(window.mapPixelToCoords(mouse->position));
                    
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                if (state == State::Playing)
                    game.handleRelease(state);
            }
        }
        window.clear(sf::Color::White);

        if (state == State::Playing)
            game.update(dt);

        if (state == State::Menu)
            menu.draw(window);
        else if (state == State::Playing)
            game.draw(window);
        else if (state == State::GameOver) {
            game.draw(window);
            game.drawGameOver(window);
        }

        window.display();
    }
}