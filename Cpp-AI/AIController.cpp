#include "AIController.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <iostream>

AIController::AIController(PhysicsWorld& physics)
    :physics(physics),clientSocket(-1)
{
}

void AIController::executeAction(const std::array<float,20>& actions){
    
    int boneIndex = 0;
    for(size_t i = 0;i<actions.size(); i += 2,boneIndex++){
        float dir = actions[i];
        float force = actions[i+1];
        if(dir != 0 && force != 0){
            executeBoneForce(dir,force,boneIndex);
        }
    }
}

void AIController::executeBoneForce(float forceDir,float forcePower,int boneId){
    float dirScale = 2;
    float forceScale = 800;
    
    physics.addBoneForce(forceDir * dirScale,forcePower * forceScale,boneId);
}

std::vector<bone> AIController::getBones()
{
    return physics.getBones();
}

std::vector<joint> AIController::getJoints()
{
    return physics.getJoints();
}

void AIController::connectToServer(){
    
    clientSocket= socket(AF_INET,SOCK_STREAM,0);
    
    sockaddr_in serverAdress{};
    serverAdress.sin_port = htons(5000);
    inet_pton(AF_INET,"127.0.0.1", &serverAdress.sin_addr);
    serverAdress.sin_family = AF_INET;


    int connectResult = connect(clientSocket,
        reinterpret_cast<sockaddr*>(&serverAdress),
        sizeof(serverAdress)
    );
   
    if(connectResult == -1)
    {
        perror("Connection failed");
        close(clientSocket);
        clientSocket = -1;
        return;
    }else{
        std::printf("Connection sucessfull\n");
    }

    
}

void AIController::sendState(const std::string& state){

    ssize_t size = send(
        clientSocket,
        state.c_str(),
        state.size(),
        0
    );

    if(size == -1){
        perror("Connection Failed");
        close(clientSocket);
        clientSocket = -1;
    }

}

bool AIController::receiveAction(std::array<float, 20>& actions){
    
    char buffer[512];

    ssize_t received = recv(clientSocket,buffer,sizeof(buffer) -1 ,0);
    
    if (received <= 0)
    {
        if (received < 0)
            perror("Receive failed");
        else
            std::printf("Python disconnected!\n");

        return false;
    }

    buffer[received] = '\0';

    std::string message(buffer);

    std::istringstream stream(message);

    std::string header;

    stream >> header;
    
    if(header == "RESET"){
        resetBody();
        actions.fill(0.f);
        return true;
    }

    if(header != "ACTION"){
        return false;
    }
    
    for (float& value : actions)
    {
        if (!(stream >> value))
            return false;
    }
    
    return true;
}

void AIController::resetBody()
{
    physics.resetBody();
}