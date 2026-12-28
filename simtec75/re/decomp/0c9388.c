// obd_fuel_sys2_mon_done @ 0c9388  (62 bytes)

/* called by 0c9eb0: marks fuel-system fault 0x75 (table 0x91FA2[5]) test-ran bit 0x20 in 0xE24C and
   v_flt_id_state, clears v_flt_not_complete if 0xFDAC.5 clear */

void obd_fuel_sys2_mon_done(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = DAT_091fa7;
  DAT_00e24c = DAT_00e24c | 0x20;
  uVar1 = (ushort)DAT_091fa7 * 2 + 0xe24e;
  *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x20
  ;
  if ((DAT_00fdac & 0x20) == 0) {
    uVar1 = (ushort)(bVar2 >> 4) * 2 + 0xe1d0;
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & ~(1 << (bVar2 & 0xf));
  }
  return;
}


/* ---- disassembly ----
0c9388  movb RL1,#0x20
0c938c  orb 0xe24c,RL1
0c9390  movb RL1,0x9fa7
0c9394  mov r12,#0xe24e
0c9398  movbz r13,RL1
0c939a  shl r13,#0x1
0c939c  add r12,r13
0c939e  movb RL2,[r12]
0c93a0  bset r2.0x5
0c93a2  movb [r12],RL2
0c93a4  jb 0xfdac.0x5,0x0c93c4
0c93a8  mov r12,#0xe1d0
0c93ac  movbz r2,RL1
0c93ae  shr r2,#0x4
0c93b0  shl r2,#0x1
0c93b2  add r12,r2
0c93b4  mov r13,[r12]
0c93b6  and r1,#0xf
0c93ba  mov r14,#0x1
0c93bc  shl r14,r1
0c93be  cpl r14
0c93c0  and r13,r14
0c93c2  mov [r12],r13
0c93c4  LAB_0c93c4: rets
*/
