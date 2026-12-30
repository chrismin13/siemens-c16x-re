// ign_isr_cc8_dwell_queue @ 0edf8a  (28 bytes)

/* vec 0x18 CC8IC (bank 0xFBFA): 2-entry sorted T1 max-dwell/spark-abort queue (0xF8A0/0xF8A4, tbl
   0x90C2A); forces overdue coil P2.12/13 low */

void ign_isr_cc8_dwell_queue(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x9000;
  uVar1 = CCM2;
  CCM2 = uVar1 | 0xf;
                    /* WARNING: Could not emulate address calculation at 0x0edf9c */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(*(short *)(v_ign_queue_head - 0x75c) + 0x4c2a) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0edf8a  bfldh 0xff10,#0xf0,#0x90
0edf8e  scxt 0xfe10,#0xfbfa
0edf92  nop
0edf94  bfldl 0xff56,#0x0,#0xf
0edf98  movbz r0,0xf540
0edf9c  mov r0,[r0+#0xf8a4]
0edfa0  mov r0,[r0+#0x4c2a]
0edfa4  jmpi cc_UC,[r0]
*/
