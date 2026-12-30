// kwp_did_1103_sw_bits3 @ 0a2e92  (32 bytes)

/* KWP $22 DID 0x1103 getter (table 0x91444[101]): packs 0xE0C6>0x18 into bit 2 and 0xFD36.4 into
   bit 5 */

byte kwp_did_1103_sw_bits3(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = 0;
  bVar1 = v_fan_duty_ramp;
  if (0x18 < bVar1) {
    bVar3 = 4;
  }
  uVar2 = v_obd_dc_mil_flags;
  return bVar3 | (byte)(((uVar2 & 0x10) >> 4) << 5);
}


/* ---- disassembly ----
0a2e92  mov [-r0],r6
0a2e94  movb RL6,#0x0
0a2e96  movb RL4,0xe0c6
0a2e9a  cmpb RL4,#0x19
0a2e9e  jmpr cc_C,0x0a2ea2
0a2ea0  movb RL6,#0x4
0a2ea2  LAB_0a2ea2: mov r4,#0x0
0a2ea4  bmov r4.0x0,0xfd36.0x4
0a2ea8  shl r4,#0x5
0a2eaa  orb RL6,RL4
0a2eac  movb RL4,RL6
0a2eae  mov r6,[r0+]
0a2eb0  rets
*/
