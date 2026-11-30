#include <Eigen/Dense>
#include <Arduino.h>
#include <Audio.h>

#include "measured_param.h"
#include "audio_synth_voice.h"
#include "articulation.h"

// Connected pins
auto photoPin = A0; // Analog pin number Ai
auto switchPin = 0;
// u_int8_t ledPin = 3;

// Audio stream setup
AudioSynthVoice synth1;
AudioOutputI2S i2s1;
// AudioAmplifier amplifier;
AudioSynthWaveformDc envelop;
// AudioAmplifier amplifierOut;
// AudioFilterStateVariable filter;
AudioConnection patchCordEnvelop(envelop, 0, synth1, 0);
// AudioConnection patchCordOutGain(synth1, 0, amplifierOut, 0);
// AudioConnection         patchCordFilter(filter, 0, amplifierOut, 0);
// AudioConnection patchCord3(amplifierOut, 0, i2s1, 0);
// AudioConnection patchCord4(amplifierOut, 0, i2s1, 1);

// General synthesis params
float minFreq{150}, maxFreq{500};
float minF1{200}, maxF1{750};
float minF2{500}, maxF2{2200};
phonos::Articulation art;

void setup()
{
  Serial.begin(115200);

  // Pin config
  pinMode(LED_BUILTIN, OUTPUT);

  // Onboard led lightup
  digitalWrite(LED_BUILTIN, HIGH);

  // Audio connections require memory to work
  AudioMemory(12);

  Serial.println("Audio chain started");

  // Init muscle activations
  synth1.getProc()->get_vocal_folds()->set_muscles_activation(0, 0, 0.49);

  art.SetFromVowel(phonos::vowels::a);
}

void loop() {
};