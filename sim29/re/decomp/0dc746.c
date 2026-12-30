// fuel_tc_timers_1s @ 0dc746  (74 bytes)

/* 1 s Q3 (task 0x43): increments transient fuel post-start timers 0xE3B0, 0xE3B3, 0xE3B6 while
   running -> flags 0xFD8C.13, 0xFD8E.7/.9 */

void fuel_tc_timers_1s(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x100) == 0) {
    uVar3 = v_vss_tc_flags;
    if ((uVar3 & 0x2000) == 0) {
      bVar1 = DAT_00e3b0;
      if (bVar1 < DAT_0f221b) {
        cVar2 = DAT_00e3b0;
        DAT_00e3b0 = cVar2 + '\x01';
      }
      else {
        uVar3 = v_vss_tc_flags;
        v_vss_tc_flags = uVar3 | 0x2000;
      }
    }
    uVar3 = v_fuel_tc_flags;
    if ((uVar3 & 0x80) == 0) {
      bVar1 = DAT_00e3b3;
      if (bVar1 < DAT_0f221c) {
        cVar2 = DAT_00e3b3;
        DAT_00e3b3 = cVar2 + '\x01';
      }
      else {
        uVar3 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar3 | 0x80;
      }
    }
    uVar3 = v_fuel_tc_flags;
    if ((uVar3 & 0x200) == 0) {
      bVar1 = DAT_00e3b6;
      if (bVar1 < DAT_0f221a) {
        DAT_00e3b6 = bVar1 + 1;
        return;
      }
      uVar3 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar3 | 0x200;
    }
  }
  return;
}


/* ---- disassembly ----
0dc746  jb 0xfd30.0x8,0x0dc78e
0dc74a  jb 0xfd8c.0xd,0x0dc760
0dc74e  movb RL4,0xe3b0
0dc752  cmpb RL4,0x221b
0dc756  jmpr cc_C,0x0dc75c
0dc758  bset 0xfd8c.0xd
0dc75a  jmpr cc_UC,0x0dc760
0dc75c  LAB_0dc75c: subb 0xe3b0,0xff1e
0dc760  LAB_0dc760: jb 0xfd8e.0x7,0x0dc776
0dc764  movb RL4,0xe3b3
0dc768  cmpb RL4,0x221c
0dc76c  jmpr cc_C,0x0dc772
0dc76e  bset 0xfd8e.0x7
0dc770  jmpr cc_UC,0x0dc776
0dc772  LAB_0dc772: subb 0xe3b3,0xff1e
0dc776  LAB_0dc776: jb 0xfd8e.0x9,0x0dc78e
0dc77a  movb RL4,0xe3b6
0dc77e  cmpb RL4,0x221a
0dc782  jmpr cc_NC,0x0dc78c
0dc784  addb RL4,#0x1
0dc786  movb 0xe3b6,RL4
0dc78a  rets
0dc78c  LAB_0dc78c: bset 0xfd8e.0x9
0dc78e  LAB_0dc78e: rets
*/
