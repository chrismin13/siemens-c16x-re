// obd_misf_slot_merge @ 0b12bc  (118 bytes)

/* When catalyst-damaging misfire 0x79 matures, deletes lower-severity pending misfire slots
   0x7A/0x7B if slot bit 10 set -> PSW.C (called by 0b076e) */

void obd_misf_slot_merge(short param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  
  sVar4 = 0;
  if (param_1 == 0x79) {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0927e0 & 0x3fff) + 0xf0000) & 0x80) != 0) &&
       (bVar3 = obd_slot_find_by_id(0x7a,0x79),
       (*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar3 * 10)) & 0x400) != 0)) {
      obd_slot_delete_compact(bVar3);
      sVar4 = 1;
    }
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0927ea & 0x3fff) + 0xf0000) & 0x80) != 0) &&
       (bVar3 = obd_slot_find_by_id(0x7b,0x79),
       (*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar3 * 10)) & 0x400) != 0)) {
      obd_slot_delete_compact(bVar3);
      sVar4 = 1;
    }
  }
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | sVar4 << 6;
  return;
}


/* ---- disassembly ----
0b12bc  mov [-r0],r12
0b12be  mov [-r0],r9
0b12c0  mov [-r0],r6
0b12c2  bclr r9.0x0
0b12c4  cmp r12,#0x79
0b12c8  jmpr cc_NE,0x0b1326
0b12ca  mov r4,0x67e0
0b12ce  mov r5,[r4]
0b12d0  jnb r5.0x7,0x0b12f8
0b12d4  mov r12,#0x7a
0b12d8  calls 0x0b04e2
0b12dc  movb RL6,RL4
0b12de  movbz r4,RL6
0b12e0  mov r5,r4
0b12e2  shl r5,#0x2
0b12e4  add r5,r4
0b12e6  shl r5,#0x1
0b12e8  mov r4,[r5+#0xc3ee]
0b12ec  jnb r4.0xa,0x0b12f8
0b12f0  movbz r12,RL6
0b12f2  calls 0x0b05a4
0b12f6  bset r9.0x0
0b12f8  LAB_0b12f8: mov r4,0x67ea
0b12fc  mov r5,[r4]
0b12fe  jnb r5.0x7,0x0b1326
0b1302  mov r12,#0x7b
0b1306  calls 0x0b04e2
0b130a  movb RL6,RL4
0b130c  movbz r4,RL6
0b130e  mov r5,r4
0b1310  shl r5,#0x2
0b1312  add r5,r4
0b1314  shl r5,#0x1
0b1316  mov r4,[r5+#0xc3ee]
0b131a  jnb r4.0xa,0x0b1326
0b131e  movbz r12,RL6
0b1320  calls 0x0b05a4
0b1324  bset r9.0x0
0b1326  LAB_0b1326: bmov 0xff10.0x6,r9.0x0
0b132a  mov r6,[r0+]
0b132c  mov r9,[r0+]
0b132e  add r0,#0x2
0b1330  rets
*/
