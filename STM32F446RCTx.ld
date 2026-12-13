ENTRY(Reset_Handler)

MEMORY
{
  FLASH_VECTORS (rx) : ORIGIN = 0x08000000, LENGTH = 32K
  /* Flash sectors 2 and 3 (0x08008000 through 0x0800FFFF) emulate EEPROM. */
  FLASH_CODE (rx)    : ORIGIN = 0x08010000, LENGTH = 66K
  FLASH_VERSION (r)  : ORIGIN = 0x08020800, LENGTH = 12
  FLASH_DATA (rx)    : ORIGIN = 0x0802080C, LENGTH = 0x1F7F4
  RAM (xrw)          : ORIGIN = 0x20000000, LENGTH = 84K
  RAM_EEPROM (rw)    : ORIGIN = 0x20015000, LENGTH = 12K
  RAM_STACK (rw)     : ORIGIN = 0x20018000, LENGTH = 32K
}

_estack = ORIGIN(RAM_STACK) + LENGTH(RAM_STACK);

SECTIONS
{
  .isr_vector :
  {
    KEEP(*(.isr_vector))
    *(.text.Reset_Handler)
  } > FLASH_VECTORS

  .text :
  {
    *(.text .text.*)
    KEEP(*(.init))
    KEEP(*(.fini))
  } > FLASH_CODE

  .sw_version :
  {
    KEEP(*(.sw_version))
  } > FLASH_VERSION

  .rodata :
  {
    *(.rodata .rodata.*)
  } > FLASH_DATA

  .ARM.extab :
  {
    *(.ARM.extab* .gnu.linkonce.armextab.*)
  } > FLASH_DATA

  .ARM.exidx :
  {
    __exidx_start = .;
    *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    __exidx_end = .;
  } > FLASH_DATA

  .preinit_array :
  {
    PROVIDE_HIDDEN(__preinit_array_start = .);
    KEEP(*(.preinit_array*))
    PROVIDE_HIDDEN(__preinit_array_end = .);
  } > FLASH_DATA

  .init_array :
  {
    PROVIDE_HIDDEN(__init_array_start = .);
    KEEP(*(SORT(.init_array.*)))
    KEEP(*(.init_array))
    PROVIDE_HIDDEN(__init_array_end = .);
  } > FLASH_DATA

  .fini_array :
  {
    PROVIDE_HIDDEN(__fini_array_start = .);
    KEEP(*(SORT(.fini_array.*)))
    KEEP(*(.fini_array))
    PROVIDE_HIDDEN(__fini_array_end = .);
  } > FLASH_DATA

  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data .data.*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH_DATA
  _sidata = LOADADDR(.data);

  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss .bss.*)
    *(COMMON)
    . = ALIGN(4);
  } > RAM

  /* Keep the application RAM addresses and ordering for the system structures. */
  .system_structs 0x20012000 (NOLOAD) :
  {
    *(SORT_BY_NAME(.system_structs.*))
    . = ALIGN(4);
  } > RAM

  .ee_data (NOLOAD) :
  {
    *(ee_data)
    . = ALIGN(4);
    /* The startup clears RAM from _sbss through the EEPROM shadow. */
    _ebss = .;
  } > RAM_EEPROM

  PROVIDE(end = _ebss);
  PROVIDE(_end = _ebss);
}
