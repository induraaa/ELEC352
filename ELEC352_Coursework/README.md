# ELEC352 – Microphone Spectrum Display

A real-time audio spectrum display developed for the ELEC352 embedded programming coursework at the University of Plymouth. The system uses the microphone on the STM32 NUCLEO-F439ZI board to capture sound and displays its frequency content on a 16-column by 8-row LED matrix.

Each LED-matrix column represents one frequency band. The height of the bar indicates the relative strength of the signal in that band.

## Hardware and software

- **Microcontroller board:** STM32 NUCLEO-F439ZI
- **Framework:** STM32Cube HAL
- **Build environment:** PlatformIO
- **Display:** 16-column × 8-row LED matrix on the module support board
- **Input:** On-board microphone connected through the ADC
- **Serial monitor:** 115200 baud via the ST-LINK Virtual COM Port

## How it works

The application is divided into four main classes, each with a separate responsibility:

1. **Microphone** – configures the ADC and collects blocks of microphone samples at a requested sampling rate.
2. **SpectrumAnalyser** – removes the DC component, applies a Hann window, performs a 128-point FFT and converts the result into 16 frequency-band levels.
3. **VectorDisplay** – converts the 16 band levels into an eight-row, 16-bit LED pattern.
4. **LedMatrix** – transfers the pattern to the LED matrix and refreshes its rows using multiplexing.

The `main.cpp` file initialises the board and these classes, owns the sample, level and display arrays, and connects the stages. The main loop calls `Refresh()` continuously so the LED matrix keeps scanning while the microphone collects the next block. When a complete block is available, it is processed and the resulting pattern is loaded onto the matrix.

If a processing stage fails, the loop skips that update and leaves the previous display pattern in place.

## Sampling and spectrum settings

The application uses the following settings:

| Parameter | Value |
|---|---:|
| Sampling rate | 12,800 samples/second |
| Samples per block | 128 |
| Approximate block duration | 10 ms |
| FFT size | 128 points |
| FFT bin spacing | 100 Hz |
| Display frequency bands | 16 |
| FFT bins grouped per band | 4 |
| Fixed amplitude reference | 100 counts |
| Display range | 30 dB |
| Automatic gain control | Disabled |

The Nyquist frequency is 6.4 kHz, which is half the sampling rate. Frequencies above this limit cannot be represented uniquely by the sampled signal and may appear at incorrect lower frequencies due to aliasing.

The analyser produces normalised display levels rather than calibrated sound-pressure measurements.

## Project structure

```text
ELEC352_Coursework/
├── include/
│   ├── LedMatrix.h
│   ├── LedMatrixDemo.h
│   ├── Microphone.h
│   ├── SpectrumAnalyser.h
│   ├── VectorDisplay.h
│   └── VectorSignalGenerator.h
├── lib/
│   └── BoardSupport/
│       ├── board.cpp
│       ├── board.h
│       ├── serial.cpp
│       └── serial.h
├── src/
│   ├── LedMatrix.cpp
│   ├── LedMatrixDemo.cpp
│   ├── Microphone.cpp
│   ├── SpectrumAnalyser.cpp
│   ├── VectorDisplay.cpp
│   ├── VectorSignalGenerator.cpp
│   ├── interrupts.cpp
│   └── main.cpp
├── tests/
├── platformio.ini
└── README.md
```

The main application uses the Microphone, SpectrumAnalyser, VectorDisplay and LedMatrix classes. The demo and signal-generator files are retained as supporting coursework code; they are not part of the main microphone-processing sequence.

## Building and running

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the PlatformIO IDE extension.
2. Open the `ELEC352_Coursework` folder in Visual Studio Code.
3. Connect the NUCLEO-F439ZI board using its ST-LINK USB connection and attach the LED matrix module.
4. In the PlatformIO toolbar, select **Build** to compile the project.
5. Select **Upload** to program the board.
6. Open the PlatformIO Serial Monitor and set the baud rate to **115200**.

The serial monitor should first display:

```text
Starting microphone spectrum display...
```

After the microphone has supplied a complete block and both processing stages have succeeded, it should display:

```text
Setup successful. First display frame loaded.
```

The LED matrix should then respond to sound, with stronger frequency components producing taller bars in their corresponding columns.

## Demonstration

A demonstration video can be linked here once the final video has been uploaded:

[Insert demonstration video link]

## Notes

- The sample, band-level and display-pattern arrays are declared in `main()` and passed between the classes.
- The microphone fills a complete 128-sample block before the analyser processes it.
- The matrix refresh function is called on every pass through the main loop to maintain the multiplexed display.
- The display is intended to show relative frequency content; it is not a calibrated audio measurement instrument.
