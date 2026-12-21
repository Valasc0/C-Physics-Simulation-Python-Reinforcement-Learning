#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>
// Bir kemiğin fiziksel özellikleri
struct bone
{
    std::vector<sf::Vector2f> forces;
    sf::Vector2f netForce ;
    sf::Vector2f position; // Kemiğin konumu
    sf::Vector2f velocity;            // Doğrusal hızı
    
    float angle = 0.f;                // Dönüş açısı (radyan)
    sf::Vector2f angularVelocity;     // Açısal hızı
    float maxAngle;

    float length = 50.f;              // Kemiğin uzunluğu
    float mass = 1.f;                 // Kemiğin kütlesi

    sf::Vector2f torque ;

    sf::Vector2f startPoint;
    sf::Vector2f endPoint;

    int parentBone;




};