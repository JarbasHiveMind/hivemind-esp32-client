# HiveMind client for ESP32
<!-- agent-hint
covers: entry page of the documentation, page list, protocol features of the component
source: components/hivemind/src/hivemind.c, components/hivemind/src/hivemind_protocol.c, components/hivemind/src/hivemind_noise.c
generated: no
verify: for f in $(ls docs/*.md | grep -v index); do grep -q "($(basename $f))" docs/index.md || exit 1; done && grep -q '25519_ChaChaPoly_SHA256' components/hivemind/src/hivemind_noise.c components/hivemind/include/hivemind_noise.h
see: getting-started.md
-->

Connect an ESP32 to a HiveMind server, with the encryption on the chip.

```mermaid
flowchart LR
    M[Microphone, button, sensor] --> A[Your firmware]
    A <--> C[hivemind component]
    C <-->|"WebSocket, Noise encryption"| H[hivemind-core]
    H <--> O[Agent, such as OpenVoiceOS]
```

Copy `components/hivemind` into the `components` directory of your project. Then start the
client:

```c
hm_client_init(&client, &config);
hm_client_set_bus_cb(client, on_message);
hm_client_connect(client);
```

[Getting started](getting-started.md) has the full program.

## Pages

| Page | Content |
| :--- | :--- |
| [Getting started](getting-started.md) | Set up the server, make the keys, connect |
| [Configuration](configuration.md) | Each field of `hm_config_t` and the build options |
| [API](api.md) | Functions, callbacks, states and binary types |
| [Examples](examples.md) | The text example and the microphone example |
| [Voice PE](voice-pe.md) | The example for the Home Assistant Voice Preview Edition |
| [Troubleshooting](troubleshooting.md) | Log messages, causes and known defects |
| [Testing](integration-testing.md) | Tests on a computer and the firmware build |

## Protocol support

| Feature | This component |
| :--- | :--- |
| Protocol version | 3. The older password handshake only with `legacy_hub` |
| Handshake | Noise `XXpsk2`. `KKpsk0` when the device knows the server key and the server offers it |
| Pre-shared key from the password | Not made on the chip. You make it on a computer |
| Encryption | ChaCha20-Poly1305 with SHA-256. A legacy session can also use AES-256-GCM |
| Bus messages | Received. hivemind-core drops the sent ones ([issue 18](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/18)) |
| Binary messages | Sent without metadata. The component cannot read one from hivemind-core |
| Compressed messages | No |
| Received messages larger than 8 KB | No. One ends the session ([issue 21](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/21)) |
| `wss://` | No |
| Escalate, propagate, query | Received only |
