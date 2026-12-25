# AGENTS.md for hivemind-esp32-client

An ESP-IDF component in C that connects an ESP32 to
[hivemind-core](https://github.com/JarbasHiveMind/HiveMind-core) over the HiveMind protocol.

## Map

| Path | Content |
| :--- | :--- |
| `components/hivemind/include/hivemind.h` | The public API |
| `components/hivemind/src/hivemind.c` | WebSocket events, callbacks, sending |
| `components/hivemind/src/hivemind_protocol.c` | The handshake and the message envelope |
| `components/hivemind/src/hivemind_noise.c` | Noise for protocol version 3 |
| `components/hivemind/src/hivemind_crypto.c` | Ciphers for legacy sessions |
| `components/hivemind/src/hivemind_binary.c` | The binary message format |
| `examples/` | Three ESP-IDF projects |
| `test/`, `test_host/` | Tests, and the CMake project that runs them on a computer |
| `docs/` | The documentation. Start at `docs/index.md` |

## Tests

```bash
cmake -B build test_host/ && cmake --build build --parallel && ./build/test_host_runner
```

CI also builds each example with ESP-IDF. `hivemind.c` has no test. Connect it to a real
hivemind-core before you say that a protocol change works. `docs/integration-testing.md` has the list.

## Rules of this code

- The Noise handshake is mandatory. The legacy handshake runs only when the operator sets
  `legacy_hub`. Never choose it from what the server advertises.
- The PSK is made on a computer. Never add argon2id to the device.
- The static key identifies the device. Never make a new one on a reconnect, because the server
  refuses it.
- A refused handshake must fail at once and not start the reconnect timer. The code does not do this:
  it starts the timer after each lost connection. See issue 22.
- The firmware in the field must keep working. Do not change the format of a message that an older
  server accepts.
- The access key identifies the device and is not a secret. The PSK, the static key and the password
  are secrets. Never commit a real one, and never write one to a log.
- Transport is `ws://`. The Noise session protects the messages.

## Rules for changes

- Branch from `dev` and open a draft pull request against `dev`. Never push to `dev` or `master`,
  and never merge a release pull request.
- Use conventional commits. `feat:` is only for a feature that a user sees.
- Each pull request, issue and comment that an agent writes starts with a line that names the model
  and says that no human reviewed the text.
- Dependencies go in `idf_component.yml` with a minimum version. Commit no `managed_components/`, no
  `build/` and no lockfile, and add no GPL or AGPL dependency.
- A regression test fails before the fix and passes after it.
- Documentation is timeless and has no notes about the change. Run each command before you document
  it, and say when something did not run on a device.
