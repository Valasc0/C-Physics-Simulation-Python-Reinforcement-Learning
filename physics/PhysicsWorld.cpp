
#include "PhysicsWorld.h"

#include <cmath>
#include <numeric>
#include <algorithm>
#include <array>

namespace
{
    constexpr float PI = 3.14159265358979323846f;
    constexpr float TWO_PI = 2.f * PI;
    constexpr float GRAVITY = 981.f;
    constexpr float ANGULAR_DAMPING = 0.5f;

    float clampValue(float value, float minimum, float maximum)
    {
        return std::max(minimum, std::min(value, maximum));
    }

    sf::Vector2f rotateVector(const sf::Vector2f& value, float angle)
    {
        const float c = std::cos(angle);
        const float s = std::sin(angle);

        return {
            value.x * c - value.y * s,
            value.x * s + value.y * c
        };
    }
}

// CONSTRUCTOR

PhysicsWorld::PhysicsWorld()
{
    // 0 - Sol alt bacak
    bone LLowerLeg;
    LLowerLeg.position = {480.f, 600.f};
    LLowerLeg.length = 40.f;
    LLowerLeg.mass = 1.5f;
    LLowerLeg.angle = 1.5f;
    LLowerLeg.parentBone = 7;
    LLowerLeg.maxAngle = 1.5f;
    bones.push_back(LLowerLeg);

    // 1 - Sağ alt bacak
    bone RLowerLeg;
    RLowerLeg.position = {520.f, 600.f};
    RLowerLeg.length = 40.f;
    RLowerLeg.mass = 1.5f;
    RLowerLeg.angle = 1.5f;
    RLowerLeg.parentBone = 8;
    RLowerLeg.maxAngle = 1.5f;
    bones.push_back(RLowerLeg);

    // 2 - Gövde
    bone torso;
    torso.position = {500.f, 500.f};
    torso.length = 80.f;
    torso.mass = 5.f;
    torso.velocity = {0.f, 0.f};
    torso.angle = 1.5f;
    torso.parentBone = -1;
    bones.push_back(torso);

    // 3 - Sol üst kol
    bone LUpperArm;
    LUpperArm.position = {457.5f, 460.f};
    LUpperArm.length = 35.f;
    LUpperArm.mass = 1.f;
    LUpperArm.angle = 1.5f;
    LUpperArm.parentBone = 2;
    LUpperArm.maxAngle = 6.f;
    bones.push_back(LUpperArm);

    // 4 - Sağ üst kol
    bone RUpperArm;
    RUpperArm.position = {542.5f, 460.f};
    RUpperArm.length = 35.f;
    RUpperArm.mass = 1.f;
    RUpperArm.angle = 1.5f;
    RUpperArm.parentBone = 2;
    RUpperArm.maxAngle = 6.f;
    bones.push_back(RUpperArm);

    // 5 - Sol alt kol
    bone LLowerArm;
    LLowerArm.position = {422.5f, 460.f};
    LLowerArm.length = 35.f;
    LLowerArm.mass = 0.8f;
    LLowerArm.angle = 1.5f;
    LLowerArm.parentBone = 3;
    LLowerArm.maxAngle = 6.f;
    bones.push_back(LLowerArm);

    // 6 - Sağ alt kol
    bone RLowerArm;
    RLowerArm.position = {577.5f, 460.f};
    RLowerArm.length = 35.f;
    RLowerArm.mass = 0.8f;
    RLowerArm.angle = 1.5f;
    RLowerArm.parentBone = 4;
    RLowerArm.maxAngle = 6.f;
    bones.push_back(RLowerArm);

    // 7 - Sol üst bacak
    bone LUpperLeg;
    LUpperLeg.position = {480.f, 560.f};
    LUpperLeg.length = 40.f;
    LUpperLeg.mass = 2.f;
    LUpperLeg.angle = 1.5f;
    LUpperLeg.parentBone = 2;
    LUpperLeg.maxAngle = 1.5f;
    bones.push_back(LUpperLeg);

    // 8 - Sağ üst bacak
    bone RUpperLeg;
    RUpperLeg.position = {520.f, 560.f};
    RUpperLeg.length = 40.f;
    RUpperLeg.mass = 2.f;
    RUpperLeg.angle = 1.5f;
    RUpperLeg.parentBone = 2;
    RUpperLeg.maxAngle = 1.f;
    bones.push_back(RUpperLeg);

    // 9 - Baş
    bone head;
    head.position = {500.f, 445.f};
    head.length = 30.f;
    head.mass = 1.5f;
    head.angle = 4.5f;
    head.parentBone = 2;
    head.maxAngle = 0.5f;
    bones.push_back(head);


    // JOINTS

    joint LShoulder;
    LShoulder.anchor = {480.f, 450.f};
    LShoulder.minAngle = -1.5f;
    LShoulder.maxAngle = 1.5f;
    joints.push_back(LShoulder);

    joint RShoulder;
    RShoulder.anchor = {510.f, 450.f};
    RShoulder.minAngle = -1.5f;
    RShoulder.maxAngle = 1.5f;
    joints.push_back(RShoulder);

    joint LElbow;
    LElbow.anchor = {440.f, 460.f};
    LElbow.minAngle = -2.2f;
    LElbow.maxAngle = 0.2f;
    joints.push_back(LElbow);

    joint RElbow;
    RElbow.anchor = {550.f, 460.f};
    RElbow.minAngle = -0.2f;
    RElbow.maxAngle = 2.2f;
    joints.push_back(RElbow);

    joint LHip;
    LHip.anchor = {485.f, 540.f};
    LHip.minAngle = -1.5f;
    LHip.maxAngle = 1.5f;
    joints.push_back(LHip);

    joint RHip;
    RHip.anchor = {505.f, 540.f};
    RHip.minAngle = -1.5f;
    RHip.maxAngle = 1.5f;
    joints.push_back(RHip);

    joint LKnee;
    LKnee.anchor = {475.f, 580.f};
    LKnee.minAngle = -2.2f;
    LKnee.maxAngle = 0.2f;
    joints.push_back(LKnee);

    joint RKnee;
    RKnee.anchor = {515.f, 580.f};
    RKnee.minAngle = -0.2f;
    RKnee.maxAngle = 2.2f;
    joints.push_back(RKnee);

    joint Neck;
    Neck.anchor = {490.f, 470.f};
    Neck.minAngle = -0.7f;
    Neck.maxAngle = 0.7f;
    joints.push_back(Neck);


    for (auto& b : bones)
    {
        sf::Vector2f direction(
            std::cos(b.angle),
            std::sin(b.angle)
        );

        b.startPoint = b.position - direction * (b.length / 2.f);
        b.endPoint = b.position + direction * (b.length / 2.f);
    }

    getTorsoSockets();

    initialBones = bones;
    initialJoints = joints;

    updateSocketPositions();
    updateJointPositions();
    replaceBones();
}


