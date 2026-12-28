// sys_wdm_answer_2 @ 09a676  (436 bytes)

/* Processor self-test for question type 2 on the seed of the question group; the result is the
   reply to the monitoring chip. Returns the seed itself when a check fails. The same question
   starts the torque-monitor self-test (0c7344) */

short sys_wdm_answer_2(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  short sVar6;
  
  bVar3 = (byte)param_1;
  uVar5 = (short)((uint)param_1 * (uint)param_1 >> 0x10) + (short)((uint)param_1 * (uint)param_1) +
          (ushort)(byte)-bVar3;
  bVar4 = (byte)(param_1 >> 8);
  if ((PSW & 4) == 0) {
    uVar5 = uVar5 + CONCAT11(bVar3,bVar4) % param_1 + CONCAT11(bVar3,bVar4) / param_1;
  }
  __atomic(1);
  DAT_00e7ca = param_1 & 0xefff | ((param_1 & 0x80) >> 7) << 0xc;
  uVar1 = ((((((PSW & 0x1f) * 2 + (PSW & 0x1f)) * 2 + (PSW & 0x1f)) * 2 + (PSW & 0x1f)) * 2 +
           (PSW & 0x1f)) * 2 + (PSW & 0x1f)) * 2 + (PSW & 0x1f);
  uVar1 = (uVar1 * 2 | uVar1 >> 0xf) + (PSW & 0x1f);
  uVar1 = uVar1 * 2 | uVar1 >> 0xf;
  if ((param_1 & 1) == 0) {
    uVar2 = (ushort)bVar4 << 8;
  }
  else {
    uVar2 = param_1 & 0xff;
  }
  sVar6 = (uVar5 & 0xfeff | ((uVar5 & 0x100) >> 8 ^ param_1 >> 0xf) << 8) +
          (param_1 & 0x7fff | param_1 << 0xf) + (param_1 & 0xffc3 | 0x55) + param_1 + 2 +
          (param_1 >> param_1 | param_1 << 0x10 - param_1) + uVar2;
  if ((param_1 & 0x2000) == 0) {
    uVar1 = uVar1 + (PSW & 0x1f);
    uVar5 = (uVar1 * 2 | uVar1 >> 0xf) + (PSW & 0x1f);
    uVar5 = (uVar5 * 2 | uVar5 >> 0xf) + (PSW & 0x1f);
    uVar5 = (uVar5 * 2 | uVar5 >> 0xf) + (PSW & 0x19);
    uVar5 = uVar5 * 2 | uVar5 >> 0xf;
    sVar6 = sVar6 + ((param_1 << 8 | param_1 >> 8) - param_1) + (ushort)(byte)(bVar3 + bVar4) * 8 +
            (ushort)(bVar3 | bVar4) + (param_1 >> 8);
  }
  else {
    uVar1 = uVar1 + (PSW & 0x1f);
    uVar5 = (uVar1 * 2 | uVar1 >> 0xf) + (PSW & 0x1f);
    uVar5 = (uVar5 * 2 | uVar5 >> 0xf) + (PSW & 0x1f);
    uVar5 = (uVar5 * 2 | uVar5 >> 0xf) + (PSW & 0x19);
    uVar5 = uVar5 * 2 | uVar5 >> 0xf;
    sVar6 = sVar6 + ((param_1 << 8 | param_1 >> 8) - param_1) + (ushort)(byte)(bVar3 + bVar4) * 8 +
            (ushort)(bVar3 | bVar4) + (ushort)bVar4;
    DAT_00e7ca = param_1;
    DAT_00fc22 = param_1;
  }
  return sVar6 + uVar5;
}


