// obd_rom_fault_src_clear @ 0b79ce  (6 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Runs when fault 0x48 (P0601, control unit memory fault) is cleared: forgets which memory check
   had failed (0xE750 = 0). Called through the fault table (pointer at 0x910D2) */

void obd_rom_fault_src_clear(void)

{
  _v_rom_fault_src = 0;
  return;
}


/* ---- disassembly ----
0b79ce  mov 0xe750,0xff1c
0b79d2  rets
*/
