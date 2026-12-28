// FUN_09ef48 @ 09ef48  (714 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09ef48(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  short sVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  uVar9 = DAT_00fd50;
  if ((uVar9 & 0x400) == 0) {
    uVar9 = DAT_00fd30;
    if ((uVar9 & 0x100) == 0) {
      DAT_00f826 = 0;
      uVar4 = DAT_00e2c0;
      FUN_0973ea(0xab6,0x3c,uVar4);
      sVar7 = DAT_00c8f2;
      if (sVar7 == 0) {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 4;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffd;
      }
      else {
        DAT_00c8f2 = sVar7 + -1;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffd;
      }
      sVar7 = DAT_00d0ca;
      if (sVar7 < 0) {
        sVar7 = DAT_00d0ca;
        sVar7 = -sVar7;
      }
      else {
        sVar7 = DAT_00d0ca;
      }
      if (_DAT_00204e < sVar7) {
        DAT_00c8f4 = _DAT_001810;
      }
      else {
        sVar7 = DAT_00c8f4;
        if (sVar7 != 0) {
          DAT_00c8f4 = sVar7 + -1;
        }
      }
      bVar5 = FUN_0975ec((short)&DAT_001cba,0x3f);
      if (DAT_00228e == '\0') {
        uVar9 = DAT_00d05c;
        uVar1 = DAT_00fd30;
        if ((((uVar1 & 0x2000) == 0) && (uVar1 = DAT_00fd30, (uVar1 & 0x1000) == 0)) ||
           ((uVar1 = DAT_00d05c, _DAT_001bc4 <= uVar1 || (bVar6 = DAT_00e39e, bVar6 <= DAT_0021d0)))
           ) {
          DAT_00c8f6 = _DAT_00180e;
        }
        else {
          sVar7 = DAT_00c8f6;
          if (sVar7 != 0) {
            DAT_00c8f6 = sVar7 + -1;
          }
        }
      }
      else {
        uVar9 = 0;
        uVar1 = DAT_00fd30;
        if ((((uVar1 & 0x4000) == 0) || (uVar1 = DAT_00d05c, uVar1 <= _DAT_001bc4)) ||
           (bVar6 = DAT_00e39e, DAT_0021d0 <= bVar6)) {
          DAT_00c8f6 = _DAT_00180e;
        }
        else {
          sVar7 = DAT_00c8f6;
          if (sVar7 != 0) {
            DAT_00c8f6 = sVar7 + -1;
          }
        }
        bVar6 = FUN_09853e(bVar5,DAT_00204a);
        if ((DAT_00f3fb < bVar6) || (sVar7 = DAT_00c8ee, sVar7 == 0)) {
          uVar8 = FUN_0975b4(0x932,0x3f);
          DAT_00c8f8 = uVar8;
        }
        else {
          sVar7 = DAT_00c8f8;
          if (sVar7 != 0) {
            DAT_00c8f8 = sVar7 + -1;
          }
        }
      }
      sVar7 = DAT_00c8f2;
      if (sVar7 == 0) {
        if (DAT_00228e == '\0') {
          if (bVar5 < DAT_00f3fb) {
            sVar7 = DAT_00c8f4;
            if ((sVar7 == 0) && (uVar1 = DAT_00fd4e, (uVar1 & 0x4000) == 0)) {
              uVar8 = FUN_0975b4(0x245c,0x3d);
              uVar8 = FUN_09854e(uVar9,uVar8);
              uVar8 = FUN_098a20(uVar8,_DAT_001802,_DAT_001800);
              DAT_00c8ee = uVar8;
              DAT_00c8f0 = uVar8;
            }
          }
          else {
            bVar5 = FUN_099064(bVar5,DAT_00204a);
            if (DAT_00f3fb <= bVar5) {
              uVar1 = DAT_00c8ee;
              uVar2 = DAT_00c8ee;
              if ((uVar9 != uVar2 && uVar1 <= uVar9) && (uVar1 = DAT_00fd4e, (uVar1 & 0x4000) == 0))
              {
                uVar8 = FUN_098a20(uVar9,_DAT_001802,_DAT_001800);
                DAT_00c8ee = uVar8;
                DAT_00c8f0 = uVar8;
              }
            }
          }
        }
        else if (DAT_00f3fb < bVar5) {
          sVar7 = DAT_00c8f4;
          if (sVar7 == 0) {
            uVar8 = FUN_0975b4(0x245c,0x3d);
            uVar8 = FUN_09909e(uVar9,uVar8);
            uVar8 = FUN_098a20(uVar8,_DAT_001802,_DAT_001800);
            DAT_00c8ee = uVar8;
            DAT_00c8f0 = uVar8;
          }
        }
        else {
          sVar7 = DAT_00c8f8;
          if (sVar7 == 0) {
            uVar8 = FUN_098a20(uVar9,_DAT_001802,_DAT_001800);
            DAT_00c8ee = uVar8;
            DAT_00c8f0 = uVar8;
          }
        }
      }
      sVar7 = DAT_00c8f2;
      if (((sVar7 == 0) && (sVar7 = DAT_00c8f4, sVar7 == 0)) && (sVar7 = DAT_00c8f6, sVar7 == 0)) {
        uVar9 = DAT_00fd1c;
        if ((uVar9 & 8) == 0) {
          DAT_00f828 = _DAT_001e00;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 | 8;
        }
      }
      else {
        DAT_00f828 = 0;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfff7;
      }
      uVar8 = DAT_00c8ea;
      uVar3 = DAT_00c8ee;
      uVar8 = FUN_098580(uVar8,uVar3,(ushort)DAT_001dd2 << 8);
      DAT_00c8ea = uVar8;
    }
    else {
      DAT_00c8f2 = _DAT_001e02;
      DAT_00c8f6 = 0;
      DAT_00c8f4 = 0;
      uVar9 = DAT_00fd1c;
      if ((uVar9 & 2) != 0) {
        uVar9 = DAT_00fdd4;
        if (((uVar9 & 0x400) == 0) || (uVar9 = DAT_00fdd4, (uVar9 & 0x80) != 0)) {
          if (DAT_00228e == '\0') {
            uVar8 = DAT_00c298;
          }
          else {
            uVar8 = DAT_00d05c;
          }
          uVar8 = FUN_098a20(uVar8,_DAT_001802,_DAT_001800);
          DAT_00c8ee = uVar8;
          DAT_00c8ea = uVar8;
        }
        uVar9 = DAT_00fdaa;
        if ((uVar9 & 0x1000) == 0) {
          uVar8 = DAT_00c8ee;
          DAT_00c298 = uVar8;
        }
        sVar7 = DAT_00c8f0;
        if (sVar7 == 0) {
          DAT_00c8ec = 0;
        }
        else {
          uVar8 = DAT_00c8ee;
          uVar8 = FUN_098ffa(sVar7,uVar8);
          DAT_00c8ec = uVar8;
        }
      }
    }
  }
  else {
    uVar8 = DAT_00d0f4;
    DAT_00c8ea = uVar8;
    DAT_00c8ee = uVar8;
  }
  return;
}


