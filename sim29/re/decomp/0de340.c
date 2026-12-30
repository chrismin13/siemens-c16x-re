// diag_ram_dl_write @ 0de340  (108 bytes)

/* KWP flash-loader RAM writer: copies R15 bytes from [R14] into external RAM 0x202000..0x208000
   using ADDRSEL2=0x2003 with IEN masked */

undefined4 diag_ram_dl_write(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  undefined1 uVar7;
  byte bVar8;
  
  uVar7 = 0;
  uVar5 = param_1 + 0xe000;
  sVar6 = (param_2 - 0x20) - (ushort)(param_1 < 0x2000);
  if (0x1f < param_2 && (param_2 != 0x20 || param_1 >= 0x2000)) {
    uVar2 = param_4 + param_1;
    uVar3 = param_2 + CARRY2(param_4,param_1);
    uVar5 = uVar2 + 0x8000;
    sVar6 = (uVar3 - 0x20) - (ushort)(uVar2 < 0x8000);
    if (sVar6 == 0 && uVar5 == 0 || (uVar3 < 0x20 || uVar3 == 0x20 && uVar2 < 0x8000)) {
      for (bVar8 = 0; uVar5 = (ushort)bVar8, uVar5 < param_4; bVar8 = bVar8 + 1) {
        uVar4 = ADDRSEL2;
        uVar5 = PSW;
        PSW = uVar5 & 0xf7ff;
        ADDRSEL2 = 0x2003;
        *(undefined1 *)((uint3)param_1 + (uint3)param_2 * 0x10000) =
             *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000);
        ADDRSEL2 = uVar4;
        uVar5 = PSW;
        PSW = uVar5 | 0x800;
        param_3 = param_3 + 1;
        bVar1 = 0xfffe < param_1;
        param_1 = param_1 + 1;
        param_2 = param_2 + bVar1;
      }
      goto LAB_0de3a0;
    }
  }
  uVar7 = 1;
LAB_0de3a0:
  return CONCAT22(sVar6,CONCAT11((char)(uVar5 >> 8),uVar7));
}


/* ---- disassembly ----
0de340  mov [-r0],r9
0de342  mov [-r0],r8
0de344  mov [-r0],r7
0de346  mov [-r0],r6
0de348  movb RL7,#0x0
0de34a  mov r2,r12
0de34c  mov r3,r13
0de34e  mov r4,r2
0de350  mov r5,r3
0de352  sub r4,#0x2000
0de356  subc r5,#0x20
0de35a  jmpr cc_C,0x0de39e
0de35c  mov r4,r15
0de35e  mov r5,#0x0
0de360  add r4,r2
0de362  addc r5,r3
0de364  sub r4,#0x8000
0de368  subc r5,#0x20
0de36c  jmpr cc_UGT,0x0de39e
0de36e  mov r8,#0x0
0de370  jmpr cc_UC,0x0de394
0de372  LAB_0de372: movb RL6,[r14]
0de374  mov r9,0xfe1a
0de378  bclr 0xff10.0xb
0de37a  mov 0xfe1a,#0x2003
0de37e  exts r13, #0x1
0de380  movb [r12],RL6
0de382  mov 0xfe1a,r9
0de386  bset 0xff10.0xb
0de388  mov r4,r8
0de38a  addb RL4,#0x1
0de38c  mov r8,r4
0de38e  add r14,#0x1
0de390  add r12,#0x1
0de392  addc r13,#0x0
0de394  LAB_0de394: mov r4,r8
0de396  movbz r4,RL4
0de398  cmp r4,r15
0de39a  jmpr cc_C,0x0de372
0de39c  jmpr cc_UC,0x0de3a0
0de39e  LAB_0de39e: movb RL7,#0x1
0de3a0  LAB_0de3a0: movb RL4,RL7
0de3a2  mov r6,[r0+]
0de3a4  mov r7,[r0+]
0de3a6  mov r8,[r0+]
0de3a8  mov r9,[r0+]
0de3aa  rets
*/
