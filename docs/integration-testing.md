# Testing
<!-- agent-hint
covers: the tests on a computer, the firmware build, what no test covers
source: test/, test_host/, .github/workflows/tests.yml
generated: no
verify: for f in test/*.c; do grep -q "$(basename $f)" docs/integration-testing.md || exit 1; done && grep -q 'v5.4.4' .github/workflows/tests.yml
see: index.md
-->

## On a computer

The tests need CMake, Git, a C compiler, Python 3 and a network connection. They need no ESP-IDF
and no device.

```bash
cmake -B build test_host/
cmake --build build --parallel
./build/test_host_runner
```

The runner returns 0 when all tests pass.

CMake downloads and builds mbedTLS 3.6, Unity and cJSON. The tests use the mbedTLS version that
ESP-IDF 5 has, not the one of the system. Lines that start with `[E]` are part of the tests.

| File | What it tests |
| :--- | :--- |
| `test_noise.c` | The version 3 handshake and messages |
| `test_protocol.c` | The state machine and the envelopes |
| `test_crypto.c` | The legacy ciphers and the key from a password |
| `test_binary.c` | The binary message format |
| `test_audio_util.c`, `test_vad_simple.c` | `audio_util.c` and `vad_simple.c` of the Voice PE example |
| `test_bus_names.c` | `bus_names.c` of the Voice PE example: both names of a reply, and its copies |
| `test_wav_header.c` | A copy of the WAV header functions of the Voice PE example. A change in `ovos_http.c` or `main.c` does not reach this test |

## Firmware build

CI builds each example with ESP-IDF v5.4.4. To do the same:

```bash
cd examples/text_satellite
idf.py set-target esp32
idf.py build
```

The Voice PE example needs `esp32s3`.

## What no test covers

`hivemind.c`, which connects the parts, is not in the tests on a computer. No test runs on a
device, and no test in this repository connects to hivemind-core. Several defects in
[Troubleshooting](troubleshooting.md) are in that part. After a change there, connect a device or a
program with a stand-in for `esp_websocket_client` to a real hivemind-core, and check that:

1. The state becomes 6, and the server logs `protocol v3 Noise session established`.
2. An utterance arrives and its answer comes back.
3. Binary audio arrives.
4. The device connects again after a restart of the server and of the device.
5. A wrong access key and a wrong PSK are refused.

---
[← Troubleshooting](troubleshooting.md) · [Home](index.md)
