#pragma once


#include "../physics/Bone.h"
#include "../physics/Joint.h"


class Renderer
{
public:
    Renderer(sf::RenderWindow& window);

    void drawBones(const std::vector<bone>& bones );
    void drawJoints(const std::vector<joint>& joints);


private:
    sf::RenderWindow& window;
};