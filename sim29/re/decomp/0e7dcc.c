// sys_wdm_answer_3 @ 0e7dcc  (408 bytes)

/* WARNING: Removing unreachable block (ram,0x0e7f0e) */
/* WARNING: Removing unreachable block (ram,0x0e7f54) */
/* WARNING: Removing unreachable block (ram,0x0e7ef4) */
/* WARNING: Removing unreachable block (ram,0x0e7ee8) */
/* WDM CPU-instruction & Q/A test function 3 (exact 1.0000 match to S75 09a82a) */

ushort sys_wdm_answer_3(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  byte bVar12;
  ushort uVar11;
  char cVar13;
  ushort uVar14;
  
  bVar12 = (byte)(param_1 >> 8);
  uVar5 = PSW;
  uVar2 = -CONCAT11(bVar12,(byte)param_1 ^ bVar12);
  uVar6 = PSW;
  uVar3 = (int)(short)uVar2 * (int)(short)(uVar6 & 0x1f);
  uVar6 = PSW;
  uVar7 = PSW;
  uVar10 = PSW;
  sVar1 = (uVar2 ^ (ushort)(uVar3 % (uint)(param_1 | 8)) ^ (ushort)(uVar3 / (param_1 | 8))) +
          (uVar10 & 0x1f);
  uVar14 = CONCAT11(((char)((ushort)sVar1 >> 8) - bVar12) + ((short)param_1 >> 0xf),(char)sVar1);
  uVar2 = PSW;
  DAT_00d4dc = param_1;
  uVar10 = param_1 + 1;
  do {
    uVar11 = uVar10;
    uVar8 = PSW;
    uVar4 = DAT_00d4dc;
    uVar10 = uVar11 - 1;
  } while (uVar11 != uVar4);
  uVar4 = PSW;
  uVar10 = DAT_00d4dc;
  if (uVar11 == uVar10) {
    if ((param_1 & 0x8000) == 0) {
      uVar10 = PSW;
      if ((short)param_1 < 0) {
        return param_1;
      }
      if ((uVar10 & 0x1f) != 8) {
        return param_1;
      }
    }
    else {
      uVar10 = PSW;
      if (-1 < (short)param_1) {
        return param_1;
      }
      if ((uVar10 & 0x1f) != 1) {
        return param_1;
      }
    }
    DAT_00fdc0 = param_1;
    __atomic(1);
    uVar10 = DAT_00fdc0;
    DAT_00fdc0 = uVar10 & 0x85ff | 0x5300;
    uVar9 = PSW;
    uVar10 = DAT_00fdc0;
    if ((param_1 & 0x85ff | 0x5300) == uVar10) {
      cVar13 = (char)(uVar11 >> 8);
      if ((uVar11 & 0x8000) == 0) {
        if ((short)uVar11 < 0) {
          return param_1;
        }
        if ((cVar13 != '\0') && (cVar13 == '\0')) {
          return param_1;
        }
        if ((short)uVar11 < 0) {
          return param_1;
        }
      }
      else {
        if ((short)uVar11 >= 0) {
          return param_1;
        }
        if (cVar13 == '\0') {
          return param_1;
        }
        if (-1 < (short)uVar11) {
          return param_1;
        }
      }
      uVar10 = PSW;
      uVar11 = PSW;
      PSW = uVar11 & 0xfffd | (param_1 >> 0xf) << 1;
      uVar11 = PSW;
      uVar2 = (uVar14 << param_1 | uVar14 >> 0x10 - param_1) * 2 ^
              (((((uVar5 & 0x1f) + 1) * ((uVar6 & 0xf) + 1) + (uVar7 & 0x1f)) * ((uVar2 & 0x1f) + 1)
               + ((uVar4 & 0x1f) + 1) * ((uVar8 & 0x1f) + 1)) * ((uVar9 & 0xf) + 1) +
              (uVar10 & 0x1f)) * ((uVar11 & 0x1f) + 1);
      if ((param_1 & 0x8000) == 0) {
        if (((((param_1 & 0x8000) == 0) && ((param_1 & 0x8000) == 0)) && (-1 < (short)param_1)) &&
           (param_1 == 0)) {
          return uVar2;
        }
      }
      else if (((param_1 & 0x8000) != 0) && ((param_1 & 0x8000) == 1)) {
        return uVar2;
      }
    }
  }
  return param_1;
}


