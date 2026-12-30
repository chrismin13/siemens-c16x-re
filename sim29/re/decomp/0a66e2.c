// can_rx_222_tcm_tq @ 0a66e2  (1 bytes)

/* CAN1 RX 0x222 (api[8], verified gap 0a66e2..0a6793): unpacks TCM torque-converter efficiency
   0xE0BB, clutch/shift state 0xE09F, and TCM torque limits 0xC956/0xC958 */

void can_rx_222_tcm_tq(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  uVar4 = v_sys_cfg_flags;
  if ((uVar4 & 0x800) == 0) {
    bVar1 = DAT_00c938;
    bVar3 = DAT_00c939;
    DAT_00c956 = (bVar1 & 0x1f) << 8 | (ushort)bVar3;
    bVar1 = DAT_00c938;
    DAT_00e09d = (char)((short)(bVar1 & 0xc0) >> 6);
    uVar2 = DAT_00c938;
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar4 & 0xffbf | uVar6 & 0x40;
    bVar1 = DAT_00c93a;
    bVar3 = DAT_00c93b;
    DAT_00c958 = (bVar1 & 0x1f) << 8 | (ushort)bVar3;
    uVar2 = DAT_00c93c;
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar4 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar4 & 0xfff7 | ((uVar6 & 0x40) >> 6) << 3;
    uVar2 = DAT_00c93e;
    DAT_00e0bb = uVar2;
    bVar1 = DAT_00c93f;
    DAT_00e09f = bVar1 >> 6;
    bVar1 = DAT_00c93f;
    DAT_00e09e = bVar1 & 0xf;
  }
  can_diag_220_alive();
  return;
}


/* ---- disassembly ----
*/
