#pragma once
#include "Bone.h"
#include "Joint.h"
#include <vector>
#include <numeric>



class PhysicsWorld
{
public:
    PhysicsWorld(); 

    const std::vector<bone>& getBones() const; // Kemikleri Renderer'a ver
    const std::vector<joint>& getJoints() const; // Kemikleri Renderer'a ver
    

    float getGravityForce(float mass);  
   
    void addBoneForce(float dir,float force,int boneIndex); // Add force to selceted bone  
   
    sf::Vector2f calculateAccelarete(sf::Vector2f force,float mass); // Get net force and calculate accelarate 

    void update(float deltaTime); // Calculate things every frame

    sf::Vector2f sumForces(std::vector<sf::Vector2f> forces); // Calculate net force 

    float calcMomentOfInertia(float mass, float length);

    sf::Vector2f calcAngularAcc(sf::Vector2f torque,float I);

    void applyNormalForce(int boneCount);

    float calculateFriction(float mass,float velocity);

    float normalizeAngles(float angle);

    //position functions
    void updateJointPositions();
    void replaceBones();
    void getTorsoSockets();
    void updateSocketPositions();

    std::vector<bone> initialBones;
    std::vector<joint> initialJoints;
    void resetBody();

    void checkCollision(int boneIndex);
    

    private:
    std::vector<bone> bones;   // Bütün kemikler
    std::vector<joint> joints; // Bütün eklemler


    sf::Vector2f torsoRHipOffset;
    sf::Vector2f torsoLHipOffset;
    sf::Vector2f torsoLShoulderOffset;  
    sf::Vector2f torsoRShoulderOffset;

    sf::Vector2f torsoRHip;
    sf::Vector2f torsoLHip;
    sf::Vector2f torsoLShoulder;  
    sf::Vector2f torsoRShoulder;  


    int landedBones = 0;
    float lowestPoint = -10000;
};