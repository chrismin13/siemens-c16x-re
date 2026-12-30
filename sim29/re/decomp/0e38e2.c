// can2_hw_request @ 0e38e2  (434 bytes)

/* CAN2 controller driver state machine (state 0xE516: 0 off, 0x20 on, 0x30 bus-off): code 0
   dispatches ISR flags (0x0A rx, 0x0B tx, 0x0C/0x0D err) & re-raises event bit 8; 0x1A start, 0x1B
   stop, 0x12/0x13 tx, 0x19 reinit, 0x1C status (S75 09ba44) */

undefined1 can2_hw_request(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 unaff_RL6;
  char cVar7;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  cVar7 = cVar1;
  if (cVar1 == '\0') {
    uVar2 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 4) != 0) {
      cVar7 = '\f';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 2) != 0) {
      cVar7 = '\n';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 1) != 0) {
      cVar7 = '\v';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 8) != 0) {
      cVar7 = '\r';
    }
  }
  sVar3 = v_can2_hw_state;
  if (sVar3 == 0) {
    if (cVar7 == '\x1a') {
      v_can2_hw_state = 0x20;
      can2_hw_start();
    }
    else {
      cVar7 = DAT_00e3f9;
      DAT_00e3f9 = cVar7 + '\x01';
    }
  }
  else if (sVar3 == 0x20) {
    if (cVar7 == '\x1b') {
      v_can2_hw_state = 0;
      can2_hw_offline(param_1);
    }
    else if (cVar7 == '\x12') {
      unaff_RL6 = can2_hw_tx_direct(param_1);
    }
    else if (cVar7 == '\x13') {
      unaff_RL6 = can2_hw_tx_queued(param_1);
    }
    else if (cVar7 == '\x1c') {
      unaff_RL6 = can2_hw_bus_status(param_1);
    }
    else if (cVar7 == '\v') {
      unaff_RL6 = can2_hw_tx_ind(param_1);
    }
    else if (cVar7 == '\n') {
      unaff_RL6 = can2_hw_rx_ind(param_1);
    }
    else if (cVar7 == '\f') {
      v_can2_hw_state = 0x30;
      unaff_RL6 = can2_err_indication(param_1);
    }
    else if (cVar7 == '\r') {
      uVar2 = CC11IC;
      CC11IC = uVar2 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xf7;
      uVar2 = CC11IC;
      CC11IC = uVar2 | 0x40;
    }
    else {
      cVar7 = DAT_00e3f9;
      DAT_00e3f9 = cVar7 + '\x01';
    }
  }
  else if (sVar3 == 0x30) {
    if (cVar7 == '\x1b') {
      v_can2_hw_state = 0;
      can2_hw_offline(param_1);
    }
    else if (cVar7 == '\x19') {
      can2_hw_init();
    }
    else if (cVar7 == '\x1c') {
      unaff_RL6 = can2_hw_bus_status(param_1);
    }
    else if (cVar7 == '\r') {
      v_can2_hw_state = 0x20;
      unaff_RL6 = can2_err_indication(param_1);
    }
    else if (cVar7 == '\f') {
      uVar2 = CC11IC;
      CC11IC = uVar2 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0xfb;
      uVar2 = CC11IC;
      CC11IC = uVar2 | 0x40;
    }
    else {
      cVar7 = DAT_00e3f9;
      DAT_00e3f9 = cVar7 + '\x01';
    }
  }
  else {
    cVar7 = DAT_00e3f9;
    DAT_00e3f9 = cVar7 + '\x01';
  }
  if ((cVar1 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) != '\0')) {
    uVar5 = v_sched_evt_ovf;
    uVar2 = v_os_event_pend;
    uVar6 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar6 & 0xfeff | uVar5 & 0x100 | uVar2 & 0x100;
    uVar4 = v_os_event_pend;
    uVar5 = v_sched_evt_en;
    uVar2 = v_os_event_pend;
    v_os_event_pend = uVar2 & 0xfeff | uVar5 & 0x100;
  }
  return unaff_RL6;
}


