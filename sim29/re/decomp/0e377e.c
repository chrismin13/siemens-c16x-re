// can2_hw_tx_ind @ 0e377e  (86 bytes)

/* CAN2 TX complete handler: pops pending TX bit via 0e375a, notifies can2_drv_api 0e32ee with code
   0x10, clears pending flag bit 0 when empty */

ushort can2_hw_tx_ind(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  DAT_00e504 = 0x10;
  bVar2 = can2_msgobj_int_ack(param_1 + 4);
  DAT_00e506 = (&DAT_00e51a)[bVar2];
  DAT_00e508 = 3;
  can2_drv_api(0xe504);
  uVar3 = CC11IC;
  CC11IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
  if (uVar3 == 0) {
    uVar3 = param_1 + 2;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0xfe;
  }
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  return uVar3 & 0xff00;
}


/* ---- disassembly ----
0e377e  mov [-r0],r9
0e3780  mov [-r0],r6
0e3782  mov r9,r12
0e3784  movb RL4,#0x10
0e3788  movb 0xe504,RL4
0e378c  mov r12,r9
0e378e  add r12,#0x4
0e3790  calls 0x0e375a
0e3794  movb RL6,RL4
0e3796  movbz r4,RL6
0e3798  shl r4,#0x1
0e379a  mov r5,[r4+#0xe51a]
0e379e  mov 0xe506,r5
0e37a2  movb RL4,#0x3
0e37a4  movb 0xe508,RL4
0e37a8  mov r12,#0xe504
0e37ac  calls 0x0e32ee
0e37b0  extr #0x1
0e37b2  bclr 0xff8e.0x6
0e37b4  mov r4,[r9+#0x4]
0e37b8  cmp r4,#0x0
0e37ba  jmpr cc_NE,0x0e37c8
0e37bc  mov r4,r9
0e37be  add r4,#0x2
0e37c0  movb RL5,[r4]
0e37c2  andb RL5,#0xfe
0e37c6  movb [r4],RL5
0e37c8  LAB_0e37c8: extr #0x1
0e37ca  bset 0xff8e.0x6
0e37cc  movb RL4,#0x0
0e37ce  mov r6,[r0+]
0e37d0  mov r9,[r0+]
0e37d2  rets
*/
