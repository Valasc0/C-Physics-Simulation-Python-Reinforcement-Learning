#include "Renderer.h"

// Renderer nesnesini pencereye bağla
Renderer::Renderer(sf::RenderWindow& window)
    : window(window)
{
}

// Kemikleri ekrana çiz
void Renderer::drawBones(const std::vector<bone>& bones)
{
    // Listedeki bütün kemikleri sırayla dolaş
    for (std::size_t i = 0; i < bones.size(); i++)
    {
        // Kemiğin uzunluğunu al
        float length = bones[i].length;

        sf::RectangleShape shape(sf::Vector2f(length, 6.f));

        // Dikdörtgenin merkezini ayarla
        shape.setOrigin(sf::Vector2f(length / 2.f, 3.f));

        // Kemiğin konumunu ayarla
        shape.setPosition(bones[i].position);

        // Açıyı radyandan dereceye çevir
        shape.setRotation(bones[i].angle * 180.f / 3.14159265f);

        // Kemiğin rengini ayarla
        shape.setFillColor(sf::Color::White);
        
        window.draw(shape);
    }
}


void Renderer::drawJoints(const std::vector<joint>& joints){
    for(std::size_t i = 0; i<joints.size(); i++){


        
        sf::Vector2f anchor=  joints[i].anchor;

        sf::CircleShape joint(
            5.f
        );

        joint.setFillColor(sf::Color::Yellow);
        
        joint.setPosition(anchor);

        window.draw(joint);

    }
}


    
