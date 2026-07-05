# LibCheckpoint for AArch64

This is a minimal AArch64 placeholder for the checkpoint boot layer.

Current scope:

- link a small boot wrapper at `LINK_ADDRESS`
- embed a payload binary at `PAYLOAD_POSITION`
- branch to the embedded payload entry
- define a simple hand-written AArch64 checkpoint metadata header

Checkpoint restore support is intentionally not implemented yet.

Checkpoint format:

- public header: `include/a64_checkpoint_format.h`
- default values: `include/a64_cpt_default_values.h`
- no protobuf/nanopb dependency is required by the current AArch64 format
- the layout follows RISC-V libcheckpoint style: header, per-core layout,
  fixed architectural register blocks

Default minivirt address layout:

```text
gcpt_base + 0x000000: restorer code/data window
gcpt_base + 0x100000: checkpoint metadata or default core-0 data
gcpt_base + 0x200000: embedded payload
```

For the current platform `gcpt_base` is `0x40000000`, so the checkpoint metadata
base is `0x40100000`. If a checkpoint header is present there, per-core data
starts at `metadata_base + header.cpt_offset`. Without a header, the restorer
uses the default single-core layout and treats `0x40100000` as core-0 data.

Default register data size:

```text
base state through FPSIMD: 0x6210 bytes per core
full current layout:       0x70050 bytes per core
default stride:            0x100000 bytes per core
```

Build interface:

```sh
make \
  CROSS_COMPILE=/path/to/aarch64-none-linux-gnu- \
  PAYLOAD=/path/to/aarch64-payload.bin \
  LINK_ADDRESS=0x40000000 \
  PAYLOAD_POSITION=0x40200000 \
  O=/path/to/build \
  BINARY=/path/to/gcpt.bin
```
