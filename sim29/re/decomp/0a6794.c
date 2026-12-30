// can_rx_3e9_tcm_slow @ 0a6794  (274 bytes)

/* CAN1 RX 0x3E9 (api[9]): unpacks TCM slow status (0xC966.7 -> 0xFD22.12, 0xC94A.4, 0xFD1C.15,
   0xC948.10), AT gear 0xE0A0, 0xE0A1..A5, 0xE0BC, and AT oil temp fan demand 0xE0A5 */

void can_rx_3e9_tcm_slow(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar4 = v_sys_cfg_flags;
  if ((uVar4 & 0x800) == 0) {
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = v_can_tx_flags;
    v_can_tx_flags = uVar4 & 0xff7f | ((uVar5 & 0x40) >> 6) << 7;
    uVar4 = v_mon_flags_fd22;
    if (((uVar4 & 0x1000) == 0) && (uVar4 = v_can_tx_flags, (uVar4 & 0x80) != 0)) {
      uVar4 = v_mon_flags_fd22;
      v_mon_flags_fd22 = uVar4 | 0x1000;
    }
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = v_can_rx_flags_c;
    v_can_rx_flags_c = uVar4 & 0xffef | ((uVar5 & 0x40) >> 6) << 4;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = v_baro_hist_flags;
    v_baro_hist_flags = uVar4 & 0x7fff | ((uVar5 & 0x40) >> 6) << 0xf;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar4 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
    bVar1 = DAT_00c939;
    DAT_00e0a0 = bVar1 >> 4;
    bVar1 = DAT_00c93a;
    DAT_00e0a1 = bVar1 >> 3;
    uVar2 = DAT_00c93b;
    DAT_00e0a2 = uVar2;
    uVar2 = DAT_00c93c;
    DAT_00e0a3 = uVar2;
    uVar2 = DAT_00c93d;
    DAT_00e0bc = uVar2;
    cVar3 = DAT_00c93e;
    DAT_00e0a4 = cVar3;
    if (cVar3 == -1) {
      uVar4 = PSW;
      PSW = uVar4 | 0x40;
    }
    else {
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf;
    }
    uVar5 = PSW;
    uVar4 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar4 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
    uVar2 = DAT_00c93f;
    DAT_00e0a5 = uVar2;
  }
  return;
}


/* ---- disassembly ----
0a6794  mov [-r0],r9
0a6796  mov [-r0],r6
0a6798  jnb 0xfdf4.0xb,0x0a67a0
0a679c  jmpa cc_UC,0x0a68a0
0a67a0  LAB_0a67a0: movbz r4,0xc938
0a67a4  and r4,#0x10
0a67a8  cmp r4,#0x0
0a67aa  bmovn 0xff10.0x6,0xff10.0x3
0a67ae  mov r4,#0x0
0a67b0  bmov r4.0x0,0xff10.0x6
0a67b4  and r4,#0x1
0a67b6  shl r4,#0x7
0a67b8  mov r5,0xc966
0a67bc  and r5,#0xff7f
0a67c0  or r5,r4
0a67c2  mov 0xc966,r5
0a67c6  jb 0xfd22.0xc,0x0a67d4
0a67ca  mov r4,0xc966
0a67ce  jnb r4.0x7,0x0a67d4
0a67d2  bset 0xfd22.0xc
0a67d4  LAB_0a67d4: movbz r4,0xc938
0a67d8  and r4,#0x1
0a67da  cmp r4,#0x0
0a67dc  bmovn 0xff10.0x6,0xff10.0x3
0a67e0  mov r4,#0x0
0a67e2  bmov r4.0x0,0xff10.0x6
0a67e6  and r4,#0x1
0a67e8  shl r4,#0x4
0a67ea  mov r5,0xc94a
0a67ee  and r5,#0xffef
0a67f2  or r5,r4
0a67f4  mov 0xc94a,r5
0a67f8  mov r4,0xc94a
0a67fc  shr r4,#0x4
0a67fe  and r4,#0x1
0a6800  cmp r4,#0x0
0a6802  bmovn 0xff10.0x6,0xff10.0x3
0a6806  bmov 0xfd1c.0xf,0xff10.0x6
0a680a  movbz r4,0xc938
0a680e  and r4,#0x8
0a6812  cmp r4,#0x0
0a6814  bmovn 0xff10.0x6,0xff10.0x3
0a6818  bmov r9.0x0,0xff10.0x6
0a681c  mov r4,#0x0
0a681e  bmov r4.0x0,r9.0x0
0a6822  and r4,#0x1
0a6824  shl r4,#0xa
0a6826  mov r2,0xc948
0a682a  and r2,#0xfbff
0a682e  or r2,r4
0a6830  mov 0xc948,r2
0a6834  movb RL4,0xc939
0a6838  andb RL4,#0xf0
0a683c  movbz r4,RL4
0a683e  shr r4,#0x4
0a6840  movb 0xe0a0,RL4
0a6844  movb RL5,0xc93a
0a6848  andb RL5,#0xf8
0a684c  movbz r4,RL5
0a684e  shr r4,#0x3
0a6850  movb 0xe0a1,RL4
0a6854  movb RL5,0xc93b
0a6858  movb 0xe0a2,RL5
0a685c  movb RL3,0xc93c
0a6860  movb 0xe0a3,RL3
0a6864  movb RL2,0xc93d
0a6868  movb 0xe0bc,RL2
0a686c  movb RL6,0xc93e
0a6870  movb 0xe0a4,RL6
0a6874  cmpb RL6,#0xff
0a6878  jmpr cc_NE,0x0a687e
0a687a  bset 0xff10.0x6
0a687c  jmpr cc_UC,0x0a6880
0a687e  LAB_0a687e: bclr 0xff10.0x6
0a6880  LAB_0a6880: mov r4,#0x0
0a6882  bmov r4.0x0,0xff10.0x6
0a6886  and r4,#0x1
0a6888  shl r4,#0xd
0a688a  mov r5,0xc948
0a688e  and r5,#0xdfff
0a6892  or r5,r4
0a6894  mov 0xc948,r5
0a6898  movb RL4,0xc93f
0a689c  movb 0xe0a5,RL4
0a68a0  LAB_0a68a0: mov r6,[r0+]
0a68a2  mov r9,[r0+]
0a68a4  rets
*/
