# Configuration
<!-- agent-hint
covers: every field of hm_config_t, the Kconfig options, the mbedTLS options, fixed limits
source: components/hivemind/include/hivemind.h, components/hivemind/src/hivemind.c, components/hivemind/Kconfig, examples/text_satellite/sdkconfig.defaults
generated: no
verify: for f in host port username access_key password site_id preferred_cipher preferred_encoding reconnect_ms noise_psk_hex noise_static_key_hex noise_server_key_hex legacy_hub; do grep -q "^| \`$f\`" docs/configuration.md && grep -qE "[ *]$f;" components/hivemind/include/hivemind.h || exit 1; done
see: api.md
-->

`hm_client_init` copies the values of an `hm_config_t`. `host` and `password` are required. Without
one of them, the call returns `ESP_ERR_NO_MEM`. The server also requires `username` and
`access_key`.

## Connection

| Field | Default | Meaning |
| :--- | :--- | :--- |
| `host` | Required | Name or address of the server |
| `port` | `5678` | Port of the server |
| `username` | Empty | A name for the device. The server refuses an empty one, so set it |
| `access_key` | Empty | The access key from `add-client`. The server refuses an empty one |
| `password` | Required | The password from `add-client`. Only a legacy session uses it |
| `site_id` | `unknown` | The place of the device, such as `kitchen` |
| `reconnect_ms` | `5000` | Time before a new attempt after a lost connection. `0` also gives 5000 ([issue 17](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/17)) |

## Keys for protocol version 3

| Field | Default | Meaning |
| :--- | :--- | :--- |
| `noise_psk_hex` | `NULL` | The PSK, as 64 hexadecimal characters. hivemind-core 5 requires it |
| `noise_static_key_hex` | A random key at each `hm_client_init` | The private key of the device. Set it, or the server refuses the device after a restart |
| `noise_server_key_hex` | `NULL` | The public X25519 key of the server. When set, the device accepts no other server |

[Getting started](getting-started.md) shows the commands for the first two keys. The component
reads the other two keys only when `noise_psk_hex` is set.

Without `noise_server_key_hex`, the component accepts the key of the first server that proves the
PSK. It keeps that key in memory until `hm_client_free` or a restart.

## Legacy servers

| Field | Default | Meaning |
| :--- | :--- | :--- |
| `legacy_hub` | `false` | Permits the old password handshake when the version 3 handshake cannot start |
| `preferred_cipher` | AES-256-GCM | `HM_CIPHER_AES_GCM` or `HM_CIPHER_CHACHA20_POLY1305`, for a legacy session only |
| `preferred_encoding` | Hexadecimal | Has no effect ([issue 17](https://github.com/JarbasHiveMind/hivemind-esp32-client/issues/17)) |

The old handshake has no forward secrecy. Do not set `legacy_hub` for hivemind-core 5, which does
not offer that handshake. The component runs PBKDF2 with 100,000 rounds on the chip for a legacy
session.

## Build options

Set these in `sdkconfig.defaults`. ESP-IDF does not enable ChaCha20-Poly1305 by default:

```text
CONFIG_MBEDTLS_HARDWARE_AES=y
CONFIG_MBEDTLS_PKCS5_C=y
CONFIG_MBEDTLS_CHACHA20_C=y
CONFIG_MBEDTLS_POLY1305_C=y
CONFIG_MBEDTLS_CHACHAPOLY_C=y
CONFIG_MBEDTLS_GCM_C=y
```

The **HiveMind Client** menu has three options. The component itself reads none of them:

| Option | Default | Effect |
| :--- | :--- | :--- |
| `HIVEMIND_RECONNECT_MS` | `5000` | The examples copy it to `reconnect_ms` |
| `HIVEMIND_WS_BUFFER_SIZE` | `8192` | None |
| `HIVEMIND_LOG_LEVEL` | `3` | None. Use `esp_log_level_set` |

## Limits

| Limit | Value |
| :--- | :--- |
| One received message | 8192 bytes, and in a legacy session less than 4096 bytes after decryption |
| One sent bus message, with its envelope | Less than 8192 bytes. In a legacy session, at most 4045 bytes with AES-256-GCM or 4049 bytes with ChaCha20-Poly1305 |
| Stack of a task that sends a bus message | More than 8 KB, or more than 12 KB in a legacy session. The send functions hold these buffers |
| Metadata of a binary message | None sent |
| A binary message from hivemind-core | The component cannot read it |
| Transport | `ws://` only. The access key is readable on the network, the messages are not |

---
[← Getting started](getting-started.md) · [Home](index.md) · [API →](api.md)
