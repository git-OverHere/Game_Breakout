#include "Engine/BallObject.h"

using namespace Engine;

BallObject::BallObject()
    : GameObject(), Radius(12.5f), Stuck(true), Sticky(false), PassThrough(false), HitBoundary(false) { }

BallObject::BallObject(glm::vec2 pos, float radius, glm::vec2 velocity, Core::Texture2D sprite)
    : GameObject(pos, glm::vec2(radius * 2.0f, radius * 2.0f), sprite, glm::vec3(1.0f), velocity),
      Radius(radius), Stuck(true), Sticky(false), PassThrough(false), HitBoundary(false) { }

// handles the ball bouncing off the walls and being stucked
glm::vec2 BallObject::Move(float dt, unsigned int window_width)
{
    this->HitBoundary = false;

    if (this->Stuck)
    { return this->Position; }

    // move the ball
    this->Position += this->Velocity * dt;
    // check if outside window bounds; 
    // if so, reverse velocity and restore at correct position
    if (this->Position.x <= 0.0f)
    {
        this->Velocity.x = -this->Velocity.x;
        this->Position.x = 0.0f;
        this->HitBoundary = true;
    }
    else if (this->Position.x + this->Size.x >= window_width)
    {
        this->Velocity.x = -this->Velocity.x;
        this->Position.x = window_width - this->Size.x;
        this->HitBoundary = true;
    }
    if (this->Position.y <= 0.0f)
    {
        this->Velocity.y = -this->Velocity.y;
        this->Position.y = 0.0f;
        this->HitBoundary = true;
    }

    return this->Position;
}

// reset the ball to initial Stuck Position (if ball is outside window bounds)
void BallObject::Reset(glm::vec2 position, glm::vec2 velocity)
{
    this->Position = position;
    this->Velocity = velocity;
    this->Stuck = true;
}