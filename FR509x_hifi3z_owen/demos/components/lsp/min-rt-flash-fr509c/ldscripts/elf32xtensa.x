/* This linker script generated from xt-genldscripts.tpp for LSP min-rt-local */
/* Linker Script for default link */
MEMORY
{
  flash_seg :                           org = 0x68000000, len = 0x80000
  dram0_0_seg :                       	org = 0x78200000, len = 0xFC00
  iram0_1_seg :                       	org = 0x78400400, len = 0x178
  iram0_2_seg :                       	org = 0x78400578, len = 0x4
  iram0_3_seg :                       	org = 0x7840057C, len = 0x1C
  iram0_4_seg :                       	org = 0x78400598, len = 0x4
  iram0_5_seg :                       	org = 0x7840059C, len = 0x1C
  iram0_6_seg :                       	org = 0x784005B8, len = 0x4
  iram0_7_seg :                       	org = 0x784005BC, len = 0x1C
  iram0_8_seg :                       	org = 0x784005D8, len = 0x4
  iram0_9_seg :                       	org = 0x784005DC, len = 0x1C
  iram0_10_seg :                      	org = 0x784005F8, len = 0x4
  iram0_11_seg :                      	org = 0x784005FC, len = 0x1C
  iram0_12_seg :                      	org = 0x78400618, len = 0x4
  iram0_13_seg :                      	org = 0x7840061C, len = 0x1C
  iram0_14_seg :                      	org = 0x78400638, len = 0x4
  iram0_15_seg :                      	org = 0x7840063C, len = 0x1C
  iram0_16_seg :                      	org = 0x78400658, len = 0x8
  iram0_17_seg :                      	org = 0x78400660, len = 0x2E0
  iram0_18_seg :                      	org = 0x78400940, len = 0xF6C0
}

PHDRS
{
  flash_phdr PT_LOAD;
  dram0_0_phdr PT_LOAD;
  dram0_0_bss_phdr PT_LOAD;
  iram0_1_phdr PT_LOAD;
  iram0_2_phdr PT_LOAD;
  iram0_3_phdr PT_LOAD;
  iram0_4_phdr PT_LOAD;
  iram0_5_phdr PT_LOAD;
  iram0_6_phdr PT_LOAD;
  iram0_7_phdr PT_LOAD;
  iram0_8_phdr PT_LOAD;
  iram0_9_phdr PT_LOAD;
  iram0_10_phdr PT_LOAD;
  iram0_11_phdr PT_LOAD;
  iram0_12_phdr PT_LOAD;
  iram0_13_phdr PT_LOAD;
  iram0_14_phdr PT_LOAD;
  iram0_15_phdr PT_LOAD;
  iram0_16_phdr PT_LOAD;
  iram0_17_phdr PT_LOAD;
  iram0_18_phdr PT_LOAD;
}

/*  Default entry point:  */
ENTRY(_ResetVector)

/*  Memory boundary addresses:  */
_memmap_mem_sram0_start = 0x68000000;
_memmap_mem_sram0_end   = 0x68080000;

/*  Memory segment boundary addresses:  */
_memmap_seg_dram0_0_start = 0x78000000;
_memmap_seg_dram0_0_max   = 0x78200000;
_memmap_seg_iram0_1_start = 0x78400400;
_memmap_seg_iram0_1_max   = 0x78400578;
_memmap_seg_iram0_2_start = 0x78400578;
_memmap_seg_iram0_2_max   = 0x7840057c;
_memmap_seg_iram0_3_start = 0x7840057c;
_memmap_seg_iram0_3_max   = 0x78400598;
_memmap_seg_iram0_4_start = 0x78400598;
_memmap_seg_iram0_4_max   = 0x7840059c;
_memmap_seg_iram0_5_start = 0x7840059c;
_memmap_seg_iram0_5_max   = 0x784005b8;
_memmap_seg_iram0_6_start = 0x784005b8;
_memmap_seg_iram0_6_max   = 0x784005bc;
_memmap_seg_iram0_7_start = 0x784005bc;
_memmap_seg_iram0_7_max   = 0x784005d8;
_memmap_seg_iram0_8_start = 0x784005d8;
_memmap_seg_iram0_8_max   = 0x784005dc;
_memmap_seg_iram0_9_start = 0x784005dc;
_memmap_seg_iram0_9_max   = 0x784005f8;
_memmap_seg_iram0_10_start = 0x784005f8;
_memmap_seg_iram0_10_max   = 0x784005fc;
_memmap_seg_iram0_11_start = 0x784005fc;
_memmap_seg_iram0_11_max   = 0x78400618;
_memmap_seg_iram0_12_start = 0x78400618;
_memmap_seg_iram0_12_max   = 0x7840061c;
_memmap_seg_iram0_13_start = 0x7840061c;
_memmap_seg_iram0_13_max   = 0x78400638;
_memmap_seg_iram0_14_start = 0x78400638;
_memmap_seg_iram0_14_max   = 0x7840063c;
_memmap_seg_iram0_15_start = 0x7840063c;
_memmap_seg_iram0_15_max   = 0x78400658;
_memmap_seg_iram0_16_start = 0x78400658;
_memmap_seg_iram0_16_max   = 0x78400660;
_memmap_seg_iram0_17_start = 0x78400660;
_memmap_seg_iram0_17_max   = 0x78400940;
_memmap_seg_iram0_18_start = 0x78400940;
_memmap_seg_iram0_18_max   = 0x78420000;

