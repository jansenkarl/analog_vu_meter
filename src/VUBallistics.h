#pragma once


#pragma once

class VUBallistics final {
  public:
    explicit VUBallistics(float initialDb = -20.0f);

    // Adiciona minVu com valor padrão -20.0f
    float process(float targetDb, float dtSeconds, float minVu = -20.0f);
    void reset(float valueDb);

  private:
    float value_;
    float velocity_;
    float naturalFreq_;
    float dampingRatio_;
};
