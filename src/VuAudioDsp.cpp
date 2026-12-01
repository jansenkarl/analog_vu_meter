#include "VuAudioDsp.h"

#include <algorithm>
#include <cmath>

#include "VUBallistics.h"

void processInterleavedFloatAudioToVuDb(const float* data,
                                       unsigned int frames,
                                       unsigned int channels,
                                       float sampleRate,
                                       const VuReferenceOptions& ref,
                                       VUBallistics& ballisticsL,
                                       VUBallistics& ballisticsR,
                                       VuAudioDspState& state,
                                       float minVu,
                                       float maxVu,
                                       float& outVuL,
                                       float& outVuR) {
    if (!data || frames == 0 || channels == 0 || sampleRate <= 0.0f) {
        outVuL = minVu;
        outVuR = minVu;
        return;
    }

    // --- Compute raw RMS for this buffer ---
    double sumL = 0.0;
    double sumR = 0.0;

    for (unsigned int i = 0; i < frames; ++i) {
        const float rawL = data[i * channels + 0];
        const float rawR = (channels > 1) ? data[i * channels + 1] : rawL;

        sumL += static_cast<double>(rawL) * static_cast<double>(rawL);
        sumR += static_cast<double>(rawR) * static_cast<double>(rawR);
    }

    const float rmsL = std::sqrt(static_cast<float>(sumL / frames));
    const float rmsR = std::sqrt(static_cast<float>(sumR / frames));

    // --- Integração Digital (Eletrônica do VU Meter) ---
    // O VU meter clássico tem uma resposta de integração de ~20ms para o RMS.
    const float vuTau = 0.020f;
    float dt = static_cast<float>(frames) / sampleRate;
    dt = std::min(dt, 0.050f); // Limita o dt a 50ms para evitar anomalias
    const float alpha = std::exp(-dt / vuTau);

    state.rmsL_smooth = alpha * state.rmsL_smooth + (1.0f - alpha) * (rmsL * rmsL);
    state.rmsR_smooth = alpha * state.rmsR_smooth + (1.0f - alpha) * (rmsR * rmsR);

    float rmsL_vu = std::sqrt(state.rmsL_smooth);
    float rmsR_vu = std::sqrt(state.rmsR_smooth);

    // --- Noise floor aplicado ao RMS suavizado ---
    const float noiseFloor = 0.001f; // ~ -60 dBFS
    if (rmsL_vu < noiseFloor) rmsL_vu = 0.0f;
    if (rmsR_vu < noiseFloor) rmsR_vu = 0.0f;

    // --- Convert to dBFS ---
    const float eps = 1e-12f;
    const float dbfsL = 20.0f * std::log10(std::max(rmsL_vu, eps));
    const float dbfsR = 20.0f * std::log10(std::max(rmsR_vu, eps));

    // --- Reference level for hi-fi VU behavior ---
    float effectiveRefDbfs;
    if (ref.referenceDbfsOverride) {
        effectiveRefDbfs = static_cast<float>(ref.referenceDbfs);
    } else if (ref.deviceType == 1) {
        effectiveRefDbfs = -0.0f; // Microphone mode
    } else {
        effectiveRefDbfs = -14.0f; // System output mode
    }

    // Limita o alvo à escala física do medidor (batente inferior e superior).
// Sem isso, no silêncio absoluto o alvo vai para -240 dB, e a agulha
// demora uma eternidade para subir quando o som volta.
   const float targetVuL = std::clamp(dbfsL - effectiveRefDbfs, minVu, maxVu);
   const float targetVuR = std::clamp(dbfsR - effectiveRefDbfs, minVu, maxVu);

    if (!state.meterAwake && (rmsL_vu > 0.002f || rmsR_vu > 0.002f)) {
        ballisticsL.reset(targetVuL);
        ballisticsR.reset(targetVuR);
        state.meterAwake = true;
    }

    // --- Aplica a física mecânica real (Massa-Mola-Amortecedor) ---
    float vuL = ballisticsL.process(targetVuL, dt, minVu);
    float vuR = ballisticsR.process(targetVuR, dt, minVu);

    // --- Clamp to meter scale ---
    vuL = std::clamp(vuL, minVu, maxVu);
    vuR = std::clamp(vuR, minVu, maxVu);

    outVuL = vuL;
    outVuR = vuR;
}
