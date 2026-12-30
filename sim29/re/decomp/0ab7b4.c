// io_odrv_evt1_en @ 0ab7b4  (4 bytes)

/* Boot init: enables OS event bit 1 (0xFD02.1) for output-driver retry ISR 0de17a */

void io_odrv_evt1_en(void)

{
  ushort uVar1;
  
  uVar1 = v_sched_evt_en;
  v_sched_evt_en = uVar1 | 2;
  return;
}


/* ---- disassembly ----
0ab7b4  bset 0xfd02.0x1
0ab7b6  rets
*/