// GETTERS

const std::vector<bone>& PhysicsWorld::getBones() const
{
    return bones;
}

const std::vector<joint>& PhysicsWorld::getJoints() const
{
    return joints;
}


// PHYSICS UPDATE

void PhysicsWorld::update(float deltaTime)
{
    if (deltaTime <= 0.f)
        return;

    deltaTime = std::min(deltaTime, 0.033f);

    bone& torso = bones[2];

    // Gövdenin doğrusal hareketi
    torso.netForce = sumForces(torso.forces);
    torso.netForce.y += getGravityForce(torso.mass);

    sf::Vector2f torsoAcceleration =
        calculateAccelarete(torso.netForce, torso.mass);

    torso.velocity += torsoAcceleration * deltaTime;
    torso.position += torso.velocity * deltaTime;

    const std::array<int, 10> updateOrder = {
        2, 3, 4, 5, 6, 7, 8, 9, 0, 1
    };

    for (int index : updateOrder)
    {
        bone& b = bones[index];

        float inertia = calcMomentOfInertia(b.mass, b.length);

        if (b.parentBone != -1)
        {
            inertia = (b.mass * b.length * b.length) / 3.f;
        }

        if (inertia < 0.0001f)
            inertia = 0.0001f;

        float totalTorque = b.torque.x;

        // Yerçekiminin çocuk kemiklerde oluşturduğu tork
        if (b.parentBone != -1)
        {
            totalTorque +=
                std::cos(b.angle) *
                getGravityForce(b.mass) *
                (b.length / 2.f);
        }

        float angularAcceleration = totalTorque / inertia;

        b.angularVelocity.x += angularAcceleration * deltaTime;

        // Açısal sönümleme
        b.angularVelocity*= std::exp(-ANGULAR_DAMPING * deltaTime);

        b.angle += b.angularVelocity.x * deltaTime;
        b.angle = normalizeAngles(b.angle);

        // Gövde serbest hareket eder
        if (b.parentBone == -1)
            continue;

        float parentAngle = bones[b.parentBone].angle;

        if (index == 9)
            parentAngle += PI;

        float relativeAngle = std::remainder(
            b.angle - parentAngle,
            TWO_PI
        );

        int jointIndex = -1;

        switch (index)
        {
            case 3: jointIndex = 0; break;
            case 4: jointIndex = 1; break;
            case 5: jointIndex = 2; break;
            case 6: jointIndex = 3; break;
            case 7: jointIndex = 4; break;
            case 8: jointIndex = 5; break;
            case 0: jointIndex = 6; break;
            case 1: jointIndex = 7; break;
            case 9: jointIndex = 8; break;
        }

        if (jointIndex >= 0)
        {
            const joint& j = joints[jointIndex];

            float limitedAngle = clampValue(
                relativeAngle,
                j.minAngle,
                j.maxAngle
            );

            if (limitedAngle != relativeAngle)
            {
                b.angularVelocity.x = 0.f;
            }

            relativeAngle = limitedAngle;
        }

        b.angle = parentAngle + relativeAngle;
        b.angle = normalizeAngles(b.angle);
    }

    // Kuvvetleri temizle
    for (auto& b : bones)
    {
        b.netForce = {0.f, 0.f};
        b.torque = {0.f, 0.f};
        b.forces.clear();
    }

    // Gövde noktalarını güncelle
    sf::Vector2f torsoDirection(
        std::cos(torso.angle),
        std::sin(torso.angle)
    );

    torso.startPoint =
        torso.position - torsoDirection * (torso.length / 2.f);

    torso.endPoint =
        torso.position + torsoDirection * (torso.length / 2.f);

    updateSocketPositions();
    updateJointPositions();
    replaceBones();

    // GROUND COLLISION

    constexpr float groundY = 920.f;

    float lowestPoint = -100000.f;

    for (const auto& b : bones)
    {
        lowestPoint = std::max(
            lowestPoint,
            std::max(b.startPoint.y, b.endPoint.y)
        );
    }

    if (lowestPoint > groundY)
    {
        float correction = groundY - lowestPoint;

        torso.position.y += correction;

        if (torso.velocity.y > 0.f)
        {
            torso.velocity.y = 0.f;
        }

        // Gövde noktalarını tekrar hesapla
        torso.startPoint =
            torso.position - torsoDirection * (torso.length / 2.f);

        torso.endPoint =
            torso.position + torsoDirection * (torso.length / 2.f);

        updateSocketPositions();
        updateJointPositions();
        replaceBones();
    }

    landedBones = 0;
}


