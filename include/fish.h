#ifndef FISH_H
#define FISH_H

struct TailAnimation
{
    float amplitude;
    float frequency;
    float phase;
};

struct CircularTrajectory
{
    float centerX;
    float centerZ;

    float radius;
    float orbitAngle;
    float angularSpeed;
};


struct Fish
{
    float x;
    float y;
    float z;

    float rotation;
    float tailAngle;

    float r;
    float g;
    float b;

    CircularTrajectory trajectory;
    TailAnimation tailAnimation;
};

void drawFishes();
void updateTails(float deltaTime);
void updateFishes(float deltaTime);

#endif
