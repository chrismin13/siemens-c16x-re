// obd_fuel_sys1_mon_done @ 0c93c6  (62 bytes)

/* called by 0c36f8: marks fuel-system fault 0x74 (table 0x91FA2[4]) test-ran bit 0x20 in 0xE246 and
   v_flt_id_state, clears v_flt_not_complete if 0xFDAC.4 clear */

void obd_fuel_sys1_mon_done(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = DAT_091fa6;
  DAT_00e246 = DAT_00e246 | 0x20;
  uVar1 = (ushort)DAT_091fa6 * 2 + 0xe24e;
  *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x20
  ;
  if ((DAT_00fdac & 0x10) == 0) {
    uVar1 = (ushort)(bVar2 >> 4) * 2 + 0xe1d0;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & ~(1 << (bVar2 & 0xf));
  }
  return;
}


/* ---- disassembly ----
0c93c6  movb RL1,#0x20
0c93ca  orb 0xe246,RL1
0c93ce  movb RL1,0x9fa6
0c93d2  mov r12,#0xe24e
0c93d6  movbz r13,RL1
0c93d8  shl r13,#0x1
0c93da  add r12,r13
0c93dc  movb RL2,[r12]
0c93de  bset r2.0x5
0c93e0  movb [r12],RL2
0c93e2  jb 0xfdac.0x4,0x0c9402
0c93e6  mov r12,#0xe1d0
0c93ea  movbz r2,RL1
0c93ec  shr r2,#0x4
0c93ee  shl r2,#0x1
0c93f0  add r12,r2
0c93f2  mov r13,[r12]
0c93f4  and r1,#0xf
0c93f8  mov r14,#0x1
0c93fa  shl r14,r1
0c93fc  cpl r14
0c93fe  and r13,r14
0c9400  mov [r12],r13
0c9402  LAB_0c9402: rets
*/
