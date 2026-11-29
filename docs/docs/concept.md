# General idea, concept development history and schematics

## A peculiar synthesis engine

We recently developed a real-time vocal synthesis algorithm based on physical modeling, as the main brick of the [Phonos](https://github.com/Ircam-RnD/phonos).

The synthesizer specificity lies in the glottis modeling. While most physically inspired real-time vocal synthesizers rely on the source-filter approximation, we use a self-oscillating vocal fold model, fully coupled to the wave propagation in the vocal tract (this type of model exists since a few decades but has not been used in real-time compatible programs before, to the best of our knowledge).
In turn, the control space is much more entangled, as various output signal characteristics may change when a single control parameter, such as a muscle activation, is varied. This is an additional difficulty when trying to get to a given target sound, but allows for more lively sounds under variation of a reduced number of parameters.

<figure markdown="span">

![Synthesis engine block diagram](media/synthesis_block.png){ width="350" }

<figcaption>Synthesis block</figcaption>

</figure>

The starting motivation for this work is to design a hardware interface for controlling this specific synthesis engine.

## Design goals

From the begining, a few elemnts were identified as the principal objectives of the design process:

- The target usecase for the instrument is live performance. In this context, we want it to be visible on stage, and for the musician's actions on the instrument to be visible also, as it would be the case with an acoustic instrument.
- As with an acoustic instrument, we also want our instrument to be autonomous. It must then run on battery, and have a way of producing its own sound, through the use of a loudspeaker or assimilated device.
- The size and disposition of the instrument must allow the musician to walk while playing it. This is to simplify its use in non-stage context, such as directly in the streets.

## The instrument as a body for digital voice

Combining both previous sections leads to a rather natural idea to further develop the concept: building the instrument as a vocal apparatus simili-replica, with physical controls over this replica connected to their digital counterparts in the digital synthesizer. This general idea is quite common with digital replicas of musical instruments, in the design of e.g. midi woodwind instruments.
The main difference with the voice case being that the real physical vocal apparatus is a part of the human body, not initially crafted by instrument makers.

We first have to choose to which parts of the vocal apparatus we want to associate a physical counterpart. Here, the choice is motivated by the numerical engine: our code represents the pressure at the output of the larynx, the larynx composed of the vocal folds activated through three muscular activations, the vocal tract as a space-time-varying tube, and acoustic radiation at the lips.

## Photomontages of the resulting idea

With the above in mind, it is time to choose the physical components of the instrument.
Our choices are described in the following table.

| Biological name | Biological mean of variation                                                | Instrument part equivalent                                                           | Musician's physical control                                      |
| --------------- | --------------------------------------------------------------------------- | ------------------------------------------------------------------------------------ | ---------------------------------------------------------------- |
| Lungs           | Respiratory muscles changing the subglottal pressure                        | Some kind of bag or pump                                                             | Application of a force on the bag, changin its internal pressure |
| Larynx          | Muscular activation of the vocal folds changing their mechanical properties | A joystick, or two axis controller with haptic stiffness to replicate muscle tension | Displacement of the controller                                   |
| Vocal tract     | Articulatory control of its shape                                           | Tube with a deformable part                                                          | Squeezing of the tube to change its geometry                     |
| Mouth           | Articulatory control of the opening                                         | Head with a mouth opening                                                            | No control, used as a loudpeaker enclosure only                  |

<figure markdown="span">

![Yo](media/vococorne1.png){ width="300" }

<figcaption>Original photomontage</figcaption>

<figure markdown="span">

![Yo](media/vococorne2.png){ width="300" }

<figcaption>Second photomontage, with stick and bellows</figcaption>

</figure>