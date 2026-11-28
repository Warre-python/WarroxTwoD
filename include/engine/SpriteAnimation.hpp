#pragma once
#include <string>

class SpriteAnimation {
private:
    int startFrame;
    int endFrame;
    int currentFrame;
    float frameDuration; // Time each frame is shown (e.g., 0.1f seconds)
    float elapsedTime;
    bool loop;

public:
    SpriteAnimation() = default; // Add this if missing
    SpriteAnimation(int start, int end, float duration, bool shouldLoop = true)
        : startFrame(start), endFrame(end), currentFrame(start),
        frameDuration(duration), elapsedTime(0.0f), loop(shouldLoop) {
    }

    void update(float deltaTime) {
        elapsedTime += deltaTime;
        if (elapsedTime >= frameDuration) {
            elapsedTime = 0.0f;
            currentFrame++;
            if (currentFrame > endFrame) {
                currentFrame = loop ? startFrame : endFrame;
            }
        }
    }

    int getCurrentFrame() const {
        return currentFrame;
    }
};