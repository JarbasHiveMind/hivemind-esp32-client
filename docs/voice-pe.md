# Voice PE
<!-- agent-hint
covers: the voice_pe_satellite example, its modes, controls, LED colors, pins and limits
source: examples/voice_pe_satellite/main/
generated: no
verify: for p in SDA:5 SCL:6 BCLK:13 LRCLK:14 DIN:15 DOUT:10 LED_PIN:21 AMP_EN:47 DIAL_A:16 DIAL_B:18; do grep -qE "VP_[A-Z0-9_]*${p%%:*} +${p##*:}\b" examples/voice_pe_satellite/main/voice_pe_hw.h || exit 1; done && for k in $(grep -oE 'config EXAMPLE_(LISTEN|STT|TTS)_[A-Z_0-9]+' examples/voice_pe_satellite/main/Kconfig.projbuild | sed 's/config //'); do grep -q "$k" docs/voice-pe.md || exit 1; done
see: troubleshooting.md
-->

`examples/voice_pe_satellite` is firmware for the Home Assistant Voice Preview Edition. The board
has an ESP32-S3, a microphone processor (XMOS), a speaker codec (AIC3204), a ring of 12 LEDs, a
button, a dial and a mute switch.

The example needs the change in [Examples](examples.md#add-the-keys). It replaces the original
firmware of the device. Read [Known defects](#known-defects) before you flash it: with
hivemind-core 5, the source shows that no mode completes a voice exchange.

## Build and flash

```bash
cd examples/voice_pe_satellite
idf.py set-target esp32s3
idf.py menuconfig
idf.py -p /dev/ttyACM0 flash monitor
```

The build downloads `esp-sr` and `led_strip`. It needs the 16 MB of flash that the board has.

## Modes

The menu **HiveMind Voice PE Satellite** has three choices. CI builds the defaults.

When to listen:

| Option | Behavior |
| :--- | :--- |
| `EXAMPLE_LISTEN_WAKE_WORD` (default) | The device detects a wake word, then records until silence |
| `EXAMPLE_LISTEN_VAD_ONLY` | Intended to record when the device hears speech, and to let the server detect the wake word. It does not work: see [Known defects](#known-defects) |

How speech goes to the server:

| Option | Behavior |
| :--- | :--- |
| `EXAMPLE_STT_HM_BINARY` (default) | Binary messages while you speak |
| `EXAMPLE_STT_HM_B64` | One bus message `recognizer_loop:b64_transcribe` at the end |
| `EXAMPLE_STT_HTTP` | A request to the OVOS speech server at `EXAMPLE_OVOS_STT_URL` |

How the answer comes back as sound:

| Option | Behavior |
| :--- | :--- |
| `EXAMPLE_TTS_HM_BINARY` (default) | Binary audio from the server |
| `EXAMPLE_TTS_HM_B64` | A bus message `speak:b64_audio` and its response |
| `EXAMPLE_TTS_HTTP` | A request to the OVOS speech server at `EXAMPLE_OVOS_TTS_URL` |

The binary modes need a server with
[hivemind-audio-binary-protocol](https://github.com/JarbasHiveMind/hivemind-audio-binary-protocol).
The base64 speech input needs that plugin, or `ovos-dinkum-listener` behind hivemind-core. The
base64 speech output needs that plugin, or an `ovos-audio` older than 2.1.0a1 behind
hivemind-core. Later releases of `ovos-audio` keep the direction of the request on the audio, so
hivemind-core does not send it to the device.

The satellite accepts the current name and the legacy name of a spoken reply (`ovos.utterance.speak`,
`speak`) and of its audio (`ovos.audio.speech`, `speak:b64_audio.response`). When a server sends both
names of one message, the satellite plays it once. Firmware that knows only the legacy names stays
silent with a server that sends the current names, until you flash the current example.

The firmware uses the first WakeNet model that it finds in the `model` partition. Select the model
in the ESP Speech Recognition menu. `EXAMPLE_LANGUAGE` sets the language of the base64 speech input
and of the HTTP requests, `en-us` by default. The base64 speech output sends no language.

## Controls

The center button starts a recording, and a second press ends it. A press does not reset the speech
detector. So a recording that a wake word or speech started can continue until the device hears
silence. With `EXAMPLE_LISTEN_VAD_ONLY`, a recording gets no audio ([Known defects](#known-defects)).

The dial sets the volume. In the wake word mode, the mute switch stops the recording. With
`EXAMPLE_LISTEN_VAD_ONLY`, it does not stop a recording that the button started.

| LED color | State |
| :--- | :--- |
| Dim white | Waits |
| Cyan | Wake word. After its own detection, the device goes to blue at once, unless it already records |
| Blue | Records |
| Purple | Waits for the answer |
| Green | Speaks |
| Orange | Muted |
| Red | The connection is lost |

## Pins and settings

`voice_pe_hw.h` has all pins. The second table names the file of each setting that it lists.

| Part | GPIO |
| :--- | :--- |
| I2C data, clock | 5, 6 |
| XMOS reset | 4 |
| Microphone clock, word select, data | 13, 14, 15 |
| Speaker clock, word select, data | 8, 7, 10 |
| Speaker amplifier | 47 |
| LED data, LED power | 21, 45 |
| Button, mute switch | 0, 3 |
| Dial | 16, 18 |

The microphone runs at 16 kHz and the speaker at 48 kHz. The firmware takes all speech as 16 kHz
mono and repeats each sample three times. It does not convert another sample rate, so such an
answer plays at the wrong speed.

| Setting | Value | File |
| :--- | :--- | :--- |
| Silence after speech that ends a recording with `EXAMPLE_LISTEN_VAD_ONLY`. No effect: see [Known defects](#known-defects) | `VP_MAX_SILENCE_MS`, 6000 | `voice_pe_hw.h` |
| Silence that ends a recording after a wake word | `VAD_SILENCE_FRAMES_THRESHOLD`, 20 frames | `speech_detect.c` |
| Loudness that counts as speech with `EXAMPLE_LISTEN_VAD_ONLY`. No effect: see [Known defects](#known-defects) | `VAD_ENERGY_THRESHOLD`, 200 | `vad_simple.c` |
| Longest recording for base64 and HTTP | `REC_MAX_SAMPLES`, 15 s | `main.c` |

In the wake word mode, silence does not end a recording that the button started, unless the device
then detects the wake word. Press the button again to end it.

## Known defects

- With `EXAMPLE_LISTEN_VAD_ONLY`, the device never detects speech and sends no audio. One
  microphone read gives at most 256 samples, and the loop drops each read of fewer than 480.
- The wake word mode also drops each read that is shorter than the feed chunk of ESP-SR.
  `speech_detect.h` gives 480 samples as the typical chunk. With a chunk of more than 256 samples,
  the device detects no wake word and sends no audio.
- Each recording starts with a bus message. The tasks that send it have 4 KB or 8 KB of stack, and
  [one send needs more than 8 KB](api.md#functions). So a recording overflows the stack.
- hivemind-core drops each bus message of the firmware
  ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)). So the base64
  and HTTP speech inputs give no answer.
- The default speech input sends each block as a complete recording, and the default speech output
  never asks for the audio
  ([issue 23](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/23)).
- The component cannot read [binary speech audio](api.md#callbacks) from hivemind-core.
- A base64 recording must fit in an 8 KB message, which holds about 0.2 s of sound. A received
  message larger than 8 KB ends the session
  ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)).
- The playback buffer holds 32 KB, about one second of sound. The base64 and HTTP outputs put a
  whole answer into it in one call, so a longer answer does not play.
- The HTTP speech output puts the answer text into the URL without URL encoding.
- The LEDs stay orange after you release the mute switch, until the next change of state.

---
[← Examples](examples.md) · [Home](index.md) · [Troubleshooting →](troubleshooting.md)
