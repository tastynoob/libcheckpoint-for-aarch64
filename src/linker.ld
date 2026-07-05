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

  .data : {
    *(.data*)
  }

  . = ALIGN(16);
  .bss (NOLOAD) : {
    __bss_start = .;
    *(.bss.stack)
    *(.bss*)
    *(COMMON)
    __bss_end = .;
  }

  . = ALIGN(4096);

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
