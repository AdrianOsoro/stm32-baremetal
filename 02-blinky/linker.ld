ENTRY(Reset_Handler)

MEMORY 
{
        FLASH   (rx): ORIGIN = 0x08000000, LENGTH = 512K
        SRAM    (rw): ORIGIN = 0x20000000, LENGTH = 128K
}

SECTIONS
{
        .isr_vector :
        {
            . = ALIGN(4);
            KEEP(*(.isr_vector))         /* --gc-sections will leave it */
 
        } > FLASH

        .text :
        {
                *(.text*)
                *(.rodata*)
                . = ALIGN(4);
                _etext = .;
        } > FLASH

        .data :
        {
            . = ALIGN(4);
            _sdata = .;                 /* vma starting range */
            *(.data*)
            . = ALIGN(4);
            _edata = .;                 /* vma ending range */
        } > SRAM AT > FLASH             /* vma AT > lma */

        _sidata = LOADADDR(.data);       /* get lma of .data */

        .bss : 
        {
            . = ALIGN(4);    
            _sbss = .;
            *(.bss*)
            *(COMMON)
            . = ALIGN(4);
            _ebss = .;
        } > SRAM

        _estack = ORIGIN(SRAM) + LENGTH(SRAM); /* 0x20000000 + 0x20000 = 0x20020000 */
    }