PROVIDE(_memmap_reset_vector = 0x78400660);
PROVIDE(_memmap_vecbase_reset = 0x78400400);
/* Various memory-map dependent cache attribute settings: */
_memmap_cacheattr_wb_base = 0x00044442;
_memmap_cacheattr_wt_base = 0x00011112;
_memmap_cacheattr_bp_base = 0x00022222;
_memmap_cacheattr_unused_mask = 0xFFF00000;
_memmap_cacheattr_wb_trapnull = 0x22222222;
_memmap_cacheattr_wba_trapnull = 0x22244442;
_memmap_cacheattr_wbna_trapnull = 0x22255552;
_memmap_cacheattr_wt_trapnull = 0x22211112;
_memmap_cacheattr_bp_trapnull = 0x22222222;
_memmap_cacheattr_wb_strict = 0xFFF44442;
_memmap_cacheattr_wt_strict = 0xFFF11112;
_memmap_cacheattr_bp_strict = 0xFFF22222;
_memmap_cacheattr_wb_allvalid = 0x22244442;
_memmap_cacheattr_wt_allvalid = 0x22211112;
_memmap_cacheattr_bp_allvalid = 0x22222222;
_memmap_region_map = 0x0000001F;
PROVIDE(_memmap_cacheattr_reset = _memmap_cacheattr_wb_trapnull);

