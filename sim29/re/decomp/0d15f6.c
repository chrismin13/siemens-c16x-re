// fuel_soak_time_latch_10ms @ 0d15f6  (24 bytes)

/* 10 ms soak-time latch (0d3c3a): when 0xFD66.10 clear, latches 0xC962 -> 0xD24C and sets 0xFD66.9;
   else clears 0xFD66.9 and sets 0xD24C = 0xFFFF */

void fuel_soak_time_latch_10ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = v_mon_ped_flags2;
  if ((uVar2 & 0x400) != 0) {
    uVar2 = v_mon_ped_flags2;
    v_mon_ped_flags2 = uVar2 & 0xfdff;
    v_eng_soak_time = 0xffff;
    return;
  }
  uVar2 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar2 | 0x200;
  uVar1 = DAT_00c962;
  v_eng_soak_time = uVar1;
  return;
}


/* ---- disassembly ----
0d15f6  jb 0xfd66.0xa,0x0d1606
0d15fa  bset 0xfd66.0x9
0d15fc  mov r4,0xc962
0d1600  mov 0xd24c,r4
0d1604  rets
0d1606  LAB_0d1606: bclr 0xfd66.0x9
0d1608  mov 0xd24c,0xff1e
0d160c  rets
*/
