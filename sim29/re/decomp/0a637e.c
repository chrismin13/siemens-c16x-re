// can_rx_211_esp_tq @ 0a637e  (358 bytes)

/* CAN1 RX 0x211 (api[5]): unpacks ESP/ABS torque intervention request 0xC95E, TCS/MSR/ESP request
   bits (0xC946.11, 0xC966.4/.5/.6), and alive counter 0xE0BA */

void can_rx_211_esp_tq(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  char cVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  
  uVar4 = v_sys_cfg_flags;
  if ((uVar4 & 0x200) == 0) {
    uVar1 = DAT_00c938;
    uVar2 = DAT_00c939;
    v_can_esp_tq_req = CONCAT11(uVar1,uVar2);
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar4 & 0xf7ff | ((uVar6 & 0x40) >> 6) << 0xb;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar4 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar8 = PSW;
    uVar4 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar4 = PSW;
    uVar10 = PSW;
    PSW = uVar10 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar10 = PSW;
    uVar4 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar4 = PSW;
    uVar12 = PSW;
    PSW = uVar12 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar12 = PSW;
    cVar3 = DAT_00c93f;
    uVar4 = v_can_rx_flags_a;
    if ((uVar4 & 0x200) != 0) {
      uVar4 = v_can_tx_flags;
      if (((((uVar4 & 0x10) == 0) && (uVar4 = v_can_tx_flags, (uVar4 & 0x20) == 0)) ||
          ((uVar6 & 0x40) == 0)) || (((uVar8 & 0x40) != 0 || ((uVar7 & 0x40) == 0)))) {
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf;
      }
      else {
        uVar4 = PSW;
        PSW = uVar4 | 0x40;
      }
      uVar6 = PSW;
      uVar4 = v_can_tx_flags;
      if ((((uVar4 & 0x40) == 0) || ((uVar9 & 0x40) == 0)) ||
         (((uVar11 & 0x40) != 0 || ((uVar10 & 0x40) == 0)))) {
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf;
      }
      else {
        uVar4 = PSW;
        PSW = uVar4 | 0x40;
      }
      uVar4 = PSW;
      if (((((uVar6 & 0x40) == 0) && ((uVar4 & 0x40) == 0)) || ((uVar12 & 0x40) != 0)) ||
         ((cVar5 = DAT_00e0ba, cVar5 != '\x02' || (cVar5 = DAT_00e0b9, cVar3 == cVar5)))) {
        uVar4 = v_can_rx_flags_b;
        v_can_rx_flags_b = uVar4 & 0xfdff;
        uVar4 = v_can_rx_flags_b;
        v_can_rx_flags_b = uVar4 & 0xfeff;
      }
      else {
        uVar4 = v_can_rx_flags_b;
        v_can_rx_flags_b = uVar4 | 0x200;
        uVar4 = v_can_rx_flags_b;
        v_can_rx_flags_b = uVar4 | 0x100;
      }
    }
    DAT_00e0b9 = cVar3;
  }
  return;
}


