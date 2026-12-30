// fuel_tc_timers_100ms @ 0dc6fa  (76 bytes)

/* 100 ms (task 0x27): increments transient fuel hold/post-cut timers 0xE3AF, 0xE3B2, 0xE3B5 ->
   flags 0xFD8C.13, 0xFD8E.7/.9 */

void fuel_tc_timers_100ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = v_fuel_tc_flags;
  if ((uVar3 & 4) != 0) {
    uVar3 = v_vss_tc_flags;
    if ((uVar3 & 0x2000) == 0) {
      bVar1 = DAT_00e3af;
      if (bVar1 < DAT_0f221e) {
        cVar2 = DAT_00e3af;
        DAT_00e3af = cVar2 + '\x01';
      }
      else {
        uVar3 = v_vss_tc_flags;
        v_vss_tc_flags = uVar3 | 0x2000;
      }
    }
    uVar3 = v_fuel_tc_flags;
    if ((uVar3 & 0x80) == 0) {
      bVar1 = DAT_00e3b2;
      if (bVar1 < DAT_0f221f) {
        cVar2 = DAT_00e3b2;
        DAT_00e3b2 = cVar2 + '\x01';
      }
      else {
        uVar3 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar3 | 0x80;
      }
    }
  }
  uVar3 = v_fuel_tc_flags;
  if (((uVar3 & 8) != 0) && (uVar3 = v_fuel_tc_flags, (uVar3 & 0x200) == 0)) {
    bVar1 = DAT_00e3b5;
    if (DAT_0f221d <= bVar1) {
      uVar3 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar3 | 0x200;
      return;
    }
    cVar2 = DAT_00e3b5;
    DAT_00e3b5 = cVar2 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0dc6fa  jnb 0xfd8e.0x2,0x0dc72a
0dc6fe  jb 0xfd8c.0xd,0x0dc714
0dc702  movb RL4,0xe3af
0dc706  cmpb RL4,0x221e
0dc70a  jmpr cc_C,0x0dc710
0dc70c  bset 0xfd8c.0xd
0dc70e  jmpr cc_UC,0x0dc714
0dc710  LAB_0dc710: subb 0xe3af,0xff1e
0dc714  LAB_0dc714: jb 0xfd8e.0x7,0x0dc72a
0dc718  movb RL4,0xe3b2
0dc71c  cmpb RL4,0x221f
0dc720  jmpr cc_C,0x0dc726
0dc722  bset 0xfd8e.0x7
0dc724  jmpr cc_UC,0x0dc72a
0dc726  LAB_0dc726: subb 0xe3b2,0xff1e
0dc72a  LAB_0dc72a: jnb 0xfd8e.0x3,0x0dc744
0dc72e  jb 0xfd8e.0x9,0x0dc744
0dc732  movb RL4,0xe3b5
0dc736  cmpb RL4,0x221d
0dc73a  jmpr cc_C,0x0dc740
0dc73c  bset 0xfd8e.0x9
0dc73e  rets
0dc740  LAB_0dc740: subb 0xe3b5,0xff1e
0dc744  LAB_0dc744: rets
*/