// FORCE CALCULATIONS

sf::Vector2f PhysicsWorld::sumForces(
    std::vector<sf::Vector2f> forces)
{
    return std::accumulate(
        forces.begin(),
        forces.end(),
        sf::Vector2f(0.f, 0.f)
    );
}

float PhysicsWorld::calcMomentOfInertia(float mass, float length)
{
    return (1.f / 12.f) * mass * length * length;
}

sf::Vector2f PhysicsWorld::calcAngularAcc(
    sf::Vector2f torque,
    float inertia)
{
    return torque / inertia;
}

float PhysicsWorld::getGravityForce(float mass)
{
    return mass * GRAVITY;
}

sf::Vector2f PhysicsWorld::calculateAccelarete(
    sf::Vector2f force,
    float mass)
{
    if (mass <= 0.f)
        return {0.f, 0.f};

    return force / mass;
}


// JOINT POSITIONS

void PhysicsWorld::updateJointPositions()
{
    joints[0].anchor = torsoLShoulder;
    joints[1].anchor = torsoRShoulder;

    joints[4].anchor = torsoLHip;
    joints[5].anchor = torsoRHip;

    joints[6].anchor = bones[7].endPoint;
    joints[7].anchor = bones[8].endPoint;

    joints[8].anchor = bones[2].startPoint;
}


// BONE POSITIONS