/* ---- disassembly ----
0a637e  mov [-r0],r9
0a6380  mov [-r0],r6
0a6382  jnb 0xfdf4.0x9,0x0a638a
0a6386  jmpa cc_UC,0x0a64de
0a638a  LAB_0a638a: movb RL4,0xc938
0a638e  movbz r4,RL4
0a6390  shl r4,#0x8
0a6392  movb RL5,0xc939
0a6396  movbz r5,RL5
0a6398  or r4,r5
0a639a  mov 0xc95e,r4
0a639e  movbz r5,0xc93a
0a63a2  and r5,#0x80
0a63a6  cmp r5,#0x0
0a63a8  bmovn 0xff10.0x6,0xff10.0x3
0a63ac  mov r5,#0x0
0a63ae  bmov r5.0x0,0xff10.0x6
0a63b2  and r5,#0x1
0a63b4  shl r5,#0xb
0a63b6  mov r2,0xc946
0a63ba  and r2,#0xf7ff
0a63be  or r2,r5
0a63c0  mov 0xc946,r2
0a63c4  movbz r5,0xc93d
0a63c8  and r5,#0x40
0a63cc  cmp r5,#0x0
0a63ce  bmovn 0xff10.0x6,0xff10.0x3
0a63d2  bmov r9.0x2,0xff10.0x6
0a63d6  movbz r5,0xc93d
0a63da  and r5,#0x20
0a63de  cmp r5,#0x0
0a63e0  bmovn 0xff10.0x6,0xff10.0x3
0a63e4  bmov r9.0x3,0xff10.0x6
0a63e8  movbz r5,0xc93d
0a63ec  and r5,#0x10
0a63f0  cmp r5,#0x0
0a63f2  bmovn 0xff10.0x6,0xff10.0x3
0a63f6  bmov r9.0x4,0xff10.0x6
0a63fa  movbz r5,0xc93d
0a63fe  and r5,#0x8
0a6402  cmp r5,#0x0
0a6404  bmovn 0xff10.0x6,0xff10.0x3
0a6408  bmov r9.0x5,0xff10.0x6
0a640c  movbz r5,0xc93d
0a6410  and r5,#0x2
0a6412  cmp r5,#0x0
0a6414  bmovn 0xff10.0x6,0xff10.0x3
0a6418  bmov r9.0x6,0xff10.0x6
0a641c  movbz r5,0xc93d
0a6420  and r5,#0x1
0a6422  cmp r5,#0x0
0a6424  bmovn 0xff10.0x6,0xff10.0x3
0a6428  bmov r9.0x7,0xff10.0x6
0a642c  movbz r5,0xc93e
0a6430  and r5,#0x1
0a6432  cmp r5,#0x0
0a6434  bmovn 0xff10.0x6,0xff10.0x3
0a6438  bmov r9.0x8,0xff10.0x6
0a643c  movb RL6,0xc93f
0a6440  mov r5,0xc946
0a6444  jnb r5.0x9,0x0a64da
0a6448  mov r3,0xc966
0a644c  jb r3.0x4,0x0a645c
0a6450  jmpr cc_UC,0x0a6452
0a6452  LAB_0a6452: mov r4,0xc966
0a6456  jb r4.0x5,0x0a645c
0a645a  jmpr cc_UC,0x0a6472
0a645c  LAB_0a645c: jb r9.0x2,0x0a6462
0a6460  jmpr cc_UC,0x0a6472
0a6462  LAB_0a6462: jb r9.0x4,0x0a6472
0a6466  jmpr cc_UC,0x0a6468
0a6468  LAB_0a6468: jnb r9.0x3,0x0a6472
0a646c  jmpr cc_UC,0x0a646e
0a646e  LAB_0a646e: bset 0xff10.0x6
0a6470  jmpr cc_UC,0x0a6474
0a6472  LAB_0a6472: bclr 0xff10.0x6
0a6474  LAB_0a6474: bmov r9.0x0,0xff10.0x6
0a6478  mov r4,0xc966
0a647c  jnb r4.0x6,0x0a6498
0a6480  jmpr cc_UC,0x0a6482
0a6482  LAB_0a6482: jb r9.0x5,0x0a6488
0a6486  jmpr cc_UC,0x0a6498
0a6488  LAB_0a6488: jb r9.0x7,0x0a6498
0a648c  jmpr cc_UC,0x0a648e
0a648e  LAB_0a648e: jnb r9.0x6,0x0a6498
0a6492  jmpr cc_UC,0x0a6494
0a6494  LAB_0a6494: bset 0xff10.0x6
0a6496  jmpr cc_UC,0x0a649a
0a6498  LAB_0a6498: bclr 0xff10.0x6
0a649a  LAB_0a649a: bmov r9.0x1,0xff10.0x6
0a649e  jb r9.0x0,0x0a64a6
0a64a2  jnb r9.0x1,0x0a64ca
0a64a6  LAB_0a64a6: jb r9.0x8,0x0a64ca
0a64aa  movb RL4,0xe0ba
0a64ae  cmpb RL4,#0x2
0a64b0  jmpr cc_NE,0x0a64ca
0a64b2  cmpb RL6,0xe0b9
0a64b6  jmpr cc_EQ,0x0a64ca
0a64b8  mov r4,#0x200
0a64bc  or 0xc948,r4
0a64c0  mov r4,#0x100
0a64c4  or 0xc948,r4
0a64c8  jmpr cc_UC,0x0a64da
0a64ca  LAB_0a64ca: mov r4,#0xfdff
0a64ce  and 0xc948,r4
0a64d2  mov r4,#0xfeff
0a64d6  and 0xc948,r4
0a64da  LAB_0a64da: movb 0xe0b9,RL6
0a64de  LAB_0a64de: mov r6,[r0+]
0a64e0  mov r9,[r0+]
0a64e2  rets
*/
