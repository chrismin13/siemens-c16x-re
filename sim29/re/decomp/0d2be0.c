// sens_ect_plaus_diag @ 0d2be0  (186 bytes)

/* 100 ms (0d2992) ECT plausibility / thermostat stuck-open diag: if modelled ECT 0xE7C4 > 0xF1F6C
   and measured ECT 0xE30E < 0xF1F46 (no circuit fault), reports OBD fault 0x33, sets 0xFD72.9 &
   0xE304 */

void sens_ect_plaus_diag(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  
  sens_ect_plaus_inhibit();
  uVar4 = DAT_00fd72;
  if (((uVar4 & 0x800) == 0) && (cVar2 = v_ect_diag_st, cVar2 == '\0')) {
    bVar7 = 0x10;
    bVar3 = v_ect_model_nvm;
    if ((DAT_0f1f6c < bVar3) && (bVar3 = v_ect, bVar3 < DAT_0f1f46)) {
      bVar7 = 0x11;
    }
  }
  else {
    bVar7 = 0;
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09251a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09251a & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09251a & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar7 & 0xf) != 0)))) {
    obd_fault_report_deb(0x33,bVar7,DAT_0f1744,DAT_0f179a,1);
    uVar5 = PSW;
  }
  uVar5 = PSW;
  uVar4 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar5 = DAT_00fd72;
  uVar6 = PSW;
  uVar4 = DAT_00fd72;
  DAT_00fd72 = uVar4 & 0xfdff | ((uVar6 & 0x40) >> 6) << 9;
  v_ect_plaus_st = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_09251a & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0d2be0  mov [-r0],r6
0d2be2  calls 0x0d2ca0
0d2be6  jb 0xfd72.0xb,0x0d2c10
0d2bea  movb RL4,0xe303
0d2bee  cmpb RL4,#0x0
0d2bf0  jmpr cc_NE,0x0d2c10
0d2bf2  movb RL6,#0x10
0d2bf6  movb RL5,0xe7c4
0d2bfa  cmpb RL5,0x1f6c
0d2bfe  jmpr cc_ULE,0x0d2c12
0d2c00  movb RL3,0xe30e
0d2c04  cmpb RL3,0x1f46
0d2c08  jmpr cc_NC,0x0d2c12
0d2c0a  movb RL6,#0x11
0d2c0e  jmpr cc_UC,0x0d2c12
0d2c10  LAB_0d2c10: movb RL6,#0x0
0d2c12  LAB_0d2c12: movbz r4,RL6
0d2c14  and r4,#0x10
0d2c18  ashr r4,#0x4
0d2c1a  mov r5,0x651a
0d2c1e  and r4,#0x1
0d2c20  shl r4,#0x4
0d2c22  mov r2,[r5]
0d2c24  and r2,#0xffef
0d2c28  or r2,r4
0d2c2a  shr r4,#0x4
0d2c2c  mov [r5],r2
0d2c2e  cmp r4,#0x0
0d2c30  jmpr cc_EQ,0x0d2c72
0d2c32  jmpr cc_UC,0x0d2c34
0d2c34  LAB_0d2c34: mov r4,0x651a
0d2c38  mov r5,[r4]
0d2c3a  jnb r5.0x9,0x0d2c50
0d2c3e  jmpr cc_UC,0x0d2c40
0d2c40  LAB_0d2c40: movbz r4,RL6
0d2c42  and r4,#0xf
0d2c46  cmp r4,#0x0
0d2c48  jmpr cc_NE,0x0d2c50
0d2c4a  jmpr cc_UC,0x0d2c4c
0d2c4c  LAB_0d2c4c: movb RL4,#0x0
0d2c4e  jmpr cc_UC,0x0d2c6e
0d2c50  LAB_0d2c50: mov r4,#0x1
0d2c52  mov [-r0],r4
0d2c54  mov r12,#0x33
0d2c58  movbz r13,RL6
0d2c5a  movbz r14,0x1744
0d2c5e  movbz r15,0x179a
0d2c62  calls 0x0ae28c
0d2c66  add r0,#0x2
0d2c68  movb RL4,#0x0
0d2c6a  bmov r4.0x0,0xff10.0x6
0d2c6e  LAB_0d2c6e: movbs r4,RL4
0d2c70  jmpr cc_UC,0x0d2c7e
0d2c72  LAB_0d2c72: mov r4,0x651a
0d2c76  mov r5,[r4]
0d2c78  shr r5,#0x8
0d2c7a  and r5,#0x1
0d2c7c  mov r4,r5
0d2c7e  LAB_0d2c7e: cmp r4,#0x0
0d2c80  bmovn 0xff10.0x6,0xff10.0x3
0d2c84  bmov 0xfd72.0x9,0xff10.0x6
0d2c88  mov r4,0x651a
0d2c8c  mov r5,[r4]
0d2c8e  and r5,#0xf
0d2c92  movb 0xe304,RL5
0d2c96  mov r6,[r0+]
0d2c98  rets
*/