void PhysicsWorld::replaceBones()
{
    // Gövde
    bones[2].startPoint = joints[8].anchor;

    bones[2].endPoint =
        bones[2].startPoint +
        sf::Vector2f(
            std::cos(bones[2].angle) * bones[2].length,
            std::sin(bones[2].angle) * bones[2].length
        );

    // Baş
    bones[9].startPoint = joints[8].anchor;

    bones[9].endPoint =
        bones[9].startPoint +
        sf::Vector2f(
            std::cos(bones[9].angle) * bones[9].length,
            std::sin(bones[9].angle) * bones[9].length
        );

    // Sol üst kol
    bones[3].startPoint = joints[0].anchor;

    bones[3].endPoint =
        bones[3].startPoint +
        sf::Vector2f(
            std::cos(bones[3].angle) * bones[3].length,
            std::sin(bones[3].angle) * bones[3].length
        );

    joints[2].anchor = bones[3].endPoint;

    // Sağ üst kol
    bones[4].startPoint = joints[1].anchor;

    bones[4].endPoint =
        bones[4].startPoint +
        sf::Vector2f(
            std::cos(bones[4].angle) * bones[4].length,
            std::sin(bones[4].angle) * bones[4].length
        );

    joints[3].anchor = bones[4].endPoint;

    // Sol alt kol
    bones[5].startPoint = joints[2].anchor;

    bones[5].endPoint =
        bones[5].startPoint +
        sf::Vector2f(
            std::cos(bones[5].angle) * bones[5].length,
            std::sin(bones[5].angle) * bones[5].length
        );

    // Sağ alt kol
    bones[6].startPoint = joints[3].anchor;

    bones[6].endPoint =
        bones[6].startPoint +
        sf::Vector2f(
            std::cos(bones[6].angle) * bones[6].length,
            std::sin(bones[6].angle) * bones[6].length
        );

    // Sol üst bacak
    bones[7].startPoint = joints[4].anchor;

    bones[7].endPoint =
        bones[7].startPoint +
        sf::Vector2f(
            std::cos(bones[7].angle) * bones[7].length,
            std::sin(bones[7].angle) * bones[7].length
        );

    // Sağ üst bacak
    bones[8].startPoint = joints[5].anchor;

    bones[8].endPoint =
        bones[8].startPoint +
        sf::Vector2f(
            std::cos(bones[8].angle) * bones[8].length,
            std::sin(bones[8].angle) * bones[8].length
        );

    // Sol alt bacak
    bones[0].startPoint = joints[6].anchor;

    bones[0].endPoint =
        bones[0].startPoint +
        sf::Vector2f(
            std::cos(bones[0].angle) * bones[0].length,
            std::sin(bones[0].angle) * bones[0].length
        );

    // Sağ alt bacak
    bones[1].startPoint = joints[7].anchor;

    bones[1].endPoint =
        bones[1].startPoint +
        sf::Vector2f(
            std::cos(bones[1].angle) * bones[1].length,
            std::sin(bones[1].angle) * bones[1].length
        );

    for (auto& b : bones)
    {
        b.position = (b.startPoint + b.endPoint) / 2.f;
    }
}


// TORSO SOCKETS

void PhysicsWorld::getTorsoSockets()
{
    torsoLShoulderOffset =
        joints[0].anchor - bones[2].position;

    torsoRShoulderOffset =
        joints[1].anchor - bones[2].position;

    torsoLHipOffset =
        joints[4].anchor - bones[2].position;

    torsoRHipOffset =
        joints[5].anchor - bones[2].position;
}

void PhysicsWorld::updateSocketPositions()
{
    float angle = bones[2].angle - 1.5078f;

    torsoLShoulder =
        bones[2].position +
        rotateVector(torsoLShoulderOffset, angle);

    torsoRShoulder =
        bones[2].position +
        rotateVector(torsoRShoulderOffset, angle);

    torsoLHip =
        bones[2].position +
        rotateVector(torsoLHipOffset, angle);

    torsoRHip =
        bones[2].position +
        rotateVector(torsoRHipOffset, angle);
}


// NORMAL FORCE

void PhysicsWorld::applyNormalForce(int boneCount)
{
    float totalMass = 0.f;

    for (int i = 0; i < boneCount &&
         i < static_cast<int>(bones.size()); i++)
    {
        totalMass += bones[i].mass;
    }

    bones[2].netForce.y -= totalMass * GRAVITY;
}


// ACTION FORCE

void PhysicsWorld::addBoneForce(
    float dir,
    float force,
    int boneIndex)
{
    if (boneIndex < 0 ||
        boneIndex >= static_cast<int>(bones.size()))
        return;

    bone& b = bones[boneIndex];

    b.torque.x += dir * force;
}


// ANGLE NORMALIZATION

float PhysicsWorld::normalizeAngles(float angle)
{
    return std::remainder(angle, TWO_PI);
}


// RESET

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
    updateSocketPositions();
    updateJointPositions();
    replaceBones();
}
