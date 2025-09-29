/* This linker script generated from xt-genldscripts.tpp for LSP nort */
/* Linker Script for default link */
MEMORY
{
  irom_seg :			org = 0x60100000, len = 0x40F00
  drom_seg :			org = 0x60140F00, len = 0x1E000
  dram_seg :			org = 0x70000000, len = 0x20000
}

PHDRS
{
  irom_phdr PT_LOAD;
  drom_phdr PT_LOAD;
  dram_phdr PT_LOAD;
}

SECTIONS
{
  .text : ALIGN(4)
  {
    _stext = .;
    _text_start = ABSOLUTE(.);
    *(.literal .text .literal.* .text.*)
    . = ALIGN (4);
    _text_end = ABSOLUTE(.);
    _etext = .;
  } >irom_seg :irom_phdr
  
  .rodata : ALIGN(4)
  {
    _rodata_start = ABSOLUTE(.);
    *(.rodata)
    *(.rodata.*)
    . = ALIGN (4);
    _rodata_end = ABSOLUTE(.);
  } >drom_seg :drom_phdr

  .data : AT(LOADADDR(.rodata) + (_rodata_end - _rodata_start))
  {
    _data_start = ABSOLUTE(.);
    *(.data)
    *(.data.*)
    . = ALIGN (4);
    _data_end = ABSOLUTE(.);
  } >dram_seg :dram_phdr
}

