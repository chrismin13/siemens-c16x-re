// cam_ex_sol_fault_rep @ 0bb492  (138 bytes)

/* Reports exhaust VVT solenoid electrical fault id 0x6F (P0013) via 0ae28c (S75 twin 0be85e) */

ushort cam_ex_sol_fault_rep(ushort param_1)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  sVar1 = (short)(param_1 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092772 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092772 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092772 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((param_1 & 0xf) != 0)))) {
    obd_fault_report_deb(0x6f,param_1 & 0xff,DAT_0f173f,DAT_0f1795,1);
    uVar2 = PSW;
  }
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092772 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0bb492  mov [-r0],r6
0bb494  mov r6,r12
0bb496  movbz r4,RL6
0bb498  and r4,#0x10
0bb49c  ashr r4,#0x4
0bb49e  mov r5,0x6772
0bb4a2  and r4,#0x1
0bb4a4  shl r4,#0x4
0bb4a6  mov r2,[r5]
0bb4a8  and r2,#0xffef
0bb4ac  or r2,r4
0bb4ae  shr r4,#0x4
0bb4b0  mov [r5],r2
0bb4b2  cmp r4,#0x0
0bb4b4  jmpr cc_EQ,0x0bb4f6
0bb4b6  jmpr cc_UC,0x0bb4b8
0bb4b8  LAB_0bb4b8: mov r4,0x6772
0bb4bc  mov r5,[r4]
0bb4be  jnb r5.0x9,0x0bb4d4
0bb4c2  jmpr cc_UC,0x0bb4c4
0bb4c4  LAB_0bb4c4: movbz r4,RL6
0bb4c6  and r4,#0xf
0bb4ca  cmp r4,#0x0
0bb4cc  jmpr cc_NE,0x0bb4d4
0bb4ce  jmpr cc_UC,0x0bb4d0
0bb4d0  LAB_0bb4d0: movb RL4,#0x0
0bb4d2  jmpr cc_UC,0x0bb4f2
0bb4d4  LAB_0bb4d4: mov r4,#0x1
0bb4d6  mov [-r0],r4
0bb4d8  mov r12,#0x6f
0bb4dc  movbz r13,RL6
0bb4de  movbz r14,0x173f
0bb4e2  movbz r15,0x1795
0bb4e6  calls 0x0ae28c
0bb4ea  add r0,#0x2
0bb4ec  movb RL4,#0x0
0bb4ee  bmov r4.0x0,0xff10.0x6
0bb4f2  LAB_0bb4f2: movbs r4,RL4
0bb4f4  jmpr cc_UC,0x0bb502
0bb4f6  LAB_0bb4f6: mov r4,0x6772
0bb4fa  mov r5,[r4]
0bb4fc  shr r5,#0x8
0bb4fe  and r5,#0x1
0bb500  mov r4,r5
0bb502  LAB_0bb502: cmp r4,#0x0
0bb504  bmovn 0xff10.0x6,0xff10.0x3
0bb508  mov r4,0x6772
0bb50c  mov r5,[r4]
0bb50e  shr r5,#0x8
0bb510  and r5,#0x1
0bb512  cmp r5,#0x0
0bb514  bmovn 0xff10.0x6,0xff10.0x3
0bb518  mov r6,[r0+]
0bb51a  rets
*/
