// FUN_0a78ae @ 0a78ae  (148 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a78ae(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar1 = DAT_00fd24;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = DAT_00d262;
    if (_DAT_001fbe < uVar1) {
      uVar1 = DAT_00fd26;
      DAT_00fd26 = uVar1 | 2;
      uVar4 = 0;
    }
    else {
      uVar1 = DAT_00d262;
      if ((_DAT_001fbc < uVar1) && (uVar1 < _DAT_001fbe)) {
        uVar4 = FUN_098116(0x5d1e,uVar1);
      }
      else {
        uVar4 = 0xff;
      }
      uVar1 = DAT_00fd26;
      DAT_00fd26 = uVar1 & 0xfffd;
    }
    uVar1 = DAT_00fd0e;
    if (((uVar1 & 1) == 0) || (DAT_002231 != '\0')) {
      uVar1 = DAT_00fdf4;
      if ((uVar1 & 8) == 0) {
        DAT_00e0c1 = uVar4;
      }
      else {
        uVar1 = DAT_00fd30;
        if ((uVar1 & 0x400) == 0) {
          uVar3 = DAT_00e2c0;
          uVar2 = DAT_00d3d2;
          uVar3 = FUN_097a54(0x5d32,uVar3,uVar2);
        }
        else {
          uVar3 = DAT_00e2c0;
          uVar2 = DAT_00d3d2;
          uVar3 = FUN_097a54(0x5d26,uVar3,uVar2);
        }
        uVar4 = FUN_098bdc(uVar4,uVar3);
        DAT_00e0c1 = uVar4;
      }
    }
    else {
      DAT_00e0c1 = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0a78ae  mov [-r0],r7
0a78b0  mov [-r0],r6
0a78b2  jnb 0xfd24.0xc,0x0a793c
0a78b6  mov r4,0xd262
0a78ba  cmp r4,0x1fbe
0a78be  jmpr cc_ULE,0x0a78c6
0a78c0  bset 0xfd26.0x1
0a78c2  movb RL7,#0x0
0a78c4  jmpr cc_UC,0x0a78ea
0a78c6  LAB_0a78c6: mov r4,0xd262
0a78ca  cmp r4,0x1fbc
0a78ce  jmpr cc_ULE,0x0a78e4
0a78d0  cmp r4,0x1fbe
0a78d4  jmpr cc_NC,0x0a78e4
0a78d6  mov r12,#0x5d1e
0a78da  mov r13,r4
0a78dc  calls 0x098116
0a78e0  movb RL7,RL4
0a78e2  jmpr cc_UC,0x0a78e8
0a78e4  LAB_0a78e4: movb RL7,#0xff
0a78e8  LAB_0a78e8: bclr 0xfd26.0x1
0a78ea  LAB_0a78ea: jnb 0xfd0e.0x0,0x0a78fc
0a78ee  movb RL4,0x2231
0a78f2  cmpb RL4,#0x0
0a78f4  jmpr cc_NE,0x0a78fc
0a78f6  movb 0xe0c1,0xff1c
0a78fa  jmpr cc_UC,0x0a793c
0a78fc  LAB_0a78fc: jnb 0xfdf4.0x3,0x0a7938
0a7900  jnb 0xfd30.0xa,0x0a7918
0a7904  mov r12,#0x5d26
0a7908  movbz r13,0xe2c0
0a790c  mov r14,0xd3d2
0a7910  calls 0x097a54
0a7914  movb RL6,RL4
0a7916  jmpr cc_UC,0x0a792a
0a7918  LAB_0a7918: mov r12,#0x5d32
0a791c  movbz r13,0xe2c0
0a7920  mov r14,0xd3d2
0a7924  calls 0x097a54
0a7928  movb RL6,RL4
0a792a  LAB_0a792a: movbz r12,RL7
0a792c  movbz r13,RL6
0a792e  calls 0x098bdc
0a7932  movb 0xe0c1,RL4
0a7936  jmpr cc_UC,0x0a793c
0a7938  LAB_0a7938: movb 0xe0c1,RL7
0a793c  LAB_0a793c: mov r6,[r0+]
0a793e  mov r7,[r0+]
0a7940  rets
*/
