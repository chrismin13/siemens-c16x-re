// cam_active_fault_stub @ 0bbe38  (50 bytes)

/* Active-test diagnostic fault helper stub called by cam_ctrl_track_diag (0bb85e) */

void cam_active_fault_stub(ushort param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if ((param_1 & 0x10) == 0) {
    uVar1 = v_cam_struct_ptr;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
0bbe38  mov [-r0],r6
0bbe3a  mov r4,r12
0bbe3c  movbz r4,RL4
0bbe3e  and r4,#0x10
0bbe42  cmp r4,#0x0
0bbe44  jmpr cc_EQ,0x0bbe58
0bbe46  mov r4,r12
0bbe48  movbz r4,RL4
0bbe4a  and r4,#0x1
0bbe4c  cmp r4,#0x0
0bbe4e  jmpr cc_EQ,0x0bbe54
0bbe50  movb RL6,#0x1
0bbe52  jmpr cc_UC,0x0bbe60
0bbe54  LAB_0bbe54: movb RL6,#0x0
0bbe56  jmpr cc_UC,0x0bbe60
0bbe58  LAB_0bbe58: mov r4,0xcdac
0bbe5c  movb RL6,[r4+#0xe5]
0bbe60  LAB_0bbe60: cmpb RL6,#0x0
0bbe62  bmovn 0xff10.0x6,0xff10.0x3
0bbe66  mov r6,[r0+]
0bbe68  rets
*/
