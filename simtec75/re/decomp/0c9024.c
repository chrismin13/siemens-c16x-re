// obd_not_complete_set_all @ 0c9024  (40 bytes)

/* sets all 119 bits (ids 0..0x76) in v_flt_not_complete bitmap 0xE1D0 (all OBD monitors incomplete)
    */

void obd_not_complete_set_all(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    uVar1 = (ushort)(bVar2 >> 4) * 2 + 0xe1d0;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 1 << (bVar2 & 0xf);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x77);
  return;
}


/* ---- disassembly ----
0c9024  movb RL1,#0x0
0c9026  LAB_0c9026: mov r12,#0xe1d0
0c902a  movbz r2,RL1
0c902c  shr r2,#0x4
0c902e  shl r2,#0x1
0c9030  add r12,r2
0c9032  mov r13,[r12]
0c9034  movb RL2,RL1
0c9036  and r2,#0xf
0c903a  mov r14,#0x1
0c903c  shl r14,r2
0c903e  or r13,r14
0c9040  mov [r12],r13
0c9042  addb RL1,#0x1
0c9044  cmpb RL1,#0x77
0c9048  jmpr cc_C,0x0c9026
0c904a  rets
*/
