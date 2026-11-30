#include "VUBallistics.h"

#include <algorithm>
#include <cmath>

VUBallistics::VUBallistics(float initialDb) 
    : value_(initialDb), velocity_(0.0f), naturalFreq_(2.5f), dampingRatio_(0.65f) {}

void VUBallistics::reset(float valueDb) {
    value_ = valueDb;
    velocity_ = 0.0f;
}

float VUBallistics::process(float targetDb, float dtSeconds) {
    dtSeconds = std::max(0.000001f, dtSeconds);

    // Constantes do sistema massa-mola (Equação Diferencial de 2ª Ordem)
    const float omega = 2.0f * 3.14159265358979323846f * naturalFreq_;
    const float omegaSq = omega * omega;

    // Integração numérica (Semi-Implicit Euler)
    // Se o buffer de áudio for muito grande (ex: 100ms), precisamos sub-dividir 
    // o cálculo para a mola não "explodir" matematicamente e gerar instabilidade.
    const float maxStep = 0.005f; // máximo de 5ms por passo físico (200 Hz)
    int steps = std::max(1, static_cast<int>(std::ceil(dtSeconds / maxStep)));
    float stepDt = dtSeconds / static_cast<float>(steps);

    for (int i = 0; i < steps; ++i) {
        // Força restauradora da mola (puxa pro alvo) e Força de amortecimento (atrito magnético)
        float acceleration = omegaSq * (targetDb - value_) - 2.0f * dampingRatio_ * omega * velocity_;
        
        velocity_ += acceleration * stepDt;
        value_ += velocity_ * stepDt;
    }

    return value_;
}
