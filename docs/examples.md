# Examples
<!-- agent-hint
covers: the text and microphone examples, their settings, the changes that hivemind-core 5 needs
source: examples/text_satellite/, examples/mic_satellite/
generated: no
verify: for k in $(grep -ohE 'EXAMPLE_HIVEMIND_[A-Z]+' examples/text_satellite/main/Kconfig.projbuild examples/mic_satellite/main/Kconfig.projbuild | sort -u); do grep -q "$k" docs/examples.md || exit 1; done && grep -q 'I2S_BCK_PIN *26' examples/mic_satellite/main/main.c && ! grep -rq psk examples/text_satellite examples/mic_satellite
see: voice-pe.md
-->

The repository has three ESP-IDF projects. Each one builds in CI, and none can connect to
hivemind-core 5 without a change:

| Example | Chip | What it does |
| :--- | :--- | :--- |
| `examples/text_satellite` | ESP32 | Sends "hello world" and logs each spoken reply |
| `examples/mic_satellite` | ESP32 | Sends the sound of an I2S microphone |
| `examples/voice_pe_satellite` | ESP32-S3 | A full voice device. See [Voice PE](voice-pe.md) |

## Add the keys

The examples have no setting for the device keys
([issue 20](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/20)). Make the keys as in
[getting started](getting-started.md), and add two lines to `config` in `main/main.c`:

```c
.noise_psk_hex = "THE_PSK",
.noise_static_key_hex = "THE_DEVICE_KEY",
```

The examples also need a larger stack for the WebSocket task, or the handshake can overflow it
([issue 26](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/26)). Set
`.task_stack` as in [Write the program](getting-started.md#5-write-the-program).

Do not commit the file with the keys in it.

## Build and flash

```bash
cd examples/text_satellite
idf.py set-target esp32
idf.py menuconfig
idf.py -p /dev/ttyUSB0 flash monitor
```

In the menu, set the Wi-Fi name and password under **Example Connection Configuration**. Set the
server in the menu of the example:

| Option | Value |
| :--- | :--- |
| `EXAMPLE_HIVEMIND_HOST` | Address of the server |
| `EXAMPLE_HIVEMIND_KEY` | The access key |
| `EXAMPLE_HIVEMIND_PASSWORD` | The password |

The port is fixed to 5678 in `main.c`.

## Text example

The example calls `hm_send_utterance` in the state callback, and gets no answer from
hivemind-core 5. With the keys and the larger stack in place, the source shows three more defects:

- The callback sends from the WebSocket task.
  [A bus message needs more than 8 KB of stack](api.md#functions), so a stack that is only large
  enough for the handshake can overflow.
- The first call comes before the handshake ends
  ([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)).
  The server closes the connection when the utterance arrives at that time.
- The server drops an utterance that arrives after the handshake
  ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)).

## Microphone example

The example reads an INMP441 microphone at 16 kHz, 16-bit mono:

| Microphone pin | GPIO |
| :--- | :--- |
| Clock | 26 |
| Word select | 25 |
| Data | 22 |

Change the pins at the top of `main.c`. The example sends each block of 1024 bytes as
`HM_BIN_STT_HANDLE`, which the server reads as a complete recording. Use `HM_BIN_RAW_AUDIO` for a
stream ([issue 23](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/23)).

The state callback starts the capture task, and the callback runs two times for one connection. So
each connection adds two tasks, and they can send before the handshake ends
([issue 19](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/19)).

The example plays no sound. Like the text example, it logs the text of each spoken reply
(`ovos.utterance.speak` or the legacy `speak`).

---
[← API](api.md) · [Home](index.md) · [Voice PE →](voice-pe.md)
