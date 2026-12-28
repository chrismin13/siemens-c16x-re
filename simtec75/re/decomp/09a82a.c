// sys_wdm_answer_3 @ 09a82a  (408 bytes)

/* WARNING: Removing unreachable block (ram,0x09a96c) */
/* WARNING: Removing unreachable block (ram,0x09a9b2) */
/* WARNING: Removing unreachable block (ram,0x09a952) */
/* WARNING: Removing unreachable block (ram,0x09a946) */
/* Processor self-test for question type 3 on the seed of the question group. The reply to the
   monitoring chip is this result - group + position of the torque self-test answer in 0x716F6, so
   it is right only if that answer was right */

ushort sys_wdm_answer_3(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  byte bVar5;
  ushort uVar4;
  char cVar6;
  ushort uVar7;
  
  bVar5 = (byte)(param_1 >> 8);
  uVar1 = -CONCAT11(bVar5,(byte)param_1 ^ bVar5);
  uVar3 = (int)(short)uVar1 * (int)(short)(PSW & 0x1f);
  sVar2 = (uVar1 ^ (ushort)(uVar3 % (uint)(param_1 | 8)) ^ (ushort)(uVar3 / (param_1 | 8))) +
          (PSW & 0x1f);
  uVar7 = CONCAT11(((char)((ushort)sVar2 >> 8) - bVar5) + ((short)param_1 >> 0xf),(char)sVar2);
  DAT_00e7ca = param_1;
  uVar1 = param_1 + 1;
  do {
    uVar4 = uVar1;
    uVar1 = uVar4 - 1;
  } while (uVar4 != param_1);
  if (uVar4 == param_1) {
    if ((param_1 & 0x8000) == 0) {
      if ((short)param_1 < 0) {
        return param_1;
      }
      if ((PSW & 0x1f) != 8) {
        return param_1;
      }
    }
    else {
      if (-1 < (short)param_1) {
        return param_1;
      }
      if ((PSW & 0x1f) != 1) {
        return param_1;
      }
    }
    __atomic(1);
    DAT_00fdf0 = param_1 & 0x85ff | 0x5300;
    if ((param_1 & 0x85ff | 0x5300) == DAT_00fdf0) {
      cVar6 = (char)(uVar4 >> 8);
      if ((uVar4 & 0x8000) == 0) {
        if ((short)uVar4 < 0) {
          return param_1;
        }
        if ((cVar6 != '\0') && (cVar6 == '\0')) {
          return param_1;
        }
        if ((short)uVar4 < 0) {
          return param_1;
        }
      }
      else {
        if ((short)uVar4 >= 0) {
          return param_1;
        }
        if (cVar6 == '\0') {
          return param_1;
        }
        if (-1 < (short)uVar4) {
          return param_1;
        }
      }
      uVar4 = (param_1 >> 0xf) << 1;
      uVar1 = PSW & 0xfffd | uVar4;
      uVar7 = (uVar7 << param_1 | uVar7 >> 0x10 - param_1) * 2 ^
              (((((PSW & 0x1f) + 1) * ((PSW & 0xf) + 1) + (PSW & 0x1f)) * ((PSW & 0x1f) + 1) +
               ((PSW & 0x1f) + 1) * ((PSW & 0x1f) + 1)) * ((PSW & 0xf) + 1) + (PSW & 0x1f)) *
              ((PSW & 0x1d | uVar4) + 1);
      PSW = uVar1;
      if ((param_1 & 0x8000) == 0) {
        if (((((param_1 & 0x8000) == 0) && ((param_1 & 0x8000) == 0)) && (-1 < (short)param_1)) &&
           (param_1 == 0)) {
          return uVar7;
        }
      }
      else if (((param_1 & 0x8000) != 0) && ((param_1 & 0x8000) == 1)) {
        return uVar7;
      }
    }
  }
  return param_1;
}


