/**
 * @file main.cpp
 * @brief Primary application entry point.
 *
 * Integrates the standard acoustic wave experiments, custom synthesizer
 * sequence generator, the Morse code transmitter (Seminar 4), and the new
 * Transmission Logger application (Seminar 5) into a single pipeline.
 */

#include <iostream>
#include <string>
#include "Wave.h"
#include "Rickroll.h"
#include "MorseEncoder.h"
#include "SignalProcessor.h"
#include "Repository/Repo.h"
#include "Service/Service.h"
#include "UI/UI.h"

/**
 * @brief Executes standard laboratory experiments related to acoustic waves.
 */
void runStandardExperiments() {
    std::cout << "Generating standard acoustic experiments...\n";

    float duration = 2.0f;
    float sr = 44100.0f;

    // Tremolo Effect
    SineWave carrier_tremolo(440.0f, 0.8f, sr);
    carrier_tremolo.computeSamples(duration);
    SineWave modulator_tremolo(5.0f, 1.0f, sr);
    modulator_tremolo.computeSamples(duration);

    AcousticWave tremolo = carrier_tremolo * modulator_tremolo;
    WaveOutput::saveSamples("tremolo.csv", tremolo);

    // Robot Effect
    SineWave carrier_robot(440.0f, 0.8f, sr);
    carrier_robot.computeSamples(duration);
    SquareWave gate_robot(8.0f, 1.0f, sr);
    gate_robot.computeSamples(duration);

    AcousticWave robot = carrier_robot * gate_robot;
    WaveOutput::saveSamples("robot.csv", robot);
}

/**
 * @brief Launches the Seminar 5 Transmission Logger CLI.
 *
 * Wires together the Repository, Service, and UI layers and hands
 * control to the interactive menu loop.
 */
void runTransmissionLogger() {
    std::cout << "\n=== Transmission Logger — Seminar 5 ===\n";
    Repo    repo;
    Service service(repo);
    UI      ui(service);
    ui.run();
}

/**
 * @brief Main execution routine.
 * @return Execution status code.
 */
int main() {
    std::cout << "Starting audio generation protocol...\n\n";

    // ── Seminar 3: acoustic wave experiments
    runStandardExperiments();
    std::cout << "\n";

    // ── Seminar 3 (cont.): Rickroll sequence
    generateRickrollSequence();
    std::cout << "\n";

    // ── Seminar 4: Morse Code Transmitter CLI 
    MorseEncoder::loadAlphabet("morse.txt");

    std::cout << "--- Morse Code Transmitter ---\n";

    char choice;
    do {
        std::string message;
        std::string filename;

        std::cout << "Enter message: ";
        std::getline(std::cin >> std::ws, message);

        std::cout << "Enter filename: ";
        std::getline(std::cin, filename);

        AcousticWave finalWave = MorseEncoder::encode(message);
        SignalProcessor::applyEcho(finalWave, 0.4f, 0.5f);

        float finalDuration = finalWave.getSampleCount() / 44100.0f;
        std::cout << "Encoded '" << message << "' (Length: " << finalDuration << " seconds).\n";

        WaveOutput::saveSamples(filename, finalWave);
        std::cout << "File saved to " << filename << ".\n\n";

        std::cout << "Do you want to send another message? (y/n): ";
        std::cin >> choice;
        std::cout << "\n";

    } while (choice == 'y' || choice == 'Y');

   
    runTransmissionLogger();

    std::cout << "\nAll processes completed successfully.\n";
    std::cout << "Execute Python conversion script to finalise WAV generation.\n";

    return 0;
}