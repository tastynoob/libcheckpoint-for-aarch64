# LibCheckpoint for AArch64

This is a minimal AArch64 placeholder for the checkpoint boot layer.

Current scope:

- link a small boot wrapper at `LINK_ADDRESS`
- embed a payload binary at `PAYLOAD_POSITION`
- branch to the embedded payload entry

Checkpoint restore support is intentionally not implemented yet.

Build interface:

```sh
make \
  CROSS_COMPILE=/path/to/aarch64-none-linux-gnu- \
  PAYLOAD=/path/to/aarch64-payload.bin \
  LINK_ADDRESS=0x40000000 \
  PAYLOAD_POSITION=0x40100000 \
  O=/path/to/build \
  BINARY=/path/to/gcpt.bin
```
