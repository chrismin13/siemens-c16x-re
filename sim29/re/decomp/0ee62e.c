// io_isr_ssc_tx @ 0ee62e  (62 bytes)

/* vec 0x2D SSCTIC (bank 0xFC0C): priority-queued 8-ch SPI/SSC TX arbiter (0xFDBC.15..8 -> TX tbl
   0x90C2E, RX tbl 0x90C3E: knock, WDM, drv IC, aux, SPI7) */

void io_isr_ssc_tx(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  short extraout_r3;
  
  puVar5 = &stack0xfffe;
  uVar1 = DAT_00fd98;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = v_ssc_job_flags;
    uVar1 = uVar1 & 0xff00;
    if (uVar1 != 0) {
      uVar2 = DAT_00fd98;
      if ((uVar2 & 0x2000) == 0) {
        puVar4 = (undefined1 *)0x0;
        if (uVar1 != 0) {
          puVar4 = (undefined1 *)LZCOUNT(uVar1);
        }
        puVar5 = *(undefined1 **)((short)puVar4 * 2 + 0x4c2e);
        uVar1 = DAT_00fd98;
        DAT_00fd98 = uVar1 | 0x2000;
      }
      (*(code *)(ZEXT23(puVar5) | 0xe0000))();
      sVar3 = v_ssc_job_flags;
      if (-1 < sVar3 << extraout_r3) {
        uVar1 = DAT_00fd98;
        DAT_00fd98 = uVar1 & 0xdfff;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0ee62e  scxt 0xfe10,#0xfc0c
0ee632  nop
0ee634  jb 0xfd98.0xb,0x0ee668
0ee638  mov r2,0xfdbc
0ee63c  and r2,#0xff00
0ee640  jmpr cc_EQ,0x0ee668
0ee642  jb 0xfd98.0xd,0x0ee65c
0ee646  prior r0,r2
0ee648  mov r3,r0
0ee64a  shl r0,#0x1
0ee64c  mov r1,#0x4c3e
0ee650  add r1,r0
0ee652  mov r1,[r1]
0ee654  add r0,#0x4c2e
0ee658  mov r0,[r0]
0ee65a  bset 0xfd98.0xd
0ee65c  LAB_0ee65c: calli cc_UC,[r0]
0ee65e  mov r2,0xfdbc
0ee662  shl r2,r3
0ee664  jmpr cc_N,0x0ee668
0ee666  bclr 0xfd98.0xd
0ee668  LAB_0ee668: pop 0xfe10
0ee66a  reti
*/
