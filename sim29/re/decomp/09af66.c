// fuel_vid_trim_cnt_reload @ 09af66  (68 bytes)

/* Reloads start countdown 0xE000/0xE001 and KAM backup 0xC292/0xC880 whenever VID byte 0xE39C
   changes (and != 0xFF) */

void fuel_vid_trim_cnt_reload(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  char cVar4;
  
  cVar4 = DAT_00e39c;
  cVar1 = DAT_00c200;
  if (cVar4 != cVar1) {
    if (cVar4 != -1) {
      cVar1 = DAT_00e39c;
      v_fuel_vid_cnt = cVar1;
      DAT_00e001 = -1 - cVar1;
      uVar3 = v_fuel_vid_cnt;
      DAT_00c880._1_1_ = uVar3;
      DAT_00c880._0_1_ = -1 - cVar1;
      uVar2 = DAT_00c880;
      v_fuel_vid_cnt_kam = uVar2;
    }
    uVar3 = DAT_00e39c;
    DAT_00c200 = uVar3;
  }
  return;
}


/* ---- disassembly ----
09af66  movb RL4,0xe39c
09af6a  cmpb RL4,0xc200
09af6e  jmpr cc_EQ,0x09afa8
09af70  movbz r4,RL4
09af72  cmp r4,#0xff
09af76  jmpr cc_EQ,0x09afa0
09af78  movb RL4,0xe39c
09af7c  movb 0xe000,RL4
09af80  movbz r4,RL4
09af82  mov r5,#0xff
09af86  sub r5,r4
09af88  movb 0xe001,RL5
09af8c  movb RL4,0xe000
09af90  movb 0xc881,RL4
09af94  movb 0xc880,RL5
09af98  mov r4,0xc880
09af9c  mov 0xc292,r4
09afa0  LAB_09afa0: movb RL4,0xe39c
09afa4  movb 0xc200,RL4
09afa8  LAB_09afa8: rets
*/
