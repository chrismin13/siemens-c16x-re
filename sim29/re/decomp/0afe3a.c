// obd_slot_clr_sym_masks @ 0afe3a  (94 bytes)

/* Clears stored slot DTC word (+0), symptom masks (or misfire masks 0xC64A..54) before slot
   deletion (called by 0b03dc/0b05a4) */

void obd_slot_clr_sym_masks(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = (param_1 & 0xff) * 10;
  sVar1 = *(short *)((int3)&DAT_00c3ec + (uint3)uVar3);
  if (sVar1 == 0x79) {
    v_obd_misf_cyl_conf = 0;
    v_obd_misf_cyl_pend = 0;
  }
  else if (sVar1 == 0x7a) {
    DAT_00c64c = 0;
    DAT_00c652 = 0;
  }
  else if (sVar1 == 0x7b) {
    DAT_00c64e = 0;
    DAT_00c654 = 0;
  }
  else {
    uVar2 = uVar3 + 0xc3ee;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xfff;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xffe1;
  }
  *(undefined2 *)(&v_obd_dtc_slots + uVar3) = 0;
  return;
}


/* ---- disassembly ----
0afe3a  mov r4,r12
0afe3c  movbz r4,RL4
0afe3e  mov r15,r4
0afe40  shl r15,#0x2
0afe42  add r15,r4
0afe44  shl r15,#0x1
0afe46  mov r13,[r15+#0xc3ec]
0afe4a  cmp r13,#0x79
0afe4e  jmpr cc_NE,0x0afe5a
0afe50  mov 0xc64a,0xff1c
0afe54  mov 0xc650,0xff1c
0afe58  jmpr cc_UC,0x0afe90
0afe5a  LAB_0afe5a: cmp r13,#0x7a
0afe5e  jmpr cc_NE,0x0afe6a
0afe60  mov 0xc64c,0xff1c
0afe64  mov 0xc652,0xff1c
0afe68  jmpr cc_UC,0x0afe90
0afe6a  LAB_0afe6a: cmp r13,#0x7b
0afe6e  jmpr cc_NE,0x0afe7a
0afe70  mov 0xc64e,0xff1c
0afe74  mov 0xc654,0xff1c
0afe78  jmpr cc_UC,0x0afe90
0afe7a  LAB_0afe7a: mov r14,#0xc3ee
0afe7e  add r14,r15
0afe80  mov r4,[r14]
0afe82  and r4,#0xfff
0afe86  mov [r14],r4
0afe88  mov r4,[r14]
0afe8a  and r4,#0xffe1
0afe8e  mov [r14],r4
0afe90  LAB_0afe90: mov r4,#0x0
0afe92  mov [r15+#0xc3ea],r4
0afe96  rets
*/
