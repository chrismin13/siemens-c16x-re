// cam_in_sol_fault_rep @ 0bb408  (138 bytes)

/* Reports intake VVT solenoid electrical fault id 0x6E (P0010) via 0ae28c (S75 twin 0be822) */

ushort cam_in_sol_fault_rep(ushort param_1)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  sVar1 = (short)(param_1 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092768 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092768 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092768 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((param_1 & 0xf) != 0)))) {
    obd_fault_report_deb(0x6e,param_1 & 0xff,DAT_0f1740,DAT_0f1796,1);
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
  return *(ushort *)((uint3)((ushort)PTR_DAT_092768 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0bb408  mov [-r0],r6
0bb40a  mov r6,r12
0bb40c  movbz r4,RL6
0bb40e  and r4,#0x10
0bb412  ashr r4,#0x4
0bb414  mov r5,0x6768
0bb418  and r4,#0x1
0bb41a  shl r4,#0x4
0bb41c  mov r2,[r5]
0bb41e  and r2,#0xffef
0bb422  or r2,r4
0bb424  shr r4,#0x4
0bb426  mov [r5],r2
0bb428  cmp r4,#0x0
0bb42a  jmpr cc_EQ,0x0bb46c
0bb42c  jmpr cc_UC,0x0bb42e
0bb42e  LAB_0bb42e: mov r4,0x6768
0bb432  mov r5,[r4]
0bb434  jnb r5.0x9,0x0bb44a
0bb438  jmpr cc_UC,0x0bb43a
0bb43a  LAB_0bb43a: movbz r4,RL6
0bb43c  and r4,#0xf
0bb440  cmp r4,#0x0
0bb442  jmpr cc_NE,0x0bb44a
0bb444  jmpr cc_UC,0x0bb446
0bb446  LAB_0bb446: movb RL4,#0x0
0bb448  jmpr cc_UC,0x0bb468
0bb44a  LAB_0bb44a: mov r4,#0x1
0bb44c  mov [-r0],r4
0bb44e  mov r12,#0x6e
0bb452  movbz r13,RL6
0bb454  movbz r14,0x1740
0bb458  movbz r15,0x1796
0bb45c  calls 0x0ae28c
0bb460  add r0,#0x2
0bb462  movb RL4,#0x0
0bb464  bmov r4.0x0,0xff10.0x6
0bb468  LAB_0bb468: movbs r4,RL4
0bb46a  jmpr cc_UC,0x0bb478
0bb46c  LAB_0bb46c: mov r4,0x6768
0bb470  mov r5,[r4]
0bb472  shr r5,#0x8
0bb474  and r5,#0x1
0bb476  mov r4,r5
0bb478  LAB_0bb478: cmp r4,#0x0
0bb47a  bmovn 0xff10.0x6,0xff10.0x3
0bb47e  mov r4,0x6768
0bb482  mov r5,[r4]
0bb484  shr r5,#0x8
0bb486  and r5,#0x1
0bb488  cmp r5,#0x0
0bb48a  bmovn 0xff10.0x6,0xff10.0x3
0bb48e  mov r6,[r0+]
0bb490  rets
*/
