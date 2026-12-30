// obd_slot_find_by_id @ 0b04e2  (42 bytes)

/* Searches active DTC slots 0..0xC3D0-1 (0xC3EA, stride 10) for matching fault_id at +2; returns
   slot index 0..9 or 0xFF if not found */

ushort obd_slot_find_by_id(short param_1)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = 0;
  sVar3 = -0x3c16;
  while( true ) {
    bVar1 = v_obd_dtc_slot_cnt;
    if (bVar1 <= uVar2) {
      return 0xff;
    }
    if (*(short *)((uint3)(sVar3 + 2U & 0x3fff) + 0xf0000) == param_1) break;
    sVar3 = sVar3 + 10;
    uVar2 = uVar2 + 1;
  }
  return uVar2;
}


/* ---- disassembly ----
0b04e2  mov r13,#0x0
0b04e4  mov r14,#0xc3ea
0b04e8  jmpr cc_UC,0x0b04fe
0b04ea  LAB_0b04ea: mov r4,[r14+#0x2]
0b04ee  mov r5,r12
0b04f0  cmp r4,r5
0b04f2  jmpr cc_NE,0x0b04f8
0b04f4  mov r4,r13
0b04f6  rets
0b04f8  LAB_0b04f8: add r14,#0xa
0b04fc  add r13,#0x1
0b04fe  LAB_0b04fe: movbz r4,0xc3d0
0b0502  cmp r13,r4
0b0504  jmpr cc_C,0x0b04ea
0b0506  movb RL4,#0xff
0b050a  rets
*/
