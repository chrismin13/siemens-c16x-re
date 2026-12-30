// ac_ect_reengage_ok @ 09d30e  (30 bytes)

/* Called by 09cc72: returns PSW.C=1 if ECT fault clear (!0xFD72.8) and v_ect <= c_ac_ect_cut_th -
   0xF1F43 (hysteresis re-enable) */

void ac_ect_reengage_ok(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  
  bVar4 = lib_sub_sat_u8(c_ac_ect_cut_th,DAT_0f1f43);
  bVar1 = v_ect;
  bVar2 = v_ect;
  if ((bVar4 != bVar2 && bVar1 <= bVar4) && (uVar3 = DAT_00fd72, (uVar3 & 0x100) == 0)) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
    return;
  }
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf;
  return;
}


/* ---- disassembly ----
09d30e  movbz r12,0x1f33
09d312  movbz r13,0x1f43
09d316  calls 0x099064
09d31a  cmpb RL4,0xe30e
09d31e  jmpr cc_ULE,0x09d328
09d320  jb 0xfd72.0x8,0x09d328
09d324  bset 0xff10.0x6
09d326  rets
09d328  LAB_09d328: bclr 0xff10.0x6
09d32a  rets
*/