/* ---- disassembly ----
09a82a  mov r4,r12
09a82c  mov r1,r12
09a82e  mov r13,#0x1
09a830  xorb RL4,RH1
09a832  mov r5,0xff10
09a836  and r5,#0x1f
09a83a  add r13,r5
09a83c  neg r4
09a83e  mov r5,0xff10
09a842  and r5,#0x1f
09a846  mul r4,r5
09a848  mov r3,r12
09a84a  bset r3.0x3
09a84c  divlu r3
09a84e  mov r5,0xff10
09a852  xor 0xfe0c,0xfe0e
09a856  xor r4,0xfe0c
09a85a  and r5,#0xf
09a85e  add r5,#0x1
09a860  mul r13,r5
09a862  mov r13,0xfe0e
09a866  and r5,r12
09a868  mov r5,0xff10
09a86c  and r5,#0x1f
09a870  add r13,r5
09a872  bcmp r12.0xc,r12.0x5
09a876  mov r5,0xff10
09a87a  and r5,#0x1f
09a87e  add r4,r5
09a880  mov r3,r12
09a882  shl r3,#0x1
09a884  subcb RH4,RH1
09a886  mov r5,0xff10
09a88a  and r5,#0x1f
09a88e  add r5,#0x1
09a890  mul r13,r5
09a892  mov r13,0xfe0e
09a896  mov 0xe7ca,r12
09a89a  add r1,#0x1
09a89c  LAB_09a89c: mov r5,0xff10
09a8a0  and r5,#0x1f
09a8a4  add r5,#0x1
09a8a6  cmpd1 r1,0xe7ca
09a8aa  jmpa cc_NE,0x09a89c
09a8ae  mov r2,0xff10
09a8b2  and r2,#0x1f
09a8b6  add r2,#0x1
09a8b8  mul r2,r5
09a8ba  add r13,0xfe0e
09a8be  add r1,#0x1
09a8c0  cmp r1,0xe7ca
09a8c4  jmpa cc_NE,0x09a9be
09a8c8  mov r5,r12
09a8ca  jb r12.0xf,0x09a8ea
09a8ce  bmovn r5.0xd,r12.0xf
09a8d2  mov r2,0xff10
09a8d6  and r2,#0x1f
09a8da  jnb r5.0xd,0x09a9be
09a8de  cmp r2,#0x8
09a8e2  jmpa cc_NE,0x09a9be
09a8e6  jmpa cc_UC,0x09a900
09a8ea  LAB_09a8ea: bmovn r5.0x0,r12.0xf
09a8ee  mov r2,0xff10
09a8f2  and r2,#0x1f
09a8f6  jb r5.0x0,0x09a9be
09a8fa  cmp r2,#0x1
09a8fc  jmpa cc_NE,0x09a9be
09a900  LAB_09a900: mov 0xfdf0,r12
09a904  atomic #0x1
09a906  bfldh 0xfdf0,#0x7a,#0x53
09a90a  mov r5,0xff10
09a90e  and r5,#0xf
09a912  add r5,#0x1
09a914  mul r13,r5
09a916  mov r13,0xfe0e
09a91a  mov r2,r12
09a91c  andb RH2,#0x85
09a920  orb RH2,#0x53
09a924  cmp r2,0xfdf0
09a928  jmpa cc_NE,0x09a9be
09a92c  movbs r5,RH1
09a92e  jb r1.0xf,0x09a95a
09a932  jmpa cc_N,0x09a9be
09a936  jmpa cc_EQ,0x09a944
09a93a  cmpb RH1,#0x0
09a93c  jmpa cc_EQ,0x09a9be
09a940  jmpa cc_UC,0x09a94a
09a944  LAB_09a944: cmpb RH1,#0x0
09a946  jmpa cc_NE,0x09a9be
09a94a  LAB_09a94a: cmpb RH5,#0x0
09a94c  jmpa cc_NE,0x09a9be
09a950  cmpb RL5,RH1
09a952  jmpa cc_NE,0x09a9be
09a956  jmpa cc_UC,0x09a970
09a95a  LAB_09a95a: jmpa cc_NN,0x09a9be
09a95e  jmpa cc_EQ,0x09a9be
09a962  cmpb RH5,#0xff
09a966  jmpa cc_NE,0x09a9be
09a96a  cmpb RL5,RH1
09a96c  jmpa cc_NE,0x09a9be
09a970  LAB_09a970: rol r4,r12
09a972  mov r5,0xff10
09a976  and r5,#0x1f
09a97a  add r13,r5
09a97c  bmov 0xff10.0x1,r12.0xf
09a980  addc r4,r4
09a982  mov r5,0xff10
09a986  and r5,#0x1f
09a98a  add r5,#0x1
09a98c  mul r13,r5
09a98e  mov r13,0xfe0e
09a992  xor r4,r13
09a994  mov r5,r12
09a996  jbc r5.0xf,0x09a9ae
09a99a  jb r12.0xf,0x09a9be
09a99e  jb r5.0xf,0x09a9be
09a9a2  jmpa cc_N,0x09a9be
09a9a6  jmpa cc_EQ,0x09a9c0
09a9aa  jmpa cc_UC,0x09a9be
09a9ae  LAB_09a9ae: jnb r12.0xf,0x09a9be
09a9b2  jb r5.0xf,0x09a9be
09a9b6  jmpa cc_NN,0x09a9be
09a9ba  jmpa cc_NE,0x09a9c0
09a9be  LAB_09a9be: mov r4,r12
09a9c0  LAB_09a9c0: rets
*/