/* ---- disassembly ----
09a676  mov r4,r12
09a678  mov r13,0xff1c
09a67c  mov r14,0xff1c
09a680  mov r3,r12
09a682  mulu r3,r12
09a684  mov r1,0xff10
09a688  and r1,#0x1f
09a68c  add r14,r1
09a68e  rol r14,#0x1
09a690  add r13,0xfe0c
09a694  add r13,0xfe0e
09a698  mov r1,0xff1c
09a69c  mov r3,r12
09a69e  movb RL1,RL3
09a6a0  negb RL1
09a6a2  mov r3,0xff10
09a6a6  and r3,#0x1f
09a6aa  add r14,r3
09a6ac  rol r14,#0x1
09a6ae  add r13,r1
09a6b0  mov r3,r12
09a6b2  movb RL1,RH3
09a6b4  movb RH1,RL3
09a6b6  mov 0xfe0e,r1
09a6ba  divu r12
09a6bc  mov r1,0xff10
09a6c0  and r1,#0x1f
09a6c4  add r14,r1
09a6c6  rol r14,#0x1
09a6c8  jb r1.0x2,0x09a6d4
09a6cc  add r13,0xfe0c
09a6d0  add r13,0xfe0e
09a6d4  LAB_09a6d4: bxor r13.0x8,r12.0xf
09a6d8  mov r3,0xff10
09a6dc  and r3,#0x1f
09a6e0  add r14,r3
09a6e2  rol r14,#0x1
09a6e4  mov r1,r12
09a6e6  bmov r1.0xf,r12.0x0
09a6ea  mov r3,0xff10
09a6ee  and r3,#0x1f
09a6f2  add r14,r3
09a6f4  rol r14,#0x1
09a6f6  add r13,r1
09a6f8  mov r1,r12
09a6fa  atomic #0x1
09a6fc  bfldl r1,#0x3c,#0x55
09a700  mov r3,0xff10
09a704  and r3,#0x1f
09a708  add r14,r3
09a70a  rol r14,#0x1
09a70c  add r13,r1
09a70e  mov r1,r12
09a710  bmov r1.0xc,r12.0x7
09a714  mov 0xe7ca,r1
09a718  mov r1,r12
09a71a  cmpi2 r1,0xe7ca
09a71e  mov r3,0xff10
09a722  and r3,#0x1f
09a726  add r14,r3
09a728  rol r14,#0x1
09a72a  add r13,r1
09a72c  mov r3,r12
09a72e  mov r1,r12
09a730  ror r1,r3
09a732  mov r3,0xff10
09a736  and r3,#0x1f
09a73a  add r14,r3
09a73c  rol r14,#0x1
09a73e  add r13,r1
09a740  mov r1,0xff1c
09a744  mov r3,r12
09a746  jb r12.0x0,0x09a750
09a74a  movb RH1,RH3
09a74c  jmps 0x09a752
09a750  LAB_09a750: movb RL1,RL3
09a752  LAB_09a752: add r13,r1
09a754  jb r12.0xd,0x09a7b4
09a758  mov r1,r12
09a75a  rol r1,#0x8
09a75c  sub r1,r12
09a75e  mov r3,0xff10
09a762  and r3,#0x1f
09a766  add r14,r3
09a768  rol r14,#0x1
09a76a  add r13,r1
09a76c  mov r1,0xff1c
09a770  mov r3,r12
09a772  movb RL1,RL3
09a774  addb RL1,RH3
09a776  mov r3,0xff10
09a77a  and r3,#0x1f
09a77e  add r14,r3
09a780  rol r14,#0x1
09a782  shl r1,#0x3
09a784  add r13,r1
09a786  mov r1,0xff1c
09a78a  mov r3,r12
09a78c  movb RL1,RL3
09a78e  orb RL1,RH3
09a790  mov r3,0xff10
09a794  and r3,#0x1f
09a798  add r14,r3
09a79a  rol r14,#0x1
09a79c  add r13,r1
09a79e  mov r1,r12
09a7a0  mov r3,r12
09a7a2  movbz r1,RH3
09a7a4  mov r3,0xff10
09a7a8  and r3,#0x19
09a7ac  add r14,r3
09a7ae  rol r14,#0x1
09a7b0  add r13,r1
09a7b2  jmpr cc_UC,0x09a824
09a7b4  LAB_09a7b4: mov r1,r12
09a7b6  rol r1,#0x8
09a7b8  mov 0xe7ca,r12
09a7bc  sub r1,0xe7ca
09a7c0  mov r3,0xff10
09a7c4  and r3,#0x1f
09a7c8  add r14,r3
09a7ca  rol r14,#0x1
09a7cc  add r13,r1
09a7ce  mov r1,0xff1c
09a7d2  mov r3,r12
09a7d4  movb RL1,RL3
09a7d6  mov 0xfc22,r12
09a7da  addb RL1,0xfc23
09a7de  mov r3,0xff10
09a7e2  and r3,#0x1f
09a7e6  add r14,r3
09a7e8  rol r14,#0x1
09a7ea  shl r1,#0x3
09a7ec  add r13,r1
09a7ee  mov r1,0xff1c
09a7f2  mov r3,r12
09a7f4  movb RL1,RL3
09a7f6  mov 0xe7ca,r12
09a7fa  orb RL1,0xe7cb
09a7fe  mov r3,0xff10
09a802  and r3,#0x1f
09a806  add r14,r3
09a808  rol r14,#0x1
09a80a  add r13,r1
09a80c  mov r1,r12
09a80e  mov 0xfc22,r12
09a812  movbz r1,0xfc23
09a816  mov r3,0xff10
09a81a  and r3,#0x19
09a81e  add r14,r3
09a820  rol r14,#0x1
09a822  add r13,r1
09a824  LAB_09a824: mov r4,r13
09a826  add r4,r14
09a828  rets
*/
