# HiveMind client for ESP32
<!-- agent-hint
covers: entry page of the documentation, page list, protocol features compared with the Python client
source: components/hivemind/src/hivemind.c, components/hivemind/src/hivemind_protocol.c, components/hivemind/src/hivemind_noise.c
generated: no
verify: for f in $(ls docs/*.md | grep -v index); do grep -q "($(basename $f))" docs/index.md || exit 1; done && grep -q '25519_ChaChaPoly_SHA256' components/hivemind/src/hivemind_noise.c components/hivemind/include/hivemind_noise.h
see: getting-started.md
-->

Connect an ESP32 to a HiveMind server, with the encryption done on the chip.

```mermaid
flowchart LR
    M[Microphone, button, sensor] --> A[Your firmware]
    A <--> C[hivemind component]
    C <-->|"WebSocket, Noise encryption"| H[hivemind-core]
    H <--> O[OpenVoiceOS]
```

```c
hm_client_init(&client, &config);
hm_client_set_bus_cb(client, on_message);
hm_client_connect(client);
```

[Getting started](getting-started.md) has the full program.

## Pages

| Page | Content |
| :--- | :--- |
| [Getting started](getting-started.md) | Make the access key and the device keys, connect |
| [Configuration](configuration.md) | Each field of `hm_config_t` and the build options |
| [API](api.md) | Functions, callbacks, states and protocol support |
| [Examples](examples.md) | The text example and the microphone example |
| [Voice PE](voice-pe.md) | The example for the Home Assistant Voice Preview Edition |
| [Troubleshooting](troubleshooting.md) | Log messages, causes and known defects |
| [Testing](integration-testing.md) | Tests on a computer and the firmware build |

## Protocol support

The [Python client](https://github.com/JarbasHiveMind/hivemind-websocket-client) has the full
protocol. This component is behind it:

| Feature | This component | Python client |
| :--- | :--- | :--- |
| Protocol version | 3. Version 1 only with `legacy_hub` | 3. Version 1 only on request |
| Handshake | Noise `XXpsk2`, or `KKpsk0` when the server key is known | The same |
| Key from the password | No. You make it on a computer | Yes, with argon2id |
| Encryption | ChaCha20-Poly1305 with SHA-256 | Also AES-256-GCM and BLAKE2s |
| Bus messages | Received. hivemind-core drops the sent ones ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)) | Yes |
| Binary messages | Sent without metadata. Received without metadata | Yes, with metadata |
| Compressed messages | No | Yes |
| Messages larger than 8 KB | No. A received one ends the session ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)) | Yes |
| `wss://` | No | Yes |
| Escalate, propagate, query | Received only | Yes |
