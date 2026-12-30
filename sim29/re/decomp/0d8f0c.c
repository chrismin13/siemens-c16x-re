// tq_cyl_cut_eff @ 0d8f0c  (60 bytes)

/* segment (task 0x0A): counts active injector bits in 0xF54A&0xF, <<13 -> v_tq_cyl_cut_act_eff
   (0xD386; 4 cyl=0x8000) (S75 0d3c70) */

void tq_cyl_cut_eff(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = 0;
  uVar2 = 1;
  do {
    if ((DAT_00f54a & uVar2) != 0) {
      bVar1 = bVar1 + 1;
    }
    uVar2 = uVar2 * 2;
  } while (uVar2 < 9);
  v_tq_cyl_cut_act_eff = (ushort)bVar1 << 0xd;
  return;
}


/* ---- disassembly ----
0d8f0c  mov [-r0],r6
0d8f0e  movb RL6,#0x0
0d8f10  movb RL4,0x2267
0d8f14  cmpb RL4,#0x0
0d8f16  jmpr cc_EQ,0x0d8f24
0d8f18  movbz r13,0xf54a
0d8f1c  movbz r4,0xf54a
0d8f20  or r13,r4
0d8f22  jmpr cc_UC,0x0d8f28
0d8f24  LAB_0d8f24: movbz r13,0xf54a
0d8f28  LAB_0d8f28: mov r12,#0x1
0d8f2a  LAB_0d8f2a: mov r4,r13
0d8f2c  and r4,r12
0d8f2e  cmp r4,#0x0
0d8f30  jmpr cc_EQ,0x0d8f34
0d8f32  addb RL6,#0x1
0d8f34  LAB_0d8f34: shl r12,#0x1
0d8f36  cmp r12,#0x8
0d8f3a  jmpr cc_ULE,0x0d8f2a
0d8f3c  movbz r4,RL6
0d8f3e  shl r4,#0xd
0d8f40  mov 0xd386,r4
0d8f44  mov r6,[r0+]
0d8f46  rets
*/
