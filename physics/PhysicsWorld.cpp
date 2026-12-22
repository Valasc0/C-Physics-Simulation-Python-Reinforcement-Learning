#include "PhysicsWorld.h"
#include <cmath>
#include <iostream>

// Fizik dünyası oluşturulunca çalışır
PhysicsWorld::PhysicsWorld()
{

    // Sol alt bacak
    bone LLowerLeg;
    LLowerLeg.position = sf::Vector2f(480.f, 600.f);
    LLowerLeg.length = 40.f;
    LLowerLeg.mass = 1.5f;
    LLowerLeg.angle = 1.5f;
    LLowerLeg.parentBone = 7;
    LLowerLeg.maxAngle = 1.5f;
    bones.push_back(LLowerLeg);

    // Sağ alt bacak
    bone RLowerLeg;
    RLowerLeg.position = sf::Vector2f(520.f, 600.f);
    RLowerLeg.length = 40.f;
    RLowerLeg.mass = 1.5f;
    RLowerLeg.angle = 1.5f;
    RLowerLeg.parentBone = 8;
    RLowerLeg.maxAngle = 1.5f;
    bones.push_back(RLowerLeg);

   // Gövde
    bone torso;
    torso.position = sf::Vector2f(500.f, 500.f);
    torso.length = 80.f;
    torso.mass = 5.f;
    torso.velocity = sf::Vector2f(0.f, 0.f);
    torso.angle = 1.5f;
    torso.parentBone = -1;
    bones.push_back(torso);

    // Sol üst kol: omuz (475, 460) -> dirsek (440, 460)
    bone LUpperArm;
    LUpperArm.position = sf::Vector2f(457.5f, 460.f);
    LUpperArm.length = 35.f;
    LUpperArm.mass = 1.f;
    LUpperArm.angle = 1.5f;
    LUpperArm.parentBone = 2;
    LUpperArm.maxAngle = 6.f;
    bones.push_back(LUpperArm);

    // Sağ üst kol: omuz (525, 460) -> dirsek (560, 460)
    bone RUpperArm;
    RUpperArm.position = sf::Vector2f(542.5f, 460.f);
    RUpperArm.length = 35.f;
    RUpperArm.mass = 1.f;
    RUpperArm.angle = 1.5f;
    RUpperArm.maxAngle = 6.f;
    RUpperArm.parentBone = 2;
    bones.push_back(RUpperArm);

    // Sol alt kol: dirsek (440, 460) -> el bileği (405, 460)
    bone LLowerArm;
    LLowerArm.position = sf::Vector2f(422.5f, 460.f);
    LLowerArm.length = 35.f;
    LLowerArm.mass = 0.8f;
    LLowerArm.angle = 1.5f;
    LLowerArm.parentBone = 3 ;
    LLowerArm.maxAngle = 6.f;
    bones.push_back(LLowerArm);

    // Sağ alt kol: dirsek (560, 460) -> el bileği (595, 460)
    bone RLowerArm;
    RLowerArm.position = sf::Vector2f(577.5f, 460.f);
    RLowerArm.length = 35.f;
    RLowerArm.mass = 0.8f;
    RLowerArm.angle = 1.5f;
    RLowerArm.parentBone = 4;
    RLowerArm.maxAngle = 6.f;
    bones.push_back(RLowerArm);

    // Sol üst bacak: kalça (480, 540) -> diz (480, 580)
    bone LUpperLeg;
    LUpperLeg.position = sf::Vector2f(480.f, 560.f);
    LUpperLeg.length = 40.f;
    LUpperLeg.mass = 2.f;
    LUpperLeg.angle = 1.5f;
    LUpperLeg.parentBone = 2;
    LUpperLeg.maxAngle = 1.5f;
    bones.push_back(LUpperLeg);

    // Sağ üst bacak: kalça (520, 540) -> diz (520, 580)
    bone RUpperLeg;
    RUpperLeg.position = sf::Vector2f(520.f, 560.f);
    RUpperLeg.length = 40.f;
    RUpperLeg.mass = 2.f;
    RUpperLeg.angle = 1.5f;
    RUpperLeg.parentBone = 2;
    RUpperLeg.maxAngle = 1.f;
    bones.push_back(RUpperLeg);

    // Baş-boyun kemiği: boyun (500, 460) -> baş üstü (500, 430)
    bone head;
    head.position = sf::Vector2f(500.f, 445.f);
    head.length = 30.f;
    head.mass = 1.5f;
    head.angle = 4.5f;
    head.maxAngle = 0.5f;
    head.parentBone = 2;
    bones.push_back(head);

    // Sol omuz
    joint LShoulder;
    LShoulder.anchor = sf::Vector2f(480.f, 450.f);
    LShoulder.minAngle = -1.5f;
    LShoulder.maxAngle = 1.5f;
    joints.push_back(LShoulder);

    // Sağ omuz
    joint RShoulder;
    RShoulder.anchor = sf::Vector2f(510.f, 450.f);
    RShoulder.minAngle = -1.5f;
    RShoulder.maxAngle = 1.5f;
    joints.push_back(RShoulder);

    // Sol dirsek
    joint LElbow;
    LElbow.anchor = sf::Vector2f(440.f, 460.f);
    LElbow.minAngle = -2.2f;
    LElbow.maxAngle = 0.2f;
    joints.push_back(LElbow);

    // Sağ dirsek
    joint RElbow;
    RElbow.anchor = sf::Vector2f(550.f, 460.f);
    RElbow.minAngle = -0.2f;
    RElbow.maxAngle = 2.2f;
    joints.push_back(RElbow);

    // Sol kalça
    joint LHip;
    LHip.anchor = sf::Vector2f(485.f, 540.f);
    LHip.minAngle = -1.5f;
    LHip.maxAngle = 1.5f;
    joints.push_back(LHip);

    // Sağ kalça
    joint RHip;
    RHip.anchor = sf::Vector2f(505.f, 540.f);
    RHip.minAngle = -1.5f;
    RHip.maxAngle = 1.5f;
    joints.push_back(RHip);

    // Sol diz
    joint LKnee;
    LKnee.anchor = sf::Vector2f(475.f, 580.f);
    LKnee.minAngle = -2.2f;
    LKnee.maxAngle = 0.2f;
    joints.push_back(LKnee);

    // Sağ diz
    joint RKnee;
    RKnee.anchor = sf::Vector2f(515.f, 580.f);
    RKnee.minAngle = -0.2f;
    RKnee.maxAngle = 2.2f;
    joints.push_back(RKnee);

    // Boyun
    joint Neck;
    Neck.anchor = sf::Vector2f(490.f, 470.f);
    Neck.minAngle = -0.7f;
    Neck.maxAngle = 0.7f;
    joints.push_back(Neck);

    for (auto& b : bones)
    {
    b.startPoint.x = b.position.x - cos(b.angle) * (b.length / 2.f);
    b.startPoint.y = b.position.y - sin(b.angle) * (b.length / 2.f);

    b.endPoint.x = b.position.x + cos(b.angle) * (b.length / 2.f);
    b.endPoint.y = b.position.y + sin(b.angle) * (b.length / 2.f);
    }
    getTorsoSockets();

    initialBones = bones;
    initialJoints = joints;
}

