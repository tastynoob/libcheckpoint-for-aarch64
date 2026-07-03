ENTRY(_start)

SECTIONS
{
  . = LINK_ADDRESS;
  __gcpt_begin = .;

  .text : {
    *(.text.boot)
    *(.text*)
  }

  .rodata : {
    *(.rodata*)
  }

  . = PAYLOAD_POSITION;
  .payload : {
    __payload_start = .;
    KEEP(*(.payload))
    __payload_end = .;
  }

  __gcpt_end = .;

  /DISCARD/ : {
    *(.comment*)
    *(.note*)
    *(.eh_frame*)
  }
}
