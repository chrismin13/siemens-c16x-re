// amb_temp_can_edge_10ms @ 09ee8e  (32 bytes)

/* 10 ms Q2 (task 0x30 0d2940): detects rising edge of CAN ignition/status bit 0xC946.0 into
   0xFD1C.0 and latches state in 0xFD1A.15 */

ushort amb_temp_can_edge_10ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = v_alt_ctrl_flags;
  if (((uVar1 & 0x8000) == 0) && (uVar1 = v_can_rx_flags_a, (uVar1 & 1) != 0)) {
    uVar1 = v_baro_hist_flags;
    v_baro_hist_flags = uVar1 | 1;
  }
  uVar1 = v_can_rx_flags_a;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_alt_ctrl_flags;
  uVar4 = PSW;
  uVar3 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar3 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
  return uVar1 & 1;
}


/* ---- disassembly ----
09ee8e  jb 0xfd1a.0xf,0x09ee9c
09ee92  mov r4,0xc946
09ee96  jnb r4.0x0,0x09ee9c
09ee9a  bset 0xfd1c.0x0
09ee9c  LAB_09ee9c: mov r4,0xc946
09eea0  and r4,#0x1
09eea2  cmp r4,#0x0
09eea4  bmovn 0xff10.0x6,0xff10.0x3
09eea8  bmov 0xfd1a.0xf,0xff10.0x6
09eeac  rets
*/
