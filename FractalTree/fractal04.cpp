#include <SFML/Graphics.hpp>
#include <cmath>

//--------------------------------------------------
// Constants (same as PureBasic)
const float SPREAD_ANG = 35.0f;
const float SCALING_FACTOR = 0.75f;
const float DEG_TO_RAD = 3.14159265f / 180.0f;

const int WIDTH = 500;
const int HEIGHT = 375;
const float INIT_SIZE = 100.0f;

//--------------------------------------------------
// Recursive tree
void drawTree(sf::RenderTexture& texture,
              float x1, float y1,
              float size, float theta, int depth)
{
    float x2 = x1 + cos(theta * DEG_TO_RAD) * size;
    float y2 = y1 + sin(theta * DEG_TO_RAD) * size;

    sf::Vertex line[] =
    {
        sf::Vertex(sf::Vector2f(x1, y1), sf::Color::White),
        sf::Vertex(sf::Vector2f(x2, y2), sf::Color::White)
    };

    texture.draw(line, 2, sf::Lines);

    if (depth <= 0) return;

    // left branch
    drawTree(texture, x2, y2,
             size * SCALING_FACTOR,
             theta - SPREAD_ANG,
             depth - 1);

    // right branch
    drawTree(texture, x2, y2,
             size * SCALING_FACTOR,
             theta + SPREAD_ANG,
             depth - 1);
}

//--------------------------------------------------
// Main
int main()
{
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Fractal Tree");

    // Create off-screen image (like PureBasic Image)
    sf::RenderTexture texture;
    texture.create(WIDTH, HEIGHT);
    texture.clear(sf::Color::Black);

    // Draw tree once
    drawTree(texture, WIDTH / 2.0f, HEIGHT, INIT_SIZE, -90.0f, 9);

    texture.display();

    sf::Sprite sprite(texture.getTexture());

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        window.draw(sprite);
        window.display();
    }

    return 0;
}