/* ---- disassembly ----
0e7dcc  mov r4,r12
0e7dce  mov r1,r12
0e7dd0  mov r13,#0x1
0e7dd2  xorb RL4,RH1
0e7dd4  mov r5,0xff10
0e7dd8  and r5,#0x1f
0e7ddc  add r13,r5
0e7dde  neg r4
0e7de0  mov r5,0xff10
0e7de4  and r5,#0x1f
0e7de8  mul r4,r5
0e7dea  mov r3,r12
0e7dec  bset r3.0x3
0e7dee  divlu r3
0e7df0  mov r5,0xff10
0e7df4  xor 0xfe0c,0xfe0e
0e7df8  xor r4,0xfe0c
0e7dfc  and r5,#0xf
0e7e00  add r5,#0x1
0e7e02  mul r13,r5
0e7e04  mov r13,0xfe0e
0e7e08  and r5,r12
0e7e0a  mov r5,0xff10
0e7e0e  and r5,#0x1f
0e7e12  add r13,r5
0e7e14  bcmp r12.0xc,r12.0x5
0e7e18  mov r5,0xff10
0e7e1c  and r5,#0x1f
0e7e20  add r4,r5
0e7e22  mov r3,r12
0e7e24  shl r3,#0x1
0e7e26  subcb RH4,RH1
0e7e28  mov r5,0xff10
0e7e2c  and r5,#0x1f
0e7e30  add r5,#0x1
0e7e32  mul r13,r5
0e7e34  mov r13,0xfe0e
0e7e38  mov 0xd4dc,r12
0e7e3c  add r1,#0x1
0e7e3e  LAB_0e7e3e: mov r5,0xff10
0e7e42  and r5,#0x1f
0e7e46  add r5,#0x1
0e7e48  cmpd1 r1,0xd4dc
0e7e4c  jmpa cc_NE,0x0e7e3e
0e7e50  mov r2,0xff10
0e7e54  and r2,#0x1f
0e7e58  add r2,#0x1
0e7e5a  mul r2,r5
0e7e5c  add r13,0xfe0e
0e7e60  add r1,#0x1
0e7e62  cmp r1,0xd4dc
0e7e66  jmpa cc_NE,0x0e7f60
0e7e6a  mov r5,r12
0e7e6c  jb r12.0xf,0x0e7e8c
0e7e70  bmovn r5.0xd,r12.0xf
0e7e74  mov r2,0xff10
0e7e78  and r2,#0x1f
0e7e7c  jnb r5.0xd,0x0e7f60
0e7e80  cmp r2,#0x8
0e7e84  jmpa cc_NE,0x0e7f60
0e7e88  jmpa cc_UC,0x0e7ea2
0e7e8c  LAB_0e7e8c: bmovn r5.0x0,r12.0xf
0e7e90  mov r2,0xff10
0e7e94  and r2,#0x1f
0e7e98  jb r5.0x0,0x0e7f60
0e7e9c  cmp r2,#0x1
0e7e9e  jmpa cc_NE,0x0e7f60
0e7ea2  LAB_0e7ea2: mov 0xfdc0,r12
0e7ea6  atomic #0x1
0e7ea8  bfldh 0xfdc0,#0x7a,#0x53
0e7eac  mov r5,0xff10
0e7eb0  and r5,#0xf
0e7eb4  add r5,#0x1
0e7eb6  mul r13,r5
0e7eb8  mov r13,0xfe0e
0e7ebc  mov r2,r12
0e7ebe  andb RH2,#0x85
0e7ec2  orb RH2,#0x53
0e7ec6  cmp r2,0xfdc0
0e7eca  jmpa cc_NE,0x0e7f60
0e7ece  movbs r5,RH1
0e7ed0  jb r1.0xf,0x0e7efc
0e7ed4  jmpa cc_N,0x0e7f60
0e7ed8  jmpa cc_EQ,0x0e7ee6
0e7edc  cmpb RH1,#0x0
0e7ede  jmpa cc_EQ,0x0e7f60
0e7ee2  jmpa cc_UC,0x0e7eec
0e7ee6  LAB_0e7ee6: cmpb RH1,#0x0
0e7ee8  jmpa cc_NE,0x0e7f60
0e7eec  LAB_0e7eec: cmpb RH5,#0x0
0e7eee  jmpa cc_NE,0x0e7f60
0e7ef2  cmpb RL5,RH1
0e7ef4  jmpa cc_NE,0x0e7f60
0e7ef8  jmpa cc_UC,0x0e7f12
0e7efc  LAB_0e7efc: jmpa cc_NN,0x0e7f60
0e7f00  jmpa cc_EQ,0x0e7f60
0e7f04  cmpb RH5,#0xff
0e7f08  jmpa cc_NE,0x0e7f60
0e7f0c  cmpb RL5,RH1
0e7f0e  jmpa cc_NE,0x0e7f60
0e7f12  LAB_0e7f12: rol r4,r12
0e7f14  mov r5,0xff10
0e7f18  and r5,#0x1f
0e7f1c  add r13,r5
0e7f1e  bmov 0xff10.0x1,r12.0xf
0e7f22  addc r4,r4
0e7f24  mov r5,0xff10
0e7f28  and r5,#0x1f
0e7f2c  add r5,#0x1
0e7f2e  mul r13,r5
0e7f30  mov r13,0xfe0e
0e7f34  xor r4,r13
0e7f36  mov r5,r12
0e7f38  jbc r5.0xf,0x0e7f50
0e7f3c  jb r12.0xf,0x0e7f60
0e7f40  jb r5.0xf,0x0e7f60
0e7f44  jmpa cc_N,0x0e7f60
0e7f48  jmpa cc_EQ,0x0e7f62
0e7f4c  jmpa cc_UC,0x0e7f60
0e7f50  LAB_0e7f50: jnb r12.0xf,0x0e7f60
0e7f54  jb r5.0xf,0x0e7f60
0e7f58  jmpa cc_NN,0x0e7f60
0e7f5c  jmpa cc_NE,0x0e7f62
0e7f60  LAB_0e7f60: mov r4,r12
0e7f62  LAB_0e7f62: rets
*/