// Kemik listesini dışarıya salt okunur olarak ver
const std::vector<bone>& PhysicsWorld::getBones() const
{
    return bones;
}

// Eklem listesini dışarıya salt okunur olarak ver
const std::vector<joint>& PhysicsWorld::getJoints() const
{
    return joints;
}

// Her frame olacak işlemler
void PhysicsWorld::update(float deltaTime){
    
    for(std::size_t i = 0; i < bones.size(); i++) {

        // Bone variable
        bone& b = bones[i];           
         
        
        // Linear Movement Logic
        if(b.parentBone  == -1){
            float gravityForce = getGravityForce(b.mass);
                
            b.netForce = sumForces(b.forces);

            b.netForce.y += gravityForce;

            sf::Vector2f acc = calculateAccelarete(b.netForce,b.mass);
            
            b.velocity += acc * deltaTime;
            b.position += b.velocity * deltaTime;

        }

        float lowestPoint = std::max(
        b.startPoint.y,
        b.endPoint.y
    );

    float groundY = 920.f;

    if (lowestPoint > groundY)
    {
        if (b.velocity.y > 0.f)
        {
            b.velocity.y = 0.f;
        }
        replaceBones();
        float correction = lowestPoint - groundY;
        b.position.y -= correction;
    }

    if(bones[i].angularVelocity.x == 0.f &&(bones[i].angle != 3 && bones[i].angle != 0))
    {
        addBoneForce(-bones[i].angle,getGravityForce(b.mass),i);
    }
        
    //  Angular Movement Logic
    float I = calcMomentOfInertia(b.mass,b.length);

    b.startPoint.x = b.position.x - cos(b.angle) * (b.length / 2.f);      
    b.startPoint.y = b.position.y - sin(b.angle) * (b.length / 2.f);

    b.endPoint.x = b.startPoint.x + cos(b.angle) * (b.length);      
    b.endPoint.y = b.startPoint.y + sin(b.angle) * (b.length); 

        
    sf::Vector2f angularAcc = calcAngularAcc(b.torque,I);
    b.angularVelocity +=  angularAcc* deltaTime;
        
    b.angle += b.angularVelocity.x* deltaTime;
    b.angle = normalizeAngles(b.angle);
    
    // Açı kontrolü
    constexpr float TWO_PI = 6.283185307f;

    // Gövde
    if (b.parentBone == -1)
    {
        // Açıyı eşdeğer bir aralıkta tut
        b.angle = std::remainder(b.angle, TWO_PI);
    }else{
        
        // Ebeveyn kemiğin açısı
        float parentAngle = bones[b.parentBone].angle;

        // Başın gövdeye göre mevcut yönünü koru
        if (i == 9){
            parentAngle += 3.f;
        }
        
        // Ebeveyn ile çocuk arasındaki gerçek açı farkı
        float relativeAngle = std::remainder(
            b.angle - parentAngle,
            TWO_PI
        );

        // Açı sınırını uygula
        if (relativeAngle > b.maxAngle)
        {
            relativeAngle = b.maxAngle;
            b.angularVelocity.x = 0.f;
        
            }else if (relativeAngle < -b.maxAngle)
            {
                relativeAngle = -b.maxAngle;
                b.angularVelocity.x = 0.f;
            }

            // Çocuğun yeni açısı
            b.angle = parentAngle + relativeAngle;
        }
        
        bones[i].netForce = sf::Vector2f(0,0);
        bones[i].torque.x = 0;
        b.forces.clear();
        b.torque = sf::Vector2f(0,0);          
    }
    
    // joint placement and logic
    updateSocketPositions();
    updateJointPositions();
    replaceBones();

    
    float groundY = 920.f;
    float lowestPoint = -100000.f;

    // Bütün vücudun en alt noktasını bul
    for (const auto& b : bones)
    {
    lowestPoint = std::max(
        lowestPoint,
        std::max(b.startPoint.y, b.endPoint.y)
    );
    }

    // Zemin çarpışması
    if (lowestPoint > groundY)
    {
    float correction = groundY - lowestPoint;

    // Bütün kemikleri yukarı taşı
    for (auto& b : bones)
    {
        b.position.y += correction;
        b.startPoint.y += correction;
        b.endPoint.y += correction;
    }

    // Bütün eklemleri yukarı taşı
    for (auto& j : joints)
    {
        j.anchor.y += correction;
    }

    // Gövde soketlerini de taşı
    torsoLShoulder.y += correction;
    torsoRShoulder.y += correction;
    torsoLHip.y += correction;
    torsoRHip.y += correction;

    // Aşağı yönlü hareketi durdur
    if (bones[2].velocity.y > 0.f)
    {
        bones[2].velocity.y = 0.f;
    }
    }
    landedBones = 0;
    
}

