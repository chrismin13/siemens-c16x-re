// can_rx_220_tcm_fast @ 0a65ec  (246 bytes)

/* CAN1 RX 0x220 (api[7]): unpacks TCM fast torque intervention requests (0xC94E/50/52/54), gear
   ratio 0xC96E, alive counter 0xE09E, and calls can_diag_220_alive 0a726e */

void can_rx_220_tcm_fast(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar1 = v_sys_cfg_flags;
  if ((uVar1 & 0x800) == 0) {
    bVar2 = DAT_00c938;
    bVar4 = DAT_00c939;
    uVar1 = (bVar2 & 0x7f) << 8 | (ushort)bVar4;
    DAT_00c94e = uVar1;
    uVar1 = uVar1 * 0x20;
    uVar6 = lib_s32_to_s16_sat(uVar1 + 0xc000,((bVar2 & 0x7f) >> 3) - (ushort)(uVar1 < 0x4000));
    DAT_00c950 = uVar6;
    uVar3 = DAT_00c938;
    uVar6 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar1 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar1 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
    bVar2 = DAT_00c93a;
    bVar4 = DAT_00c93b;
    DAT_00c952 = (bVar2 & 0x7f) << 8 | (ushort)bVar4;
    uVar3 = DAT_00c93a;
    uVar6 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar1 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar1 & 0xefff | ((uVar5 & 0x40) >> 6) << 0xc;
    bVar2 = DAT_00c93c;
    bVar4 = DAT_00c93d;
    DAT_00c954 = (bVar2 & 0x7f) << 8 | (ushort)bVar4;
    uVar3 = DAT_00c93c;
    uVar6 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar1 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar1 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
    bVar2 = DAT_00c93e;
    bVar4 = DAT_00c93f;
    v_can_tcm_gear_ratio = (bVar2 & 0xf) << 8 | (ushort)bVar4;
  }
  return;
}


/* ---- disassembly ----
0a65ec  mov [-r0],r9
0a65ee  mov [-r0],r8
0a65f0  jb 0xfdf4.0xb,0x0a66dc
0a65f4  movbz r4,0xc938
0a65f8  and r4,#0x7f
0a65fc  shl r4,#0x8
0a65fe  movbz r5,0xc939
0a6602  or r4,r5
0a6604  mov 0xc94e,r4
0a6608  mov r5,#0x0
0a660a  mov r12,r4
0a660c  mov r13,r5
0a660e  mov r2,r12
0a6610  shl r12,#0x5
0a6612  shl r13,#0x5
0a6614  shr r2,#0xb
0a6616  or r13,r2
0a6618  sub r12,#0x4000
0a661c  subc r13,#0x0
0a661e  calls 0x098f22
0a6622  mov 0xc950,r4
0a6626  movbz r5,0xc938
0a662a  and r5,#0x80
0a662e  cmp r5,#0x0
0a6630  bmovn 0xff10.0x6,0xff10.0x3
0a6634  bmov r9.0x0,0xff10.0x6
0a6638  mov r5,#0x0
0a663a  bmov r5.0x0,r9.0x0
0a663e  and r5,#0x1
0a6640  shl r5,#0xa
0a6642  mov r2,0xc946
0a6646  and r2,#0xfbff
0a664a  or r2,r5
0a664c  mov 0xc946,r2
0a6650  movbz r8,0xc93a
0a6654  and r8,#0x7f
0a6658  shl r8,#0x8
0a665a  movbz r5,0xc93b
0a665e  or r8,r5
0a6660  mov 0xc952,r8
0a6664  movbz r5,0xc93a
0a6668  and r5,#0x80
0a666c  cmp r5,#0x0
0a666e  bmovn 0xff10.0x6,0xff10.0x3
0a6672  bmov r9.0x0,0xff10.0x6
0a6676  mov r5,#0x0
0a6678  bmov r5.0x0,r9.0x0
0a667c  and r5,#0x1
0a667e  shl r5,#0xc
0a6680  mov r3,0xc946
0a6684  and r3,#0xefff
0a6688  or r3,r5
0a668a  mov 0xc946,r3
0a668e  movbz r5,0xc93c
0a6692  and r5,#0x7f
0a6696  shl r5,#0x8
0a6698  movbz r2,0xc93d
0a669c  or r5,r2
0a669e  mov 0xc954,r5
0a66a2  movbz r2,0xc93c
0a66a6  and r2,#0x80
0a66aa  cmp r2,#0x0
0a66ac  bmovn 0xff10.0x6,0xff10.0x3
0a66b0  mov r2,#0x0
0a66b2  bmov r2.0x0,0xff10.0x6
0a66b6  and r2,#0x1
0a66b8  shl r2,#0xd
0a66ba  mov r1,0xc946
0a66be  and r1,#0xdfff
0a66c2  or r1,r2
0a66c4  mov 0xc946,r1
0a66c8  movbz r2,0xc93e
0a66cc  and r2,#0xf
0a66d0  shl r2,#0x8
0a66d2  movbz r3,0xc93f
0a66d6  or r2,r3
0a66d8  mov 0xc96e,r2
0a66dc  LAB_0a66dc: mov r8,[r0+]
0a66de  mov r9,[r0+]
0a66e0  rets
*/
