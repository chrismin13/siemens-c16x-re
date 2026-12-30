// ac_pulse_en_check @ 09d3b6  (74 bytes)

/* Called by 09cc72: returns PSW.C=1 to trigger one-shot cold-start A/C anti-seize pulse when engine
   running, !0xFDFE.1, Ubatt > 0xF2134, IAT in (0xF2009..0xF2005), ECT-IAT < 0xF1F72, and timers
   0xE018/0xE019 != 0 */

void ac_pulse_en_check(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar3 = v_eng_state_flags;
  if (((((uVar3 & 0x100) == 0) && (uVar3 = v_imm_sec_flags, (uVar3 & 2) == 0)) &&
      (bVar4 = v_ubatt, DAT_0f2134 < bVar4)) &&
     ((bVar4 = v_iat, bVar4 < DAT_0f2005 && (DAT_0f2009 < bVar4)))) {
    uVar2 = v_ect;
    bVar4 = lib_sub_sat_u8(uVar2,bVar4);
    if ((bVar4 < DAT_0f1f72) &&
       ((cVar1 = v_ac_pulse_seg_cnt, cVar1 != '\0' && (cVar1 = v_ac_pulse_tick_cnt, cVar1 != '\0')))
       ) {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
      return;
    }
  }
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf;
  return;
}


/* ---- disassembly ----
09d3b6  jb 0xfd30.0x8,0x09d3fc
09d3ba  jb 0xfdfe.0x1,0x09d3fc
09d3be  movb RL4,0xe382
09d3c2  cmpb RL4,0x2134
09d3c6  jmpr cc_ULE,0x09d3fc
09d3c8  movb RL5,0xe311
09d3cc  cmpb RL5,0x2005
09d3d0  jmpr cc_NC,0x09d3fc
09d3d2  cmpb RL5,0x2009
09d3d6  jmpr cc_ULE,0x09d3fc
09d3d8  movbz r12,0xe30e
09d3dc  movbz r13,RL5
09d3de  calls 0x099064
09d3e2  cmpb RL4,0x1f72
09d3e6  jmpr cc_NC,0x09d3fc
09d3e8  movb RL4,0xe018
09d3ec  cmpb RL4,#0x0
09d3ee  jmpr cc_EQ,0x09d3fc
09d3f0  movb RL5,0xe019
09d3f4  cmpb RL5,#0x0
09d3f6  jmpr cc_EQ,0x09d3fc
09d3f8  bset 0xff10.0x6
09d3fa  rets
09d3fc  LAB_09d3fc: bclr 0xff10.0x6
09d3fe  rets
*/
