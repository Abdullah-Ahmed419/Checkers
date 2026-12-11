
#include <SFML/Graphics.hpp>

int main()
{
    const int squareSize = 80;
    const int boardSize = 8;

    sf::RenderWindow window(
        sf::VideoMode(640, 640),
        "Checkers Board"
    );

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();

        for (int row = 0; row < boardSize; row++)
        {
            for (int col = 0; col < boardSize; col++)
            {
                sf::RectangleShape square(
                    sf::Vector2f(squareSize, squareSize)
                );

                square.setPosition(col * squareSize,row * squareSize);

                if ((row + col) % 2 == 0)
                    square.setFillColor(sf::Color(240, 217, 181));
                else
                    square.setFillColor(sf::Color(121, 82, 56));

                window.draw(square);
            }
        }

        window.display();
    }

    return 0;
}
