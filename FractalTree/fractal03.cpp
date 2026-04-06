#include <SFML/Graphics.hpp>
#include <cmath>

//--------------------------------------------------
// Recursive tree
void drawTree(sf::RenderWindow& window,
              float x1, float y1,
              float angle, int depth)
{
    const float fork_angle = 20.0f;
    const float base_len = 10.0f;

    if (depth <= 0) return;

    float x2 = x1 + cos(angle * 3.14159265f / 180.0f) * depth * base_len;
    float y2 = y1 + sin(angle * 3.14159265f / 180.0f) * depth * base_len;

    sf::Vertex line[] =
    {
        sf::Vertex(sf::Vector2f(x1, y1), sf::Color::White),
        sf::Vertex(sf::Vector2f(x2, y2), sf::Color::White)
    };

    window.draw(line, 2, sf::Lines);

    drawTree(window, x2, y2, angle - fork_angle, depth - 1);
    drawTree(window, x2, y2, angle + fork_angle, depth - 1);
}

//--------------------------------------------------
// Main
int main()
{
    sf::RenderWindow window(sf::VideoMode(600, 600), "Fractal Tree");

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::Black);

        drawTree(window, 300, 550, -90, 9);

        window.display();
    }

    return 0;
}