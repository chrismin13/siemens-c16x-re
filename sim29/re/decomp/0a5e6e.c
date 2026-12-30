// can_rx_190_ipc_status @ 0a5e6e  (180 bytes)

/* CAN1 RX 0x190 (api[0]): unpacks IPC/BCM flags (0xC946 bits 1/2/3/6), 10-bit value 0xC94C, and
   alive counter 0xE0A6 (mod 16); triggers can_diag_190_alive 0a71a4 */

void can_rx_190_ipc_status(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  uVar4 = v_sys_cfg_flags;
  if ((uVar4 & 0x400) == 0) {
    uVar1 = DAT_00c938;
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar4 & 0xfffd | ((uVar6 & 0x40) >> 6) << 1;
    bVar2 = DAT_00c938;
    bVar3 = DAT_00c939;
    DAT_00c94c = (bVar2 & 3) << 8 | (ushort)bVar3;
    uVar1 = DAT_00c93a;
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar4 & 0xffbf | uVar6 & 0x40;
    uVar1 = DAT_00c93a;
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar4 & 0xfff7 | ((uVar6 & 0x40) >> 6) << 3;
    bVar2 = DAT_00c93d;
    DAT_00e0a6 = bVar2 & 0xf;
    uVar4 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar4 | 4;
  }
  can_diag_190_alive();
  return;
}


/* ---- disassembly ----
0a5e6e  mov [-r0],r9
0a5e70  mov [-r0],r8
0a5e72  jb 0xfdf4.0xa,0x0a5f18
0a5e76  movbz r4,0xc938
0a5e7a  and r4,#0x80
0a5e7e  cmp r4,#0x0
0a5e80  bmovn 0xff10.0x6,0xff10.0x3
0a5e84  bmov r9.0x0,0xff10.0x6
0a5e88  mov r4,#0x0
0a5e8a  bmov r4.0x0,r9.0x0
0a5e8e  and r4,#0x1
0a5e90  shl r4,#0x1
0a5e92  mov r5,0xc946
0a5e96  and r5,#0xfffd
0a5e9a  or r5,r4
0a5e9c  mov 0xc946,r5
0a5ea0  movbz r8,0xc938
0a5ea4  and r8,#0x3
0a5ea6  shl r8,#0x8
0a5ea8  movbz r4,0xc939
0a5eac  or r8,r4
0a5eae  mov 0xc94c,r8
0a5eb2  movbz r4,0xc93a
0a5eb6  and r4,#0x10
0a5eba  cmp r4,#0x0
0a5ebc  bmovn 0xff10.0x6,0xff10.0x3
0a5ec0  bmov r9.0x0,0xff10.0x6
0a5ec4  mov r4,#0x0
0a5ec6  bmov r4.0x0,r9.0x0
0a5eca  and r4,#0x1
0a5ecc  shl r4,#0x6
0a5ece  mov r2,0xc946
0a5ed2  and r2,#0xffbf
0a5ed6  or r2,r4
0a5ed8  mov 0xc946,r2
0a5edc  movbz r4,0xc93a
0a5ee0  and r4,#0x40
0a5ee4  cmp r4,#0x0
0a5ee6  bmovn 0xff10.0x6,0xff10.0x3
0a5eea  bmov r9.0x0,0xff10.0x6
0a5eee  mov r4,#0x0
0a5ef0  bmov r4.0x0,r9.0x0
0a5ef4  and r4,#0x1
0a5ef6  shl r4,#0x3
0a5ef8  mov r5,0xc946
0a5efc  and r5,#0xfff7
0a5f00  or r5,r4
0a5f02  mov 0xc946,r5
0a5f06  movb RL4,0xc93d
0a5f0a  andb RL4,#0xf
0a5f0e  movb 0xe0a6,RL4
0a5f12  mov r4,#0x4
0a5f14  or 0xc946,r4
0a5f18  LAB_0a5f18: calls 0x0a71a4
0a5f1c  mov r8,[r0+]
0a5f1e  mov r9,[r0+]
0a5f20  rets
*/
