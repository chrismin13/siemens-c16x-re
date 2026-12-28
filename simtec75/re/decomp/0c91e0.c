// obd_drivecycle_reset @ 0c91e0  (48 bytes)

/* engine-stop/startup init (0d97a8/0dcd76): clears warmup flags 0xCAF1, 0xFD60.0/.5, timer 0xF654,
   and per-id run-this-cycle bits (0x30) in v_flt_id_state */

void obd_drivecycle_reset(void)

{
  ushort uVar1;
  byte bVar2;
  
  v_obd_warmup_flags = 0;
  v_obd_dc_flags = v_obd_dc_flags & 0xffde;
  DAT_00f654 = 0;
  bVar2 = 0;
  do {
    uVar1 = (ushort)bVar2 * 2 + 0xe24e;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xcf;
    *(undefined1 *)((uint3)((ushort)bVar2 * 2 + 0xe24f & 0x3fff) + 0x70000) = 0;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x77);
  return;
}


/* ---- disassembly ----
0c91e0  movb 0xcaf1,0xff1c
0c91e4  bclr 0xfd60.0x0
0c91e6  bclr 0xfd60.0x5
0c91e8  mov 0xf654,0xff1c
0c91ec  movb RL1,#0x0
0c91ee  LAB_0c91ee: mov r12,#0xe24e
0c91f2  movbz r13,RL1
0c91f4  shl r13,#0x1
0c91f6  add r12,r13
0c91f8  movb RL2,[r12]
0c91fa  andb RL2,#0xcf
0c91fe  movb [r12],RL2
0c9200  movb RL2,#0x0
0c9202  movb [r12+#0x1],RL2
0c9206  addb RL1,#0x1
0c9208  cmpb RL1,#0x77
0c920c  jmpr cc_C,0x0c91ee
0c920e  rets
*/