/* ---- disassembly ----
0e38e2  mov [-r0],r9
0e38e4  mov [-r0],r8
0e38e6  mov [-r0],r7
0e38e8  mov [-r0],r6
0e38ea  mov r9,r12
0e38ec  movb RL4,[r9]
0e38ee  mov r8,r4
0e38f0  movb RL7,RL4
0e38f2  mov r4,r8
0e38f4  cmpb RL4,#0x0
0e38f6  jmpr cc_NE,0x0e392e
0e38f8  mov r1,r9
0e38fa  add r1,#0x2
0e38fc  movb RL4,[r1]
0e38fe  movbz r4,RL4
0e3900  and r4,#0x4
0e3902  cmp r4,#0x0
0e3904  jmpr cc_EQ,0x0e3908
0e3906  movb RL7,#0xc
0e3908  LAB_0e3908: movb RL4,[r1]
0e390a  movbz r4,RL4
0e390c  and r4,#0x2
0e390e  cmp r4,#0x0
0e3910  jmpr cc_EQ,0x0e3914
0e3912  movb RL7,#0xa
0e3914  LAB_0e3914: movb RL4,[r1]
0e3916  movbz r4,RL4
0e3918  and r4,#0x1
0e391a  cmp r4,#0x0
0e391c  jmpr cc_EQ,0x0e3920
0e391e  movb RL7,#0xb
0e3920  LAB_0e3920: movb RL4,[r1]
0e3922  movbz r4,RL4
0e3924  and r4,#0x8
0e3928  cmp r4,#0x0
0e392a  jmpr cc_EQ,0x0e392e
0e392c  movb RL7,#0xd
0e392e  LAB_0e392e: mov r4,0xe516
0e3932  cmp r4,#0x0
0e3934  jmpr cc_EQ,0x0e3946
0e3936  cmp r4,#0x20
0e393a  jmpr cc_EQ,0x0e3964
0e393c  cmp r4,#0x30
0e3940  jmpr cc_EQ,0x0e3a04
0e3942  jmpa cc_UC,0x0e3a6e
0e3946  LAB_0e3946: cmpb RL7,#0x1a
0e394a  jmpr cc_NE,0x0e395c
0e394c  mov r4,#0x20
0e3950  mov 0xe516,r4
0e3954  calls 0x0e3530
0e3958  jmpa cc_UC,0x0e3a72
0e395c  LAB_0e395c: subb 0xe3f9,0xff1e
0e3960  jmpa cc_UC,0x0e3a72
0e3964  LAB_0e3964: cmpb RL7,#0x1b
0e3968  jmpr cc_EQ,0x0e3996
0e396a  cmpb RL7,#0x12
0e396e  jmpr cc_EQ,0x0e39a4
0e3970  cmpb RL7,#0x13
0e3974  jmpr cc_EQ,0x0e39ae
0e3976  cmpb RL7,#0x1c
0e397a  jmpr cc_EQ,0x0e39b8
0e397c  cmpb RL7,#0xb
0e3980  jmpr cc_EQ,0x0e39c2
0e3982  cmpb RL7,#0xa
0e3986  jmpr cc_EQ,0x0e39cc
0e3988  cmpb RL7,#0xc
0e398c  jmpr cc_EQ,0x0e39d6
0e398e  cmpb RL7,#0xd
0e3992  jmpr cc_EQ,0x0e39e8
0e3994  jmpr cc_UC,0x0e39fe
0e3996  LAB_0e3996: mov 0xe516,0xff1c
0e399a  mov r12,r9
0e399c  calls 0x0e3666
0e39a0  jmpa cc_UC,0x0e3a72
0e39a4  LAB_0e39a4: mov r12,r9
0e39a6  calls 0x0e3678
0e39aa  movb RL6,RL4
0e39ac  jmpr cc_UC,0x0e3a72
0e39ae  LAB_0e39ae: mov r12,r9
0e39b0  calls 0x0e36a8
0e39b4  movb RL6,RL4
0e39b6  jmpr cc_UC,0x0e3a72
0e39b8  LAB_0e39b8: mov r12,r9
0e39ba  calls 0x0e373a
0e39be  movb RL6,RL4
0e39c0  jmpr cc_UC,0x0e3a72
0e39c2  LAB_0e39c2: mov r12,r9
0e39c4  calls 0x0e377e
0e39c8  movb RL6,RL4
0e39ca  jmpr cc_UC,0x0e3a72
0e39cc  LAB_0e39cc: mov r12,r9
0e39ce  calls 0x0e37d4
0e39d2  movb RL6,RL4
0e39d4  jmpr cc_UC,0x0e3a72
0e39d6  LAB_0e39d6: mov r4,#0x30
0e39da  mov 0xe516,r4
0e39de  mov r12,r9
0e39e0  calls 0x0e3880
0e39e4  movb RL6,RL4
0e39e6  jmpr cc_UC,0x0e3a72
0e39e8  LAB_0e39e8: extr #0x1
0e39ea  bclr 0xff8e.0x6
0e39ec  mov r4,r9
0e39ee  add r4,#0x2
0e39f0  movb RL5,[r4]
0e39f2  andb RL5,#0xf7
0e39f6  movb [r4],RL5
0e39f8  extr #0x1
0e39fa  bset 0xff8e.0x6
0e39fc  jmpr cc_UC,0x0e3a72
0e39fe  LAB_0e39fe: subb 0xe3f9,0xff1e
0e3a02  jmpr cc_UC,0x0e3a72
0e3a04  LAB_0e3a04: cmpb RL7,#0x1b
0e3a08  jmpr cc_EQ,0x0e3a24
0e3a0a  cmpb RL7,#0x19
0e3a0e  jmpr cc_EQ,0x0e3a30
0e3a10  cmpb RL7,#0x1c
0e3a14  jmpr cc_EQ,0x0e3a36
0e3a16  cmpb RL7,#0xd
0e3a1a  jmpr cc_EQ,0x0e3a40
0e3a1c  cmpb RL7,#0xc
0e3a20  jmpr cc_EQ,0x0e3a52
0e3a22  jmpr cc_UC,0x0e3a68
0e3a24  LAB_0e3a24: mov 0xe516,0xff1c
0e3a28  mov r12,r9
0e3a2a  calls 0x0e3666
0e3a2e  jmpr cc_UC,0x0e3a72
0e3a30  LAB_0e3a30: calls 0x0e3542
0e3a34  jmpr cc_UC,0x0e3a72
0e3a36  LAB_0e3a36: mov r12,r9
0e3a38  calls 0x0e373a
0e3a3c  movb RL6,RL4
0e3a3e  jmpr cc_UC,0x0e3a72
0e3a40  LAB_0e3a40: mov r4,#0x20
0e3a44  mov 0xe516,r4
0e3a48  mov r12,r9
0e3a4a  calls 0x0e3880
0e3a4e  movb RL6,RL4
0e3a50  jmpr cc_UC,0x0e3a72
0e3a52  LAB_0e3a52: extr #0x1
0e3a54  bclr 0xff8e.0x6
0e3a56  mov r4,r9
0e3a58  add r4,#0x2
0e3a5a  movb RL5,[r4]
0e3a5c  andb RL5,#0xfb
0e3a60  movb [r4],RL5
0e3a62  extr #0x1
0e3a64  bset 0xff8e.0x6
0e3a66  jmpr cc_UC,0x0e3a72
0e3a68  LAB_0e3a68: subb 0xe3f9,0xff1e
0e3a6c  jmpr cc_UC,0x0e3a72
0e3a6e  LAB_0e3a6e: subb 0xe3f9,0xff1e
0e3a72  LAB_0e3a72: mov r4,r8
0e3a74  cmpb RL4,#0x0
0e3a76  jmpr cc_NE,0x0e3a88
0e3a78  movb RL4,[r9+#0x2]
0e3a7c  cmpb RL4,#0x0
0e3a7e  jmpr cc_EQ,0x0e3a88
0e3a80  bor 0xfd04.0x8,0xfd00.0x8
0e3a84  bmov 0xfd00.0x8,0xfd02.0x8
0e3a88  LAB_0e3a88: movb RL4,RL6
0e3a8a  mov r6,[r0+]
0e3a8c  mov r7,[r0+]
0e3a8e  mov r8,[r0+]
0e3a90  mov r9,[r0+]
0e3a92  rets
*/