//  Kuvvetleri Topla
sf::Vector2f PhysicsWorld::sumForces(std::vector<sf::Vector2f> forces){
    
    return std::accumulate(forces.begin(),forces.end(),sf::Vector2f(0.f,0.f));  

}  

//  Eylemsizlik momentini hesapla(I)
float PhysicsWorld::calcMomentOfInertia(float mass,float length){
    return (1.f/12.f)*(mass * length * length);
}

//  Açısal ivme hesapla
sf::Vector2f PhysicsWorld::calcAngularAcc(sf::Vector2f torque,float I){
    sf::Vector2f acc = torque / I;
    return acc;
}

    // Eklem yerlerini güncelle
void PhysicsWorld::updateJointPositions(){

    
    //Shoulders
    joints[0].anchor = torsoLShoulder;
    joints[1].anchor = torsoRShoulder;
    
    //Hips
    joints[4].anchor = torsoLHip;
    joints[5].anchor = torsoRHip;

    //Knees
    joints[6].anchor = bones[7].endPoint;
    joints[7].anchor = bones[8].endPoint;

    //Neck
    joints[8].anchor = bones[2].startPoint;
    
 
}

//Kemik poz güncelle
void PhysicsWorld::replaceBones(){
    
    
    
    //Torso & Head
    bones[2].startPoint = joints[8].anchor;

    bones[2].endPoint = bones[2].startPoint + sf::Vector2f(
        cos(bones[2].angle) * bones[2].length,
        sin(bones[2].angle) * bones[2].length
    );

    bones[9].startPoint = joints[8].anchor;

    bones[9].endPoint = bones[9].startPoint + sf::Vector2f(
        cos(bones[9].angle) * bones[9].length,
        sin(bones[9].angle) * bones[9].length
    );

    //Upper Arms
    bones[3].startPoint = joints[0].anchor;
    bones[3].endPoint.x = bones[3].startPoint.x  + cos(bones[3].angle) * bones[3].length;
    bones[3].endPoint.y = bones[3].startPoint.y  + sin(bones[3].angle) * bones[3].length;
    joints[2].anchor = bones[3].endPoint;

    bones[4].startPoint = joints[1].anchor;
    bones[4].endPoint.x = bones[4].startPoint.x  + cos(bones[4].angle) * bones[4].length;
    bones[4].endPoint.y = bones[4].startPoint.y  + sin(bones[4].angle) * bones[4].length;
    joints[3].anchor = bones[4].endPoint;
    
    //Lower Arms
    bones[5].startPoint = joints[2].anchor;
    bones[5].endPoint.x = bones[5].startPoint.x  + cos(bones[5].angle) * bones[5].length;
    bones[5].endPoint.y = bones[5].startPoint.y  + sin(bones[5].angle) * bones[5].length;

    bones[6].startPoint = joints[3].anchor;
    bones[6].endPoint.x = bones[6].startPoint.x  + cos(bones[6].angle) * bones[6].length;
    bones[6].endPoint.y = bones[6].startPoint.y  + sin(bones[6].angle) * bones[6].length;

    
    //Upper Legs
    bones[7].startPoint = joints[4].anchor;
    bones[7].endPoint = bones[7].startPoint + sf::Vector2f(
        cos(bones[7].angle) * bones[7].length,
        sin(bones[7].angle) * bones[7].length
    );

    bones[8].startPoint = joints[5].anchor;
    bones[8].endPoint = bones[8].startPoint + sf::Vector2f(
        cos(bones[8].angle) * bones[8].length,
        sin(bones[8].angle) * bones[8].length
    );
    
    //Lower Legs
    bones[0].startPoint = joints[6].anchor;
    bones[0].endPoint = bones[0].startPoint + sf::Vector2f(
        cos(bones[0].angle) * bones[0].length,
        sin(bones[0].angle) * bones[0].length
    );

    bones[1].startPoint = joints[7].anchor;
    bones[1].endPoint = bones[1].startPoint + sf::Vector2f(
        cos(bones[1].angle) * bones[1].length,
        sin(bones[1].angle) * bones[1].length
    );
    

    for(auto& b : bones){
        b.position = (b.startPoint + b.endPoint) / 2.f;
    }

}

