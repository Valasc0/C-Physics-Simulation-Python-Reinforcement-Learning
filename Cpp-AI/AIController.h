#pragma once
#include "../physics/PhysicsWorld.h"
#include <vector>
#include <string>
#include <array>

class AIController
{
private:

    PhysicsWorld& physics; // get physicsWorld
    int clientSocket;

public: 

    
    AIController(PhysicsWorld& world); //Get AI controller 
    void executeAction(const std::array<float,20>& actions) ;
    void executeBoneForce(float forceDir,float forcePower,int boneId); // Send need force

    std::vector<bone> getBones(); // get Bones 
    std::vector<joint> getJoints(); // getJoints



    // Server things  
    void connectToServer();
    void sendState(const std::string& state);
    bool receiveAction(std::array<float, 20>& actions);

    void resetBody();
};

