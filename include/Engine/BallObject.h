#pragma once

#include "Engine/GameObject.h"
#include "Core/Texture2D.h"

namespace Engine
{
    class BallObject : public GameObject
    {
        public:
            // ball state
            float Radius;
            bool Stuck;
            bool Sticky, PassThrough;
            bool HitBoundary;

            BallObject();
            BallObject(glm::vec2 pos, float radius, glm::vec2 velocity, Core::Texture2D sprite);

            glm::vec2 Move(float dt, unsigned int window_width);
            void Reset(glm::vec2 position, glm::vec2 velocity);
    };
};