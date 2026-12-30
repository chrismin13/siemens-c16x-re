// fuel_cut_ramp_seg_step @ 0b685e  (70 bytes)

/* 4-segment fallback step sequencer (used when 0xF2254==0): steps 0xE17C 1..8 and looks up skip
   index 0xE179 = step2d(0x92DAE, mode, step) */

void fuel_cut_ramp_seg_step(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  cVar1 = DAT_00e17f;
  if (cVar1 == '\x04') {
    DAT_00e17f = 1;
    cVar1 = DAT_00e17c;
    DAT_00e17c = cVar1 + '\x01';
  }
  else {
    cVar1 = DAT_00e17f;
    DAT_00e17f = cVar1 + '\x01';
  }
  bVar2 = DAT_00e17c;
  if (8 < bVar2) {
    uVar3 = v_ign_flags_b;
    v_ign_flags_b = uVar3 & 0xfdff;
    DAT_00e17c = 1;
    DAT_00e17f = 0;
    return;
  }
  uVar3 = v_ign_flags_b;
  v_ign_flags_b = uVar3 | 0x200;
  uVar4 = v_fuel_cut_ramp_mode;
  uVar4 = lib_step2d_u8_x8y8(0x6dae,uVar4,bVar2);
  v_fuel_cut_ramp_idx = uVar4;
  return;
}


/* ---- disassembly ----
0b685e  movb RL4,0xe17f
0b6862  cmpb RL4,#0x4
0b6864  jmpr cc_NE,0x0b6872
0b6866  movb RL5,#0x1
0b6868  movb 0xe17f,RL5
0b686c  subb 0xe17c,0xff1e
0b6870  jmpr cc_UC,0x0b6876
0b6872  LAB_0b6872: subb 0xe17f,0xff1e
0b6876  LAB_0b6876: movb RL4,0xe17c
0b687a  cmpb RL4,#0x8
0b687e  jmpr cc_UGT,0x0b6896
0b6880  bset 0xfd3a.0x9
0b6882  mov r12,#0x6dae
0b6886  movbz r13,0xe17d
0b688a  movbz r14,RL4
0b688c  calls 0x0983a4
0b6890  movb 0xe179,RL4
0b6894  rets
0b6896  LAB_0b6896: bclr 0xfd3a.0x9
0b6898  movb RL4,#0x1
0b689a  movb 0xe17c,RL4
0b689e  movb 0xe17f,0xff1c
0b68a2  rets
*/
