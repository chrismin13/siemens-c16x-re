// nvm_flash_find_latest @ 0df2ba  (252 bytes)

/* scans flash bank A (0x004000, 4 slots -> 0xF415) and bank B (0x006000, 4 slots -> 0xF419) via
   0deef2, selects newest valid slot pointer into 0xF720:0xF722 */

void nvm_flash_find_latest(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  DAT_00f730 = DAT_007800;
  DAT_00f732 = DAT_007802;
  DAT_00f734 = DAT_007ff8;
  DAT_00f736 = DAT_007ffa;
  nvm_flash_bank_scan(0xf415,0x4000,0,4);
  uVar3 = DAT_00fd90;
  uVar4 = DAT_00fd90;
  uVar1 = DAT_00fd90;
  DAT_00fd90 = uVar1 & 0x7fff | ((uVar4 & 0x4000) >> 0xe) << 0xf;
  nvm_flash_bank_scan(0xf419,0x6000,0,4);
  uVar4 = DAT_00fd90;
  if ((uVar4 & 0x800) == 0) {
    uVar4 = 0;
    do {
      if (((&v_nvm_bank_a_stat)[uVar4] & 2) != 0) {
        uVar1 = DAT_00fd90;
        DAT_00fd90 = uVar1 | 0x800;
        uVar1 = uVar4 * 0x800 + 0x4000;
        v_nvm_latest_ptr = uVar1 & 0x3fff;
        DAT_00f722 = uVar1 >> 0xe;
        uVar1 = v_nvm_latest_seq;
        sVar2 = DAT_00f72a;
        DAT_00f72c = uVar1 + 1;
        DAT_00f72e = sVar2 + (ushort)(0xfffe < uVar1);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 4);
    uVar4 = DAT_00fd90;
    if ((uVar4 & 0x800) == 0) {
      uVar4 = 0;
      do {
        if (((&v_nvm_bank_b_stat)[uVar4] & 2) != 0) {
          uVar1 = DAT_00fd90;
          DAT_00fd90 = uVar1 | 0x800;
          uVar1 = uVar4 * 0x800 + 0x6000;
          v_nvm_latest_ptr = uVar1 & 0x3fff;
          DAT_00f722 = uVar1 >> 0xe;
          uVar1 = v_nvm_latest_seq;
          sVar2 = DAT_00f72a;
          DAT_00f72c = uVar1 + 1;
          DAT_00f72e = sVar2 + (ushort)(0xfffe < uVar1);
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < 4);
    }
  }
  return;
}


/* ---- disassembly ----
0df2ba  mov [-r0],r9
0df2bc  mov [-r0],r8
0df2be  mov [-r0],r7
0df2c0  mov r7,#0x3800
0df2c4  mov r8,#0x1
0df2c6  extp r8, #0x2
0df2c8  mov r5,[r7+#0x2]
0df2cc  mov r4,[r7]
0df2ce  mov 0xf730,r4
0df2d2  mov 0xf732,r5
0df2d6  extp r8, #0x3
0df2d8  mov r4,[r7+#0x7f8]
0df2dc  mov r5,[r7+#0x7fa]
0df2e0  nop
0df2e2  mov 0xf734,r4
0df2e6  mov 0xf736,r5
0df2ea  mov r12,#0xf415
0df2ee  mov r13,#0x4000
0df2f2  mov r14,#0x0
0df2f4  mov r15,#0x4
0df2f6  calls 0x0deef2
0df2fa  bmov 0xfd90.0xf,0xfd90.0xe
0df2fe  mov r12,#0xf419
0df302  mov r13,#0x6000
0df306  mov r14,#0x0
0df308  mov r15,#0x4
0df30a  calls 0x0deef2
0df30e  jb 0xfd90.0xb,0x0df3ae
0df312  mov r9,#0x0
0df314  LAB_0df314: movb RL4,[r9+#0xf415]
0df318  movbz r4,RL4
0df31a  and r4,#0x2
0df31c  cmp r4,#0x0
0df31e  jmpr cc_EQ,0x0df358
0df320  bset 0xfd90.0xb
0df322  mov r4,r9
0df324  shl r4,#0xb
0df326  add r4,#0x4000
0df32a  mov r10,r4
0df32c  mov r11,r10
0df32e  shr r11,#0xe
0df330  and r10,#0x3fff
0df334  extp 0x3, #0x1
0df338  mov 0x3720,r10
0df33c  extp 0x3, #0x1
0df340  mov 0x3722,r11
0df344  mov r4,0xf728
0df348  mov r5,0xf72a
0df34c  add r4,#0x1
0df34e  addc r5,#0x0
0df350  mov 0xf72c,r4
0df354  mov 0xf72e,r5
0df358  LAB_0df358: add r9,#0x1
0df35a  cmp r9,#0x4
0df35c  jmpr cc_C,0x0df314
0df35e  jb 0xfd90.0xb,0x0df3ae
0df362  mov r9,#0x0
0df364  LAB_0df364: movb RL4,[r9+#0xf419]
0df368  movbz r4,RL4
0df36a  and r4,#0x2
0df36c  cmp r4,#0x0
0df36e  jmpr cc_EQ,0x0df3a8
0df370  bset 0xfd90.0xb
0df372  mov r4,r9
0df374  shl r4,#0xb
0df376  add r4,#0x6000
0df37a  mov r10,r4
0df37c  mov r11,r10
0df37e  shr r11,#0xe
0df380  and r10,#0x3fff
0df384  extp 0x3, #0x1
0df388  mov 0x3720,r10
0df38c  extp 0x3, #0x1
0df390  mov 0x3722,r11
0df394  mov r4,0xf728
0df398  mov r5,0xf72a
0df39c  add r4,#0x1
0df39e  addc r5,#0x0
0df3a0  mov 0xf72c,r4
0df3a4  mov 0xf72e,r5
0df3a8  LAB_0df3a8: add r9,#0x1
0df3aa  cmp r9,#0x4
0df3ac  jmpr cc_C,0x0df364
0df3ae  LAB_0df3ae: mov r7,[r0+]
0df3b0  mov r8,[r0+]
0df3b2  mov r9,[r0+]
0df3b4  rets
*/