/* ---- disassembly ----
09ef48  mov [-r0],r9
09ef4a  mov [-r0],r6
09ef4c  jnb 0xfd50.0xa,0x09ef60
09ef50  mov r4,0xd0f4
09ef54  mov 0xc8ea,r4
09ef58  mov 0xc8ee,r4
09ef5c  jmpa cc_UC,0x09f20c
09ef60  LAB_09ef60: jnb 0xfd30.0x8,0x09efda
09ef64  mov r4,0x1e02
09ef68  mov 0xc8f2,r4
09ef6c  mov 0xc8f6,0xff1c
09ef70  mov 0xc8f4,0xff1c
09ef74  jb 0xfd1c.0x1,0x09ef7c
09ef78  jmpa cc_UC,0x09f20c
09ef7c  LAB_09ef7c: jnb 0xfdd4.0xa,0x09ef84
09ef80  jnb 0xfdd4.0x7,0x09efac
09ef84  LAB_09ef84: movb RL4,0x228e
09ef88  cmpb RL4,#0x0
09ef8a  jmpr cc_NE,0x09ef92
09ef8c  mov r9,0xc298
09ef90  jmpr cc_UC,0x09ef96
09ef92  LAB_09ef92: mov r9,0xd05c
09ef96  LAB_09ef96: mov r12,r9
09ef98  mov r13,0x1802
09ef9c  mov r14,0x1800
09efa0  calls 0x098a20
09efa4  mov 0xc8ee,r4
09efa8  mov 0xc8ea,r4
09efac  LAB_09efac: jb 0xfdaa.0xc,0x09efb8
09efb0  mov r4,0xc8ee
09efb4  mov 0xc298,r4
09efb8  LAB_09efb8: mov r4,0xc8f0
09efbc  cmp r4,#0x0
09efbe  jmpr cc_EQ,0x09efd2
09efc0  mov r12,r4
09efc2  mov r13,0xc8ee
09efc6  calls 0x098ffa
09efca  mov 0xc8ec,r4
09efce  jmpa cc_UC,0x09f20c
09efd2  LAB_09efd2: mov 0xc8ec,0xff1c
09efd6  jmpa cc_UC,0x09f20c
09efda  LAB_09efda: mov 0xf826,0xff1c
09efde  mov r12,#0xab6
09efe2  mov r13,#0x3c
09efe6  movbz r14,0xe2c0
09efea  calls 0x0973ea
09efee  mov r4,0xc8f2
09eff2  cmp r4,#0x0
09eff4  jmpr cc_EQ,0x09f000
09eff6  sub r4,#0x1
09eff8  mov 0xc8f2,r4
09effc  bclr 0xfd1c.0x1
09effe  jmpr cc_UC,0x09f004
09f000  LAB_09f000: bset 0xfd1c.0x2
09f002  bclr 0xfd1c.0x1
09f004  LAB_09f004: mov r4,0xd0ca
09f008  cmp r4,#0x0
09f00a  jmpr cc_SGE,0x09f016
09f00c  jmpr cc_UC,0x09f00e
09f00e  LAB_09f00e: mov r4,0xd0ca
09f012  neg r4
09f014  jmpr cc_UC,0x09f01a
09f016  LAB_09f016: mov r4,0xd0ca
09f01a  LAB_09f01a: cmp r4,0x204e
09f01e  jmpr cc_SLE,0x09f02a
09f020  mov r4,0x1810
09f024  mov 0xc8f4,r4
09f028  jmpr cc_UC,0x09f038
09f02a  LAB_09f02a: mov r4,0xc8f4
09f02e  cmp r4,#0x0
09f030  jmpr cc_EQ,0x09f038
09f032  sub r4,#0x1
09f034  mov 0xc8f4,r4
09f038  LAB_09f038: mov r12,#0x1cba
09f03c  mov r13,#0x3f
09f040  calls 0x0975ec
09f044  movb RL6,RL4
09f046  movb RL4,0x228e
09f04a  cmpb RL4,#0x0
09f04c  jmpr cc_EQ,0x09f0b8
09f04e  mov r9,#0x0
09f050  jnb 0xfd30.0xe,0x09f078
09f054  mov r4,0xd05c
09f058  cmp r4,0x1bc4
09f05c  jmpr cc_ULE,0x09f078
09f05e  movb RL4,0xe39e
09f062  cmpb RL4,0x21d0
09f066  jmpr cc_NC,0x09f078
09f068  mov r4,0xc8f6
09f06c  cmp r4,#0x0
09f06e  jmpr cc_EQ,0x09f080
09f070  sub r4,#0x1
09f072  mov 0xc8f6,r4
09f076  jmpr cc_UC,0x09f080
09f078  LAB_09f078: mov r4,0x180e
09f07c  mov 0xc8f6,r4
09f080  LAB_09f080: movbz r12,RL6
09f082  movbz r13,0x204a
09f086  calls 0x09853e
09f08a  cmpb RL4,0xf3fb
09f08e  jmpr cc_UGT,0x09f096
09f090  cmp r9,0xc8ee
09f094  jmpr cc_C,0x09f0a8
09f096  LAB_09f096: mov r12,#0x932
09f09a  mov r13,#0x3f
09f09e  calls 0x0975b4
09f0a2  mov 0xc8f8,r4
09f0a6  jmpr cc_UC,0x09f0f0
09f0a8  LAB_09f0a8: mov r4,0xc8f8
09f0ac  cmp r4,#0x0
09f0ae  jmpr cc_EQ,0x09f0f0
09f0b0  sub r4,#0x1
09f0b2  mov 0xc8f8,r4
09f0b6  jmpr cc_UC,0x09f0f0
09f0b8  LAB_09f0b8: mov r9,0xd05c
09f0bc  jb 0xfd30.0xd,0x09f0c4
09f0c0  jnb 0xfd30.0xc,0x09f0e8
09f0c4  LAB_09f0c4: mov r4,0xd05c
09f0c8  cmp r4,0x1bc4
09f0cc  jmpr cc_NC,0x09f0e8
09f0ce  movb RL4,0xe39e
09f0d2  cmpb RL4,0x21d0
09f0d6  jmpr cc_ULE,0x09f0e8
09f0d8  mov r4,0xc8f6
09f0dc  cmp r4,#0x0
09f0de  jmpr cc_EQ,0x09f0f0
09f0e0  sub r4,#0x1
09f0e2  mov 0xc8f6,r4
09f0e6  jmpr cc_UC,0x09f0f0
09f0e8  LAB_09f0e8: mov r4,0x180e
09f0ec  mov 0xc8f6,r4
09f0f0  LAB_09f0f0: mov r4,0xc8f2
09f0f4  cmp r4,#0x0
09f0f6  jmpr cc_NE,0x09f1c8
09f0f8  movb RL4,0x228e
09f0fc  cmpb RL4,#0x0
09f0fe  jmpr cc_EQ,0x09f15a
09f100  cmpb RL6,0xf3fb
09f104  jmpr cc_UGT,0x09f126
09f106  mov r4,0xc8f8
09f10a  cmp r4,#0x0
09f10c  jmpr cc_NE,0x09f1c8
09f10e  mov r12,r9
09f110  mov r13,0x1802
09f114  mov r14,0x1800
09f118  calls 0x098a20
09f11c  mov 0xc8ee,r4
09f120  mov 0xc8f0,r4
09f124  jmpr cc_UC,0x09f1c8
09f126  LAB_09f126: mov r4,0xc8f4
09f12a  cmp r4,#0x0
09f12c  jmpr cc_NE,0x09f1c8
09f12e  mov r12,#0x245c
09f132  mov r13,#0x3d
09f136  calls 0x0975b4
09f13a  mov r13,r4
09f13c  mov r12,r9
09f13e  calls 0x09909e
09f142  mov r12,r4
09f144  mov r13,0x1802
09f148  mov r14,0x1800
09f14c  calls 0x098a20
09f150  mov 0xc8ee,r4
09f154  mov 0xc8f0,r4
09f158  jmpr cc_UC,0x09f1c8
09f15a  LAB_09f15a: cmpb RL6,0xf3fb
09f15e  jmpr cc_C,0x09f192
09f160  movbz r12,RL6
09f162  movbz r13,0x204a
09f166  calls 0x099064
09f16a  cmpb RL4,0xf3fb
09f16e  jmpr cc_C,0x09f1c8
09f170  cmp r9,0xc8ee
09f174  jmpr cc_ULE,0x09f1c8
09f176  jb 0xfd4e.0xe,0x09f1c8
09f17a  mov r12,r9
09f17c  mov r13,0x1802
09f180  mov r14,0x1800
09f184  calls 0x098a20
09f188  mov 0xc8ee,r4
09f18c  mov 0xc8f0,r4
09f190  jmpr cc_UC,0x09f1c8
09f192  LAB_09f192: mov r4,0xc8f4
09f196  cmp r4,#0x0
09f198  jmpr cc_NE,0x09f1c8
09f19a  jb 0xfd4e.0xe,0x09f1c8
09f19e  mov r12,#0x245c
09f1a2  mov r13,#0x3d
09f1a6  calls 0x0975b4
09f1aa  mov r13,r4
09f1ac  mov r12,r9
09f1ae  calls 0x09854e
09f1b2  mov r12,r4
09f1b4  mov r13,0x1802
09f1b8  mov r14,0x1800
09f1bc  calls 0x098a20
09f1c0  mov 0xc8ee,r4
09f1c4  mov 0xc8f0,r4
09f1c8  LAB_09f1c8: mov r4,0xc8f2
09f1cc  cmp r4,#0x0
09f1ce  jmpr cc_NE,0x09f1f0
09f1d0  mov r5,0xc8f4
09f1d4  cmp r5,#0x0
09f1d6  jmpr cc_NE,0x09f1f0
09f1d8  mov r2,0xc8f6
09f1dc  cmp r2,#0x0
09f1de  jmpr cc_NE,0x09f1f0
09f1e0  jb 0xfd1c.0x3,0x09f1f6
09f1e4  mov r3,0x1e00
09f1e8  mov 0xf828,r3
09f1ec  bset 0xfd1c.0x3
09f1ee  jmpr cc_UC,0x09f1f6
09f1f0  LAB_09f1f0: mov 0xf828,0xff1c
09f1f4  bclr 0xfd1c.0x3
09f1f6  LAB_09f1f6: mov r12,0xc8ea
09f1fa  mov r13,0xc8ee
09f1fe  movbz r14,0x1dd2
09f202  shl r14,#0x8
09f204  calls 0x098580
09f208  mov 0xc8ea,r4
09f20c  LAB_09f20c: mov r6,[r0+]
09f20e  mov r9,[r0+]
09f210  rets
*/
