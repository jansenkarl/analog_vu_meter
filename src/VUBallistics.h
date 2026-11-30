#pragma once

class VUBallistics final {
  public:
    explicit VUBallistics(float initialDb = -20.0f);

    float process(float targetDb, float dtSeconds);
    void reset(float valueDb);

  private:
    float value_;      // Posição atual da agulha (em dB)
    float velocity_;   // Velocidade atual da agulha (dB/s)
    
    // Parâmetros físicos do sistema Massa-Mola-Amortecedor
    float naturalFreq_;   // Frequência natural (Hz). Define a velocidade de resposta.
    float dampingRatio_;  // Amortecimento. 1.0 = sem overshoot; < 1.0 = overshoot físico real.
};