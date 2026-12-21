#include <SFML/Graphics.hpp>
#include "graphics/Renderer.h"
#include "physics/PhysicsWorld.h"
#include "Cpp-AI/AIController.h"
#include <iostream>

int main()
{
    
    sf::RenderWindow window(
        sf::VideoMode(1920, 1080),
        "AI Motion Lab"
    );

        
    PhysicsWorld physics;
    AIController ai(physics);
    ai.connectToServer();
    
    Renderer renderer(window);
    sf::Clock clock;

    while (window.isOpen())
    {
        
        sf::Event event;

        float deltaTime = clock.restart().asSeconds();
        while (window.pollEvent(event))
        {

            if (event.type == sf::Event::Closed)
                window.close();
        }

        std::vector<joint> joints = physics.getJoints();
        std::vector<bone> bones = physics.getBones();
        std::array<float, 20> actions{};

        std::string state = "STATE";
        for(size_t i = 0; i< bones.size();i++){
            state += " ";
            state += std::to_string(i);
            state += " ";
            state += std::to_string(bones[i].position.x);
            state += " ";
            state += std::to_string(bones[i].position.y);
            state += " ";
            state += std::to_string(bones[i].angle);
        }
        state += '\n';

        ai.sendState(state);
        
        
        // get actions from py
        if (ai.receiveAction(actions))
        {   
            ai.executeAction(actions); //Apply forces
        }else{
            std::cout<<"Action received failed!"<<std::endl;
        }
        
        physics.update(deltaTime);
        window.clear(sf::Color(25, 25, 35));
        
        
        renderer.drawBones(physics.getBones());        
        renderer.drawJoints(physics.getJoints());

        // Zemin
        sf::RectangleShape ground(sf::Vector2f(1920.f, 5.f));

        // Konum
        ground.setPosition(0.f, 920.f);

        // Renk
        ground.setFillColor(sf::Color::White);

        // Çiz
        window.draw(ground);

            
        // Çizimi ekranda göster
        window.display();
    }

        return 0;
}