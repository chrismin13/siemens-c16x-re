// obd_drive_cycle_end @ 0b214c  (168 bytes)

/* End-of-drive-cycle decrement of warmup counters 0xC3E5..0xC3E7 (auto-clearing MIL/distance
   counters at 0) and clear 0xC81A/0xC81C */

void obd_drive_cycle_end(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  uVar3 = v_obd_dc_mil_flags;
  if ((uVar3 & 4) != 0) {
    uVar4 = v_odo_total_lo;
    uVar4 = v_odo_total_hi;
    uVar5 = lib_rt_div_u32();
    uVar4 = (undefined2)((uint)uVar5 >> 0x10);
    DAT_00c826 = (short)uVar5;
    DAT_00c828 = uVar4;
    uVar3 = v_obd_dc_mil_flags;
    if ((((uVar3 & 0x80) == 0) && (cVar1 = v_obd_mil_warmup_cnt, cVar1 != '\0')) &&
       (v_obd_mil_warmup_cnt = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
      uVar2 = DAT_00c826;
      DAT_00c806 = uVar2;
      DAT_00c808 = uVar4;
      v_obd_dist_mil = 0;
      v_obd_time_mil_min = 0;
      DAT_00c3e9 = 0;
    }
    uVar3 = v_obd_dc_mil_flags;
    if ((((uVar3 & 0x100) == 0) && (cVar1 = DAT_00c3e6, cVar1 != '\0')) &&
       (DAT_00c3e6 = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
      uVar4 = DAT_00c826;
      uVar2 = DAT_00c828;
      DAT_00c80a = uVar4;
      DAT_00c80c = uVar2;
      v_obd_dist_since_clr = 0;
    }
    uVar3 = v_obd_dc_mil_flags;
    if ((((uVar3 & 0x200) == 0) && (cVar1 = DAT_00c3e7, cVar1 != '\0')) &&
       (DAT_00c3e7 = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
      uVar4 = DAT_00c826;
      uVar2 = DAT_00c828;
      DAT_00c80e = uVar4;
      DAT_00c810 = uVar2;
      DAT_00c802 = 0;
    }
  }
  DAT_00c81a = 0;
  DAT_00c81c = 0;
  return;
}


/* ---- disassembly ----
0b214c  jnb 0xfd36.0x2,0x0b21ea
0b2150  mov r4,0xc2b8
0b2154  mov r5,0xc2ba
0b2158  mov r10,#0xa
0b215a  mov r11,#0x0
0b215c  calls 0x0df670
0b2160  mov 0xc826,r4
0b2164  mov 0xc828,r5
0b2168  jb 0xfd36.0x7,0x0b2196
0b216c  movb RL4,0xc3e5
0b2170  cmpb RL4,#0x0
0b2172  jmpr cc_ULE,0x0b2196
0b2174  subb RL4,#0x1
0b2176  movb 0xc3e5,RL4
0b217a  cmpb RL4,#0x0
0b217c  jmpr cc_NE,0x0b2196
0b217e  mov r4,0xc826
0b2182  mov 0xc806,r4
0b2186  mov 0xc808,r5
0b218a  mov 0xc7fe,0xff1c
0b218e  mov 0xc816,0xff1c
0b2192  movb 0xc3e9,0xff1c
0b2196  LAB_0b2196: jb 0xfd36.0x8,0x0b21c0
0b219a  movb RL4,0xc3e6
0b219e  cmpb RL4,#0x0
0b21a0  jmpr cc_ULE,0x0b21c0
0b21a2  subb RL4,#0x1
0b21a4  movb 0xc3e6,RL4
0b21a8  cmpb RL4,#0x0
0b21aa  jmpr cc_NE,0x0b21c0
0b21ac  mov r4,0xc826
0b21b0  mov r5,0xc828
0b21b4  mov 0xc80a,r4
0b21b8  mov 0xc80c,r5
0b21bc  mov 0xc800,0xff1c
0b21c0  LAB_0b21c0: jb 0xfd36.0x9,0x0b21ea
0b21c4  movb RL4,0xc3e7
0b21c8  cmpb RL4,#0x0
0b21ca  jmpr cc_ULE,0x0b21ea
0b21cc  subb RL4,#0x1
0b21ce  movb 0xc3e7,RL4
0b21d2  cmpb RL4,#0x0
0b21d4  jmpr cc_NE,0x0b21ea
0b21d6  mov r4,0xc826
0b21da  mov r5,0xc828
0b21de  mov 0xc80e,r4
0b21e2  mov 0xc810,r5
0b21e6  mov 0xc802,0xff1c
0b21ea  LAB_0b21ea: mov 0xc81a,0xff1c
0b21ee  mov 0xc81c,0xff1c
0b21f2  rets
*/
