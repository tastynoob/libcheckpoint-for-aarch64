# LibCheckpoint for AArch64

This is a minimal AArch64 checkpoint boot and restore layer.

Current scope:

- link a small boot wrapper at `LINK_ADDRESS`
- embed a payload binary at `PAYLOAD_POSITION`
- define a single streaming AArch64 checkpoint snapshot header
- boot the embedded payload when no snapshot magic is present
- restore a single-core AArch64 checkpoint when metadata is present
- halt in the boot wrapper if snapshot restore fails

The restorer currently restores PC, PSTATE, X0-X30, SP_EL0-SP_EL3,
ELR_EL1-EL3, SPSR_EL1-EL3, common system registers, FPSIMD, SVE, and
pointer-authentication key state. Restoring ELR/SPSR is required for checkpoints
taken while a higher EL is handling an exception from a lower EL.

This is a CPU performance checkpoint format, not a device snapshot. GIC, UART,
and other device state are not restored. SME and MTE state are rejected when
marked live in the checkpoint. MTE needs both system registers and allocation
tag memory; the current MTE block only reserves register/tag metadata.

Feature flags describe live checkpoint state, not merely host CPU features:

- `A64_CPT_FLAG_HAS_FPSIMD`: FPSIMD register block is complete and live.
- `A64_CPT_FLAG_HAS_SVE`: SVE state is live. The SVE block must be complete,
  and the restore CPU must report SVE in `ID_AA64PFR0_EL1`.
- `A64_CPT_FLAG_HAS_PAUTH`: pointer-authentication keys are live, and the
  restore CPU must report PAuth in `ID_AA64ISAR1_EL1`.
- `A64_CPT_FLAG_HAS_MTE`: MTE state is live. This currently fails restore.
- `A64_CPT_FLAG_HAS_SME`: SME state is live. This currently fails restore.

Checkpoint format:

```text
gcpt_base + 0x100000: struct a64_snapshot_header
  magic_number: A64_CPT_SNAPSHOT_MAGIC, bytes "A64SNAP\0"
  version: A64_CPT_SNAPSHOT_VERSION
  header_size: sizeof(struct a64_snapshot_header), currently 256
  total_size: byte size of the whole register stream
  feature_flags/current_el/pc/pstate
  offsets, relative to the snapshot header address, for:
    int_regs, sp_regs, elr_spsr, sysregs, fpsimd, SVE Z/P/FFR, PAuth
```

The stream contains raw fixed-size register blocks, without per-block magic or
done words. A zero offset means absent. Mandatory blocks are integer registers,
SP registers, ELR/SPSR registers, and `struct a64_cpt_sysreg_state`. FPSIMD,
SVE, and PAuth blocks are present only when their feature flag is set.
`struct a64_cpt_sysreg_state` is a fixed-order raw ABI. The EL2 part includes
`TTBR0_EL2` and `TTBR1_EL2` in that order, matching the public header.

SVE stream metadata lives only in `struct a64_snapshot_header`:

```text
sve_vl_bytes: active SVE vector length at the checkpoint
sve_max_vl_bytes: optional recorded CPU maximum, or 0 if unknown
sve_zcr_el[4]: ZCR_EL1-EL3 in indexes 1-3
sve_zregs_offset: 32 * sve_vl_bytes bytes
sve_pregs_offset: 16 * (sve_vl_bytes / 8) bytes
sve_ffr_offset: sve_vl_bytes / 8 bytes
```

The restorer restores SVE only when the top-level SVE feature flag is set and
the restore CPU supports SVE. CPU support without the live flag does not cause
SVE restore. PAuth uses `struct a64_cpt_pauth_regs`, containing
APIA/APIB/APDA/APDB/APGA key low/high pairs, and is restored only when
`A64_CPT_FLAG_HAS_PAUTH` is set and the restore CPU reports PAuth support.

Checkpoint format:

- public header: `include/a64_checkpoint_format.h`
- no protobuf/nanopb dependency is required by the current AArch64 format
- the layout is a single streaming snapshot header plus compact raw register
  blocks

Default minivirt address layout:

```text
gcpt_base + 0x000000: restorer code/data window
gcpt_base + 0x100000: streaming checkpoint snapshot
gcpt_base + 0x200000: embedded payload
```

For the current platform `gcpt_base` is `0x40000000`, so the checkpoint metadata
base is `0x40100000`. The boot wrapper checks `A64_CPT_SNAPSHOT_MAGIC` there
before entering the C restorer. Without that magic, it branches directly to the
embedded payload. If snapshot restore fails after the magic is accepted, the
wrapper halts instead of booting the payload.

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