SECTIONS
{ 
  .text : ALIGN(4)
  {
    _stext = .;
    _text_start = ABSOLUTE(.);
	/* reserve 256 bytes for image information */
	. = . + 0x100;
    *(.entry.text)
    *(.init.literal)
    KEEP(*(.init))
    *(.literal.sort.* SORT(.text.sort.*))
    KEEP (*(.literal.keepsort.* SORT(.text.keepsort.*) .literal.keep.* .text.keep.* .literal.*personality* .text.*personality*))
    *(EXCLUDE_FILE (*FreeRTOS/*.o *libHiFi3z_VFPU_Library.a:*.o *libhal.a:*.o *crt1-boards.o *celt_decoder.o *celt_encoder.o *bands.o) .literal.* 
      EXCLUDE_FILE (*FreeRTOS/*.o *libHiFi3z_VFPU_Library.a:*.o *libhal.a:*.o *crt1-boards.o *celt_decoder.o *celt_encoder.o *bands.o) .text.* 
      EXCLUDE_FILE (*FreeRTOS/*.o *libHiFi3z_VFPU_Library.a:*.o *libhal.a:*.o *crt1-boards.o *celt_decoder.o *celt_encoder.o *bands.o) .literal 
      EXCLUDE_FILE (*FreeRTOS/*.o *libHiFi3z_VFPU_Library.a:*.o *libhal.a:*.o *crt1-boards.o *celt_decoder.o *celt_encoder.o *bands.o) .text)
    *(.stub .gnu.warning .gnu.linkonce.literal.* .gnu.linkonce.t.*.literal .gnu.linkonce.t.*)
    *(.fini.literal)
    KEEP(*(.fini))
    *(.gnu.version)
    . = ALIGN (4);
    _text_end = ABSOLUTE(.);
    _etext = .;
  } >flash_seg :flash_phdr
  
  .clib.text : ALIGN(4)
  {
    _clib_text_start = ABSOLUTE(.);
    *(.clib.literal .clib.text)
    . = ALIGN (4);
    _clib_text_end = ABSOLUTE(.);
  } >flash_seg :flash_phdr

  .rtos.text : ALIGN(4)
  {
    _rtos_text_start = ABSOLUTE(.);
    *(.rtos.literal .rtos.text)
    . = ALIGN (4);
    _rtos_text_end = ABSOLUTE(.);
  } >flash_seg :flash_phdr

  .note.gnu.build-id : ALIGN(4)
  {
    _note_gnu_build-id_start = ABSOLUTE(.);
    *(.note.gnu.build-id)
    . = ALIGN (4);
    _note_gnu_build-id_end = ABSOLUTE(.);
    _memmap_seg_iram0_18_end = ALIGN(0x8);
  } >flash_seg :flash_phdr

  .clib.rodata : ALIGN(4)
  {
    _clib_rodata_start = ABSOLUTE(.);
    *(.clib.rodata)
    . = ALIGN (4);
    _clib_rodata_end = ABSOLUTE(.);
  } >flash_seg :flash_phdr

  .rtos.rodata : ALIGN(4)
  {
    _rtos_rodata_start = ABSOLUTE(.);
    *(.rtos.rodata)
    . = ALIGN (4);
    _rtos_rodata_end = ABSOLUTE(.);
  } >flash_seg :flash_phdr

  .rodata : ALIGN(4)
  {
    _rodata_start = ABSOLUTE(.);
	
    *(EXCLUDE_FILE (*FreeRTOS/*.o *libhal.a:*.o) .rodata.*)
    *(EXCLUDE_FILE (*FreeRTOS/*.o *libhal.a:*.o) .rodata)
    *(SORT(.rodata.sort.*))
    KEEP (*(SORT(.rodata.keepsort.*) .rodata.keep.*))
    *(.gnu.linkonce.r.*)
    *(.rodata1)
    __XT_EXCEPTION_TABLE__ = ABSOLUTE(.);
    KEEP (*(.xt_except_table))
    KEEP (*(.gcc_except_table))
    *(.gnu.linkonce.e.*)
    *(.gnu.version_r)
    PROVIDE (__eh_frame_start = .);
    KEEP (*(.eh_frame))
    PROVIDE (__eh_frame_end = .);
    /*  C++ constructor and destructor tables, properly ordered:  */
    KEEP (*crtbegin.o(.ctors))
    KEEP (*(EXCLUDE_FILE (*crtend.o) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
    KEEP (*crtbegin.o(.dtors))
    KEEP (*(EXCLUDE_FILE (*crtend.o) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
    /*  C++ exception handlers table:  */
    __XT_EXCEPTION_DESCS__ = ABSOLUTE(.);
    *(.xt_except_desc)
    *(.gnu.linkonce.h.*)
    __XT_EXCEPTION_DESCS_END__ = ABSOLUTE(.);
    *(.xt_except_desc_end)
    *(.dynamic)
    *(.gnu.version_d)
    . = ALIGN(4);		/* this table MUST be 4-byte aligned */
    _bss_table_start = ABSOLUTE(.);
    LONG(_bss_start)
    LONG(_bss_end)
    _bss_table_end = ABSOLUTE(.);
    . = ALIGN (4);
    _rom_store_table = ABSOLUTE(.);
    LONG(_clib_data_start)
    LONG(_clib_data_end)
    LONG(LOADADDR(.clib.data))
    LONG(_clib_percpu_data_start)
    LONG(_clib_percpu_data_end)
    LONG(LOADADDR(.clib.percpu.data))
    LONG(_rtos_percpu_data_start)
    LONG(_rtos_percpu_data_end)
    LONG(LOADADDR(.rtos.percpu.data))
    LONG(_rtos_data_start)
    LONG(_rtos_data_end)
    LONG(LOADADDR(.rtos.data))
    LONG(_data_start)
    LONG(_data_end)
    LONG(LOADADDR(.data))
    LONG(0)
    LONG(0)
    LONG(0)
    . = ALIGN (4);
    _rodata_end = ABSOLUTE(.);
  } >flash_seg :flash_phdr
  
  .clib.data : AT(LOADADDR(.rodata) + (_rodata_end - _rodata_start)) ALIGN(4)
  {
    _clib_data_start = ABSOLUTE(.);
    *(.clib.data)
    . = ALIGN (4);
    _clib_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .clib.percpu.data : AT(LOADADDR(.clib.data) + (_clib_data_end - _clib_data_start)) ALIGN(4)
  {
    _clib_percpu_data_start = ABSOLUTE(.);
    *(.clib.percpu.data)
    . = ALIGN (4);
    _clib_percpu_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .rtos.percpu.data : AT(LOADADDR(.clib.percpu.data) + (_clib_percpu_data_end - _clib_percpu_data_start)) ALIGN(4)
  {
    _rtos_percpu_data_start = ABSOLUTE(.);
    *(.rtos.percpu.data)
    . = ALIGN (4);
    _rtos_percpu_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .rtos.data : AT(LOADADDR(.rtos.percpu.data) + (_rtos_percpu_data_end - _rtos_percpu_data_start)) ALIGN(4)
  {
    _rtos_data_start = ABSOLUTE(.);
    *(.rtos.data)
    . = ALIGN (4);
    _rtos_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .data : AT(LOADADDR(.rtos.data) + (_rtos_data_end - _rtos_data_start)) ALIGN(4)
  {
    _data_start = ABSOLUTE(.);
    *FreeRTOS/*.o(.rodata.*)
    *FreeRTOS/*.o(.rodata)
    *libhal.a:*.o(.rodata.*)
    *libhal.a:*.o(.rodata)
    *(.data)
    *(SORT(.data.sort.*))
    KEEP (*(SORT(.data.keepsort.*) .data.keep.*))
    *(.data.*)
    *(.gnu.linkonce.d.*)
    KEEP(*(.gnu.linkonce.d.*personality*))
    *(.data1)
    *(.sdata)
    *(.sdata.*)
    *(.gnu.linkonce.s.*)
    *(.sdata2)
    *(.sdata2.*)
    *(.gnu.linkonce.s2.*)
    KEEP(*(.jcr))
    *(__llvm_prf_cnts)
    *(__llvm_prf_data)
    *(__llvm_prf_vnds)
    . = ALIGN (4);
    _data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .bss (NOLOAD) : ALIGN(8)
  {
    . = ALIGN (8);
    _bss_start = ABSOLUTE(.);
    *(.dynsbss)
    *(.sbss)
    *(.sbss.*)
    *(.gnu.linkonce.sb.*)
    *(.scommon)
    *(.sbss2)
    *(.sbss2.*)
    *(.gnu.linkonce.sb2.*)
    *(.dynbss)
    *(.bss)
    *(SORT(.bss.sort.*))
    KEEP (*(SORT(.bss.keepsort.*) .bss.keep.*))
    *(.bss.*)
    *(.gnu.linkonce.b.*)
    *(COMMON)
    *(.clib.bss)
    *(.clib.percpu.bss)
    *(.rtos.percpu.bss)
    *(.rtos.bss)
    *(.dram0.bss)
    . = ALIGN (8);
    _bss_end = ABSOLUTE(.);
    _end = ALIGN(0x8);
    PROVIDE(end = ALIGN(0x8));
    _stack_sentry = ALIGN(0x8);
    _memmap_seg_dram0_0_end = ALIGN(0x8);
  } >dram0_0_seg :dram0_0_phdr

  .WindowVectors.text : AT(LOADADDR(.data) + (_data_end - _data_start)) ALIGN(4)
  {
    _WindowVectors_text_start = ABSOLUTE(.);
    KEEP (*(.WindowVectors.text))
    . = ALIGN (4);
    _WindowVectors_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_1_end = ALIGN(0x8);
  } >iram0_1_seg :iram0_1_phdr

  .Level2InterruptVector.literal : AT(LOADADDR(.WindowVectors.text) + LENGTH(iram0_1_seg)) ALIGN(4)
  {
    _Level2InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level2InterruptVector.literal)
    . = ALIGN (4);
    _Level2InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_2_end = ALIGN(0x8);
  } >iram0_2_seg :iram0_2_phdr


  .Level2InterruptVector.text : AT(LOADADDR(.Level2InterruptVector.literal) + LENGTH(iram0_2_seg)) ALIGN(4)
  {
    _Level2InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level2InterruptVector.text))
    . = ALIGN (4);
    _Level2InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_3_end = ALIGN(0x8);
  } >iram0_3_seg :iram0_3_phdr

  .Level3InterruptVector.literal : AT(LOADADDR(.Level2InterruptVector.text) + LENGTH(iram0_3_seg)) ALIGN(4)
  {
    _Level3InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level3InterruptVector.literal)
    . = ALIGN (4);
    _Level3InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_4_end = ALIGN(0x8);
  } >iram0_4_seg :iram0_4_phdr

  .Level3InterruptVector.text : AT(LOADADDR(.Level3InterruptVector.literal) + LENGTH(iram0_4_seg)) ALIGN(4)
  {
    _Level3InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level3InterruptVector.text))
    . = ALIGN (4);
    _Level3InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_5_end = ALIGN(0x8);
  } >iram0_5_seg :iram0_5_phdr

  .DebugExceptionVector.literal : AT(LOADADDR(.Level3InterruptVector.text) + LENGTH(iram0_5_seg)) ALIGN(4)
  {
    _DebugExceptionVector_literal_start = ABSOLUTE(.);
    *(.DebugExceptionVector.literal)
    . = ALIGN (4);
    _DebugExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_6_end = ALIGN(0x8);
  } >iram0_6_seg :iram0_6_phdr

  .DebugExceptionVector.text : AT(LOADADDR(.DebugExceptionVector.literal) + LENGTH(iram0_6_seg)) ALIGN(4)
  {
    _DebugExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DebugExceptionVector.text))
    . = ALIGN (4);
    _DebugExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_7_end = ALIGN(0x8);
  } >iram0_7_seg :iram0_7_phdr

  .NMIExceptionVector.literal : AT(LOADADDR(.DebugExceptionVector.text) + LENGTH(iram0_7_seg)) ALIGN(4)
  {
    _NMIExceptionVector_literal_start = ABSOLUTE(.);
    *(.NMIExceptionVector.literal)
    . = ALIGN (4);
    _NMIExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_8_end = ALIGN(0x8);
  } >iram0_8_seg :iram0_8_phdr

  .NMIExceptionVector.text : AT(LOADADDR(.NMIExceptionVector.literal) + LENGTH(iram0_8_seg)) ALIGN(4)
  {
    _NMIExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.NMIExceptionVector.text))
    . = ALIGN (4);
    _NMIExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_9_end = ALIGN(0x8);
  } >iram0_9_seg :iram0_9_phdr

  .KernelExceptionVector.literal : AT(LOADADDR(.NMIExceptionVector.text) + LENGTH(iram0_9_seg)) ALIGN(4)
  {
    _KernelExceptionVector_literal_start = ABSOLUTE(.);
    *(.KernelExceptionVector.literal)
    . = ALIGN (4);
    _KernelExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_10_end = ALIGN(0x8);
  } >iram0_10_seg :iram0_10_phdr

  .KernelExceptionVector.text : AT(LOADADDR(.KernelExceptionVector.literal) + LENGTH(iram0_10_seg)) ALIGN(4)
  {
    _KernelExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.KernelExceptionVector.text))
    . = ALIGN (4);
    _KernelExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_11_end = ALIGN(0x8);
  } >iram0_11_seg :iram0_11_phdr

  .UserExceptionVector.literal : AT(LOADADDR(.KernelExceptionVector.text) + LENGTH(iram0_11_seg)) ALIGN(4)
  {
    _UserExceptionVector_literal_start = ABSOLUTE(.);
    *(.UserExceptionVector.literal)
    . = ALIGN (4);
    _UserExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_12_end = ALIGN(0x8);
  } >iram0_12_seg :iram0_12_phdr

  .UserExceptionVector.text : AT(LOADADDR(.UserExceptionVector.literal) + LENGTH(iram0_12_seg)) ALIGN(4)
  {
    _UserExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.UserExceptionVector.text))
    . = ALIGN (4);
    _UserExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_13_end = ALIGN(0x8);
  } >iram0_13_seg :iram0_13_phdr

  .DoubleExceptionVector.literal : AT(LOADADDR(.UserExceptionVector.text) + LENGTH(iram0_13_seg)) ALIGN(4)
  {
    _DoubleExceptionVector_literal_start = ABSOLUTE(.);
    *(.DoubleExceptionVector.literal)
    . = ALIGN (4);
    _DoubleExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_14_end = ALIGN(0x8);
  } >iram0_14_seg :iram0_14_phdr

  .DoubleExceptionVector.text : AT(LOADADDR(.DoubleExceptionVector.literal) + LENGTH(iram0_14_seg)) ALIGN(4)
  {
    _DoubleExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DoubleExceptionVector.text))
    . = ALIGN (4);
    _DoubleExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_15_end = ALIGN(0x8);
  } >iram0_15_seg :iram0_15_phdr

  .ResetVector.literal : AT(LOADADDR(.DoubleExceptionVector.text) + LENGTH(iram0_15_seg)) ALIGN(4)
  {
    _ResetVector_literal_start = ABSOLUTE(.);
    *(.ResetVector.literal)
    . = ALIGN (4);
    _ResetVector_literal_end = ABSOLUTE(.);
    _memmap_seg_iram0_16_end = ALIGN(0x8);
  } >iram0_16_seg :iram0_16_phdr

  .ResetVector.text : AT(LOADADDR(.ResetVector.literal) + LENGTH(iram0_16_seg)) ALIGN(4)
  {
    _ResetVector_text_start = ABSOLUTE(.);
    KEEP (*(.ResetVector.text))
    . = ALIGN (4);
    _ResetVector_text_end = ABSOLUTE(.);
  } >iram0_17_seg :iram0_17_phdr

  .ResetHandler.text : AT(LOADADDR(.ResetVector.text) + (_ResetVector_text_end - _ResetVector_text_start)) ALIGN(4)
  {
    _ResetHandler_text_start = ABSOLUTE(.);
    *(.ResetHandler.literal .ResetHandler.text)
    . = ALIGN (4);
    _ResetHandler_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_17_end = ALIGN(0x8);
  } >iram0_17_seg :iram0_17_phdr
  
  .IramCode.text : AT(LOADADDR(.ResetVector.text) + LENGTH(iram0_17_seg)) ALIGN(4)
  {
    _IramCode_text_start = ABSOLUTE(.);
    *FreeRTOS/*.o(.literal.* .literal .text.* .text)
	*libHiFi3z_VFPU_Library.a:*.o(.literal.* .literal .text.* .text)
	*libhal.a:*.o(.literal.* .literal .text.* .text)
	*crt1-boards.o(.literal.* .literal .text.* .text)
    *celt_decoder.o(.literal.* .literal .text.* .text)
    *celt_encoder.o(.literal.* .literal .text.* .text)
    *bands.o(.literal.* .literal .text.* .text)
    *(ram_code.literal ram_code)
    . = ALIGN (4);
    _IramCode_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_18_end = ALIGN(0x8);
  } >iram0_18_seg :iram0_18_phdr

  PROVIDE(__stack = 0x78210000);
  _heap_sentry = 0x78210000;

  __llvm_prf_names : ALIGN(4)
  {
    __llvm_prf_names_start = ABSOLUTE(.);
    *(__llvm_prf_names)
    . = ALIGN (4);
    __llvm_prf_names_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .debug  0 :  { *(.debug) }
  .line  0 :  { *(.line) }
  .debug_srcinfo  0 :  { *(.debug_srcinfo) }
  .debug_sfnames  0 :  { *(.debug_sfnames) }
  .debug_aranges  0 :  { *(.debug_aranges) }
  .debug_ranges   0 :  { *(.debug_ranges) }
  .debug_pubnames  0 :  { *(.debug_pubnames) }
  .debug_info  0 :  { *(.debug_info) }
  .debug_abbrev  0 :  { *(.debug_abbrev) }
  .debug_line  0 :  { *(.debug_line) }
  .debug_frame  0 :  { *(.debug_frame) }
  .debug_str  0 :  { *(.debug_str) }
  .debug_loc  0 :  { *(.debug_loc) }
  .debug_macinfo  0 :  { *(.debug_macinfo) }
  .debug_weaknames  0 :  { *(.debug_weaknames) }
  .debug_funcnames  0 :  { *(.debug_funcnames) }
  .debug_typenames  0 :  { *(.debug_typenames) }
  .debug_varnames  0 :  { *(.debug_varnames) }
  .xt.insn 0 :
  {
    KEEP (*(.xt.insn))
    KEEP (*(.gnu.linkonce.x.*))
  }
  .xt.prop 0 :
  {
    *(.xt.prop)
    *(.xt.prop.*)
    *(.gnu.linkonce.prop.*)
  }
  .xt.lit 0 :
  {
    *(.xt.lit)
    *(.xt.lit.*)
    *(.gnu.linkonce.p.*)
  }
  .xtensa.info 0 :
  {
    *(.xtensa.info)
  }
  .debug.xt.callgraph 0 :
  {
    KEEP (*(.debug.xt.callgraph .debug.xt.callgraph.* .gnu.linkonce.xt.callgraph.*))
  }
  .comment 0 :
  {
    KEEP(*(.comment))
  }
  .note.GNU-stack 0 :
  {
    *(.note.GNU-stack)
  }
}

