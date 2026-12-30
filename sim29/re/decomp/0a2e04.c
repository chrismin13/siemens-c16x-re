// kwp_did_1912_gear_bits @ 0a2e04  (32 bytes)

/* KWP $22 DID 0x1912 getter (table 0x91444[98]): encodes current gear v_gear_mt (0xE062) /
   v_gear_at (0xE063) into Ford gear-status bitmask (0x41/0x02/0x04/0x08/0x10/0x20) */

undefined2 kwp_did_1912_gear_bits(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 in_r4;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  uVar5 = 0xff;
  bVar1 = v_gear_mt;
  uVar3 = (undefined1)((ushort)in_r4 >> 8);
  uVar4 = (undefined1)
          ((ushort)*(undefined2 *)((short)&m_knk_trans_temp_fac_data + (ushort)bVar1 * 2 & 0x3fff)
          >> 8);
  switch(bVar1) {
  case 0:
    uVar2 = v_baro_hist_flags;
    if (((uVar2 & 0x800) == 0) || (uVar2 = v_sys_cfg_flags, (uVar2 & 8) == 0)) {
      uVar2 = v_baro_hist_flags;
      if (((uVar2 & 0x800) == 0) && (uVar2 = v_sys_cfg_flags, (uVar2 & 8) != 0)) {
        uVar5 = 0x80;
        uVar3 = uVar4;
      }
      else {
        uVar5 = 0;
        uVar3 = uVar4;
      }
    }
    else {
      uVar5 = 0x41;
      uVar3 = uVar4;
    }
    break;
  case 1:
    uVar5 = 2;
    uVar3 = uVar4;
    break;
  case 2:
    uVar5 = 4;
    uVar3 = uVar4;
    break;
  case 3:
    uVar5 = 8;
    uVar3 = uVar4;
    break;
  case 4:
    uVar5 = 0x10;
    uVar3 = uVar4;
    break;
  case 5:
    uVar5 = 0x20;
    uVar3 = uVar4;
  }
  return CONCAT11(uVar3,uVar5);
}


/* ---- disassembly ----
0a2e04  mov [-r0],r6
0a2e06  movb RL6,#0xff
0a2e0a  movb RL4,0xe062
0a2e0e  cmpb RL4,#0x5
0a2e10  jmpr cc_UGT,0x0a2e54
0a2e12  movbz r4,RL4
0a2e14  shl r4,#0x1
0a2e16  add r4,#0x5992
0a2e1a  mov r4,[r4]
0a2e1c  jmpi cc_UC,[r4]
0a2e54  LAB_0a2e54: movb RL4,RL6
0a2e56  mov r6,[r0+]
0a2e58  rets
*/
