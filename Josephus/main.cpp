#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <cmath>

// Josephus (k = 2) — SFML 3

static int josephus_survivor_k2(int n) {
    if (n <= 0) return -1;
    int p = 1;
    while ((p << 1) <= n) p <<= 1;
    return 2 * (n - p) + 1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    std::cout << "Ingresa el numero de soldados (N > 0): ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Entrada invalida. Adios.\n";
        return 1;
    }

    const int survivor = josephus_survivor_k2(n);
    std::cout << "Sobreviviente (k=2): " << survivor << "\n";

    const unsigned width = 900;
    const unsigned height = 700;

    sf::RenderWindow window(sf::VideoMode({ width, height }), "Josephus (k=2) - SFML 3");
    window.setFramerateLimit(60);

    // Geometría
    const float ringRadius = 260.f;
    const sf::Vector2f center = { width * 0.5f, height * 0.5f };
    const float soldierRadius = 10.f;
    const float twoPi = 6.28318530717958647692f;

    // Soldados
    std::vector<sf::CircleShape> soldiers;
    soldiers.reserve(static_cast<size_t>(n));
    std::vector<bool> alive(static_cast<size_t>(n), true);

    for (int i = 0; i < n; ++i) {
        const float angle = i * (twoPi / n) - 1.5707963267948966f; // iniciar "arriba"
        const sf::Vector2f pos = {
            center.x + ringRadius * std::cos(angle),
            center.y + ringRadius * std::sin(angle)
        };

        sf::CircleShape c(soldierRadius);
        c.setOrigin({ soldierRadius, soldierRadius });
        c.setPosition(pos);
        c.setFillColor(sf::Color(20, 80, 220)); // azul
        c.setOutlineThickness(2.f);
        c.setOutlineColor(sf::Color(200, 200, 240));
        soldiers.push_back(c);
    }

    // Estado Josephus (k=2)
    int remaining = n;
    int currentIndex = 0;  // empieza en el 0 (soldado 1)
    int stepCount = 0;  // contamos vivos; cuando llega a 2, eliminamos

    auto advanceToNextAlive = [&](int idx) {
        if (remaining <= 0) return idx;
        int i = idx;
        do {
            i = (i + 1) % n;
        } while (!alive[static_cast<size_t>(i)]);
        return i;
        };

    auto killOneStepK2 = [&]() {
        if (remaining <= 1) return;
        while (true) {
            if (alive[static_cast<size_t>(currentIndex)]) {
                stepCount += 1;
                if (stepCount == 2) {
                    // eliminar
                    alive[static_cast<size_t>(currentIndex)] = false;
                    soldiers[static_cast<size_t>(currentIndex)].setFillColor(sf::Color(200, 30, 30)); // rojo
                    remaining -= 1;
                    stepCount = 0;
                    if (remaining > 0) {
                        currentIndex = advanceToNextAlive(currentIndex);
                    }
                    break;
                }
            }
            currentIndex = advanceToNextAlive(currentIndex);
        }
        };

    // Detección de flanco para 'K'
    bool kWasDown = false;

    while (window.isOpen()) {
        // BOMBEAR EVENTOS (API SFML 3)
        while (auto ev = window.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Esc para cerrar (Scancodes en SFML 3)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Escape)) {
            window.close();
        }

        // Tecla K con flanco para eliminar
        const bool kNow = sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::K);
        if (kNow && !kWasDown) {
            killOneStepK2();
            if (remaining == 1) {
                for (int i = 0; i < n; ++i) {
                    if (alive[static_cast<size_t>(i)]) {
                        soldiers[static_cast<size_t>(i)].setFillColor(sf::Color(40, 200, 60)); // verde
                        break;
                    }
                }
            }
        }
        kWasDown = kNow;

        // Dibujo
        window.clear(sf::Color(16, 18, 22));

        for (const auto& c : soldiers) {
            window.draw(c);
        }

        // Marcador del índice actual (si hay más de uno)
        if (remaining > 1 && alive[static_cast<size_t>(currentIndex)]) {
            sf::CircleShape marker(soldierRadius * 0.5f);
            marker.setOrigin({ soldierRadius * 0.5f, soldierRadius * 0.5f });
            marker.setPosition(soldiers[static_cast<size_t>(currentIndex)].getPosition());
            marker.setFillColor(sf::Color(240, 240, 80)); // amarillo
            window.draw(marker);
        }

        window.display();
    }

    return 0;
}
