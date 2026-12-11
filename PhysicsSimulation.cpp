#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>
#include <vector>

class Ball {
public:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float radius;
    float mass;

    Ball(float r, sf::Vector2f pos, sf::Vector2f vel, sf::Color color) {
        radius = r;
        mass = r; 

        shape.setRadius(radius);
        shape.setFillColor(color);
        shape.setOrigin({ radius, radius });
        shape.setPosition(pos);

        velocity = vel;
    }

    void update() {
        shape.move(velocity);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }

    void handleWallCollision(int windowWidth, int windowHeight) {
        sf::Vector2f pos = shape.getPosition();

        if (pos.x - radius < 0) {
            shape.setPosition({ radius, pos.y });
            velocity.x *= -1;
        }
        else if (pos.x + radius > windowWidth) {
            shape.setPosition({ (float)windowWidth - radius, pos.y });
            velocity.x *= -1;
        }

        if (pos.y - radius < 0) {
            shape.setPosition({ pos.x, radius });
            velocity.y *= -1;
        }
        else if (pos.y + radius > windowHeight) {
            shape.setPosition({ pos.x, (float)windowHeight - radius });
            velocity.y *= -1;
        }
    }
};

void resolveCollision(Ball& b1, Ball& b2) {
    sf::Vector2f pos1 = b1.shape.getPosition();
    sf::Vector2f pos2 = b2.shape.getPosition();

    float dx = pos2.x - pos1.x;
    float dy = pos2.y - pos1.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    float minDist = b1.radius + b2.radius;

    if (distance < minDist && distance > 0.0f) {
        float totalMass = b1.mass + b2.mass;

        float overlap = minDist - distance;
        float nx = dx / distance;
        float ny = dy / distance;

        b1.shape.move(sf::Vector2f(-nx * overlap * (b2.mass / totalMass), -ny * overlap * (b2.mass / totalMass)));
        b2.shape.move(sf::Vector2f(nx * overlap * (b1.mass / totalMass), ny * overlap * (b1.mass / totalMass)));

        sf::Vector2f kx = b1.velocity - b2.velocity;
        float p = 2.0f * (nx * kx.x + ny * kx.y) / totalMass;

        b1.velocity -= p * b2.mass * sf::Vector2f(nx, ny);
        b2.velocity += p * b1.mass * sf::Vector2f(nx, ny);
    }
}

int main() {
    const int windowWidth = 800;
    const int windowHeight = 600;

    sf::RenderWindow window(
        sf::VideoMode({ (unsigned int)windowWidth, (unsigned int)windowHeight }),
        "Physics Simulation - Class Structure"
    );
    window.setFramerateLimit(60);

    Ball ball1(30.f, { 200.f, 300.f }, { 4.f, 2.f }, sf::Color::Blue);
    Ball ball2(40.f, { 600.f, 300.f }, { -3.f, -2.5f }, sf::Color::Red);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        ball1.update();
        ball2.update();

        ball1.handleWallCollision(windowWidth, windowHeight);
        ball2.handleWallCollision(windowWidth, windowHeight);

        resolveCollision(ball1, ball2);

        window.clear(sf::Color::Black);
        ball1.draw(window);
        ball2.draw(window);
        window.display();
    }

    return 0;
}