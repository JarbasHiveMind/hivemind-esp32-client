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

The example needs the change in [Examples](examples.md#add-the-keys), and it has the defects of the
last section. It replaces the original firmware of the device.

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
| `EXAMPLE_LISTEN_VAD_ONLY` | The device sends all speech, and the server detects the wake word |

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

The binary and base64 modes need a server with
[hivemind-audio-binary-protocol](https://github.com/JarbasHiveMind/hivemind-audio-binary-protocol).
The wake word is the WakeNet model that you select in the ESP Speech Recognition menu.
`EXAMPLE_LANGUAGE` sets the language, `en-us` by default.

## Controls

The center button starts and stops a recording in each mode. The dial sets the volume. The mute
switch stops the recording.

| LED color | State |
| :--- | :--- |
| Dim white | Waits |
| Cyan | Wake word detected |
| Blue | Records |
| Purple | Waits for the answer |
| Green | Speaks |
| Orange | Muted |
| Red | No connection |

## Pins and settings

`voice_pe_hw.h` has all pins and times.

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

The microphone runs at 16 kHz and the speaker at 48 kHz. The firmware repeats each sample three
times, which is enough for speech.

| Setting | Value | File |
| :--- | :--- | :--- |
| Silence that ends a recording without a wake word | `VP_MAX_SILENCE_MS`, 6000 | `voice_pe_hw.h` |
| Silence that ends a recording after a wake word | `VAD_SILENCE_FRAMES_THRESHOLD`, 20 frames | `speech_detect.c` |
| Loudness that counts as speech | `VAD_ENERGY_THRESHOLD`, 200 | `vad_simple.c` |
| Longest recording for base64 and HTTP | `REC_MAX_SAMPLES`, 15 s | `main.c` |

## Known defects

- The default speech input sends each block as a complete recording, and the default speech output
  never asks for the audio
  ([issue 23](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/23)).
- The base64 input is limited to 8 KB, which is less than a word. A spoken answer is larger than
  8 KB, so it ends the session
  ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)).
- Every mode sends bus messages, which hivemind-core drops
  ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)).

---
[← Examples](examples.md) · [Home](index.md) · [Troubleshooting →](troubleshooting.md)