// Vücut noktalarını al
void PhysicsWorld::getTorsoSockets(){
   
    torsoLShoulderOffset = joints[0].anchor - bones[2].position;
    torsoRShoulderOffset = joints[1].anchor- bones[2].position;
    torsoLHipOffset = joints[4].anchor - bones[2].position;
    torsoRHipOffset = joints[5].anchor - bones[2].position;

 
}

// Vücut noktalarını güncelle
void PhysicsWorld::updateSocketPositions(){
    
    float angle = bones[2].angle - 1.5078f;
    float c = cos(angle);
    float s = sin(angle);

    auto rotateOffset = [&](sf::Vector2f offset){
        return sf::Vector2f(
            offset.x * c - offset.y * s,
            offset.x * s + offset.y * c
        );

    };
    torsoLShoulder = bones[2].position + rotateOffset(torsoLShoulderOffset);
    torsoRShoulder = bones[2].position + rotateOffset(torsoRShoulderOffset);

    torsoLHip = bones[2].position + rotateOffset(torsoLHipOffset);
    torsoRHip = bones[2].position + rotateOffset(torsoRHipOffset);
}

//Normal kuvvetini uygula
void PhysicsWorld::applyNormalForce(int boneCount){

    for(auto& b : bones){
        float normal = -b.mass * 981;
        bones[2].netForce.y += normal;
    }
} 

// Yer çekimi hesapla ver
float PhysicsWorld::getGravityForce(float mass){

    const float a = 9.81f *  100.f;
    float newton = mass* a;

    return newton;
}

// Kemiğin dir noktaınsa force uygula
void PhysicsWorld::addBoneForce(float dir,float force, int boneIndex){
    
    bone& b = bones[boneIndex];

    b.torque.x = dir * force;

}

//  İvme hesapla ver
sf::Vector2f PhysicsWorld::calculateAccelarete(sf::Vector2f force,float mass){

    sf::Vector2f accelarate = force / mass;
    
    return accelarate;
}

float PhysicsWorld::normalizeAngles(float angle){

    if (angle >= 6.f){
        return angle - 6.f;
    }
    if(angle <= -6.f){
        return angle + 6.f;
    }
    return angle;
}     

void PhysicsWorld::resetBody()
{
    bones = initialBones;
    joints = initialJoints;

    for (auto& b : bones)
    {
        b.velocity = {0.f, 0.f};
        b.angularVelocity = {0.f, 0.f};
        b.forces.clear();
        b.netForce = {0.f, 0.f};
        b.torque = {0.f, 0.f};
    }

    landedBones = 0;
    lowestPoint = -10000.f;

    getTorsoSockets();
    replaceBones();
}