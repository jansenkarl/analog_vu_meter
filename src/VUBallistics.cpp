#include "VUBallistics.h"

#include <algorithm>
#include <cmath>

VUBallistics::VUBallistics(float initialDb) 
    : value_(initialDb), velocity_(0.0f), naturalFreq_(2.00f), dampingRatio_(0.81f) {}

void VUBallistics::reset(float valueDb) {
    value_ = valueDb;
    velocity_ = 0.0f;
}


// Em VUBallistics.cpp

float VUBallistics::process(float targetDb, float dtSeconds, float minVu) {
    dtSeconds = std::max(0.000001f, dtSeconds);

    const bool isFalling = (targetDb < value_);
    const float freq = isFalling ? 1.85f : naturalFreq_;
    const float damp = isFalling ? 0.92f : dampingRatio_;

    const float omega = 2.0f * 3.14159265358979323846f * freq;
    const float omegaSq = omega * omega;

    const float maxStep = 0.005f;
    int steps = std::max(1, static_cast<int>(std::ceil(dtSeconds / maxStep)));
    float stepDt = dtSeconds / static_cast<float>(steps);

    for (int i = 0; i < steps; ++i) {
        float acceleration = omegaSq * (targetDb - value_) - 2.0f * damp * omega * velocity_;
        velocity_ += acceleration * stepDt;
        value_ += velocity_ * stepDt;
    }

    // Batente físico dinâmico usando o minVu da skin atual
    if (value_ <= minVu && velocity_ < 0.0f) {
        value_ = minVu;
        velocity_ = 0.0f;
    }

    return value_;
}
