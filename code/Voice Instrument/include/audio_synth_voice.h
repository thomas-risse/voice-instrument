#ifndef AUDIO_SYNTH_VOICE_H
#define AUDIO_SYNTH_VOICE_H

#include <Arduino.h>
#include <Audio.h>
#include "articulation.h"
#include "voice.h"

class AudioSynthVoice : public AudioStream
{
public:
  AudioSynthVoice() : AudioStream(1, inputQueueArray)
  {
    sr = AUDIO_SAMPLE_RATE_EXACT;
    dt = 1.0f / sr;

    proc = std::make_shared<phonos::Voice<phonos::BodyCoverPair<float>, float>>(sr, true);

    art.SetFromVowel(phonos::vowels::a);
    proc->get_resonator()->set_l0(17e-2);
    proc->get_resonator()->set_time_varying_geometry(true);
    proc->get_resonator()->set_lp_frequencies(100);
    proc->get_resonator()->SetTargetGeometryFromArticulation(art);
    proc->get_vocal_folds()->set_noise_ratio(0.08);

    proc->set_lambda_sav(1000);
  }

  void update(void)
  {
    audio_block_t *blockIn, *blockOut;
    blockIn = receiveReadOnly(0);

    blockOut = allocate();
    if (blockOut == NULL)
    {
      return;
    }
    // Serial.println("coucou");
    float val = 0;
    for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++)
    {
      if (blockIn != NULL)
      {
        Pin = ((float)blockIn->data[i] / (float)32767.0) * 3000.0f;
      }
      else
      {
        Pin = 0;
      }
      val = process();
      blockOut->data[i] = (int16_t)(val * 32767.0f);
    }
    if (blockIn != NULL)
    {
      // Serial.println((float)blockIn->data[0] / (float)32767.0);
      release(blockIn);
    }
    transmit(blockOut, 0);
    release(blockOut);
  }

  void setPin(float in)
  {
    Pin = in;
  }

  std::shared_ptr<phonos::Voice<phonos::BodyCoverPair<float>, float>> getProc()
  {
    return proc;
  }

private:
  audio_block_t *inputQueueArray[1];
  float sr, dt;
  float Pin{0};
  phonos::Articulation art;
  std::shared_ptr<phonos::Voice<phonos::BodyCoverPair<float>, float>> proc;
  float process()
  {
    proc->Process(Pin);
    return proc->ReadRadiatedPressure() / float(3162);
  }
};

#endif // AUDIO_SYNTH_VOICE_H