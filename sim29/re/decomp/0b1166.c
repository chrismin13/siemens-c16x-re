// obd_fault_is_mil_active @ 0b1166  (74 bytes)

/* Checks if fault ID has stored bit 7 and slot confirmed/MIL bit 7 set -> returns result in PSW.C
   [unused] */

ushort obd_fault_is_mil_active(byte param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = *(ushort *)((uint3)((ushort)param_1 * 10) + 0x9231c);
  if ((*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x80) == 0) {
    uVar4 = 0;
  }
  else {
    uVar3 = obd_slot_find_by_id(param_1);
    uVar3 = *(ushort *)((int3)&DAT_00c3ee + (uint3)((uVar3 & 0xff) * 10)) >> 7 & 1;
    uVar1 = PSW;
    uVar4 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar4 = PSW;
    uVar4 = (uVar4 & 0x40) >> 6;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | uVar4 << 6;
  return uVar3;
}


/* ---- disassembly ----
0b1166  mov [-r0],r9
0b1168  mov [-r0],r6
0b116a  mov r6,r12
0b116c  movbz r4,RL6
0b116e  mov r5,r4
0b1170  shl r5,#0x2
0b1172  add r5,r4
0b1174  shl r5,#0x1
0b1176  mov r4,[r5+#0x631c]
0b117a  mov r5,[r4]
0b117c  jnb r5.0x7,0x0b11a4
0b1180  movbz r12,RL6
0b1182  calls 0x0b04e2
0b1186  movbz r4,RL4
0b1188  mov r5,r4
0b118a  shl r5,#0x2
0b118c  add r5,r4
0b118e  shl r5,#0x1
0b1190  mov r4,[r5+#0xc3ee]
0b1194  shr r4,#0x7
0b1196  and r4,#0x1
0b1198  cmp r4,#0x0
0b119a  bmovn 0xff10.0x6,0xff10.0x3
0b119e  bmov r9.0x0,0xff10.0x6
0b11a2  jmpr cc_UC,0x0b11a6
0b11a4  LAB_0b11a4: bclr r9.0x0
0b11a6  LAB_0b11a6: bmov 0xff10.0x6,r9.0x0
0b11aa  mov r6,[r0+]
0b11ac  mov r9,[r0+]
0b11ae  rets
*/
