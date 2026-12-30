// can_rx_430_fuel_level @ 0a600a  (58 bytes)

/* CAN1 RX 0x430 (api[2]): stores IPC fuel tank level 0xC938 -> 0xE0A7; sets low-fuel flag 0xC946.4
   when 0xE0A7 != 0xFF and < c_can_fuel_low_thr 0xF1A58 */

void can_rx_430_fuel_level(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_sys_cfg_flags;
  if ((uVar2 & 0x400) == 0) {
    bVar1 = DAT_00c938;
    v_can_fuel_level = bVar1;
    if (bVar1 == 0xff) {
      uVar2 = v_can_rx_flags_a;
      v_can_rx_flags_a = uVar2 & 0xffef;
    }
    else if (bVar1 < c_can_fuel_low_thr) {
      uVar2 = v_can_rx_flags_a;
      v_can_rx_flags_a = uVar2 | 0x10;
    }
    else {
      uVar2 = v_can_rx_flags_a;
      v_can_rx_flags_a = uVar2 & 0xffef;
    }
  }
  return;
}


/* ---- disassembly ----
0a600a  mov [-r0],r6
0a600c  jb 0xfdf4.0xa,0x0a6040
0a6010  movb RL6,0xc938
0a6014  movb 0xe0a7,RL6
0a6018  cmpb RL6,#0xff
0a601c  jmpr cc_EQ,0x0a6038
0a601e  cmpb RL6,0x1a58
0a6022  jmpr cc_NC,0x0a602e
0a6024  mov r4,#0x10
0a6028  or 0xc946,r4
0a602c  jmpr cc_UC,0x0a6040
0a602e  LAB_0a602e: mov r4,#0xffef
0a6032  and 0xc946,r4
0a6036  jmpr cc_UC,0x0a6040
0a6038  LAB_0a6038: mov r4,#0xffef
0a603c  and 0xc946,r4
0a6040  LAB_0a6040: mov r6,[r0+]
0a6042  rets
*/
