#include <Arduino.h>
#include <Audio.h>
#include <Trill.h>

#include "audio_synth_voice.h"

Trill trillSensor;
boolean touchActive = false;

AudioSynthWaveformDc envelop;
AudioSynthVoice synth1;
AudioOutputI2S i2s;
AudioConnection patchCordEnvelop(envelop, 0, synth1, 0);
AudioConnection c1(synth1, 0, i2s, 0);
AudioConnection c2(synth1, 0, i2s, 1); // Audio stream setup

void setup()
{
  Serial.begin(115200);

  // Trill bar setup
  int ret;
  while ((ret = trillSensor.setup(Trill::TRILL_BAR)))
  {
    Serial.println("failed to initialise trillSensor");
    Serial.print("Error code: ");
    Serial.println(ret);
  }

  // Audio connections require memory to work
  AudioMemory(12);

  synth1.begin();
  synth1.getProc()->get_vocal_folds()->set_muscles_activation(0, 0, 0.4);
  synth1.getProc()->get_vocal_folds()->set_noise_ratio(0.4);
  synth1.getProc()->get_resonator()->set_N_update_geometry(20);

  Serial.println("Audio chain started");
}

void loop()
{
  // Serial.println((float)analogRead(A17) / 300 * 5000.f);
  float val = (float)analogRead(A17) / 300 - 0.1;

  envelop.amplitude(0.5 * (val + abs(val)), 50);
  trillSensor.read();
  if (trillSensor.getNumTouches() > 0)
  {
    // envelop.amplitude((float)trillSensor.touchSize(0) / 4096, 100);
    synth1.getProc()->get_vocal_folds()->set_muscles_activation((float)trillSensor.touchLocation(0) / 3200, 0.8, 0.48);
    touchActive = true;
    // Serial.println(trillSensor.touchSize(0));
    Serial.println(trillSensor.touchLocation(0));
  }
  else if (touchActive)
  {
    // Print a single line when touch goes off
    // Serial.println("0 0");
    touchActive = false;

    // envelop.amplitude(0, 100);
  }
}