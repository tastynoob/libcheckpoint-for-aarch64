# LibCheckpoint for AArch64

This is a minimal AArch64 checkpoint boot and restore layer.

Current scope:

- link a small boot wrapper at `LINK_ADDRESS`
- embed a payload binary at `PAYLOAD_POSITION`
- define a simple hand-written AArch64 checkpoint metadata header
- boot the embedded payload when no checkpoint metadata is present
- restore a single-core AArch64 checkpoint when metadata is present

The restorer currently restores PC, PSTATE, X0-X30, SP_EL0-SP_EL3,
ELR_EL1-EL3, SPSR_EL1-EL3, the supported system-register records, and FPSIMD
state. Restoring ELR/SPSR is required for checkpoints taken while a higher EL
is handling an exception from a lower EL.

This is a CPU performance checkpoint format, not a device snapshot. GIC, UART,
and other device state are not restored. SVE, SME, MTE, and pointer
authentication state are rejected when marked live in the checkpoint.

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
