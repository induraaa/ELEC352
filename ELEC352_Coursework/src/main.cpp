#include "stm32f4xx_hal.h"
#include "board.h"
#include "LedMatrix.h"
#include "Microphone.h"
#include "SpectrumAnalyser.h"
#include "VectorDisplay.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>

int main()
{
    Board_Init();
    printf("Starting microphone spectrum display...\r\n");

    LedMatrix matrix;
    matrix.Initialise();

    Microphone microphone;
    microphone.Initialise();

    if (!microphone.IsReady() || !microphone.StartSampling(12800U))
    {
        printf("Microphone setup failed.\r\n");
        while (1) {}
    }

    SpectrumAnalyser analyser;

    if (!analyser.Initialise(microphone.GetSampleRateHz()) ||
        !analyser.SetAutomaticGain(false, 100.0f) ||
        !analyser.SetDecibelScale(true, 30.0f))
    {
        printf("Spectrum analyser setup failed.\r\n");
        while (1) {}
    }

    VectorDisplay display;

    constexpr std::size_t SAMPLE_COUNT = SpectrumAnalyser::SAMPLE_COUNT;
    constexpr std::size_t BAND_COUNT = SpectrumAnalyser::BAND_COUNT;
    constexpr std::size_t ROW_COUNT = VectorDisplay::ROW_COUNT;

    float samples[SAMPLE_COUNT] = {};
    float levels[BAND_COUNT] = {};
    uint16_t pattern[ROW_COUNT] = {};

    bool firstFrame = true;

    while (1)
    {
        matrix.Refresh();

        if (!microphone.Update(samples, SAMPLE_COUNT))
            continue;

        if (!analyser.Process(samples, SAMPLE_COUNT, levels, BAND_COUNT))
            continue;

        if (!display.Process(levels, BAND_COUNT, pattern, ROW_COUNT))
            continue;

        matrix.LoadPattern(pattern);

        if (firstFrame)
        {
            printf("Setup successful. First display frame loaded.\r\n");
            firstFrame = false;
        }
    }
}