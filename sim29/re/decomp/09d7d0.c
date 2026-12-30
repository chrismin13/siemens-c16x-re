// ac_amb_temp_filt_1s @ 09d7d0  (42 bytes)

/* 1 s (task 0x43 0d2af2): blends ambient temp 0xE02F & v_iat 0xE311 with weight 0xF18C6 ->
   v_ac_amb_temp (0xE01C) while engine running */

void ac_amb_temp_filt_1s(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x100) == 0) {
    uVar1 = v_amb_temp;
    uVar2 = v_iat;
    cVar4 = lib_lerp_u16(uVar1,uVar2,(ushort)DAT_0f18c6 << 8);
    v_ac_amb_temp = cVar4;
    if (cVar4 == -1) {
      v_ac_amb_temp = 0xfe;
    }
  }
  return;
}


/* ---- disassembly ----
09d7d0  jb 0xfd30.0x8,0x09d7f8
09d7d4  movbz r12,0xe02f
09d7d8  movbz r13,0xe311
09d7dc  movbz r14,0x18c6
09d7e0  shl r14,#0x8
09d7e2  calls 0x098580
09d7e6  movb 0xe01c,RL4
09d7ea  cmpb RL4,#0xfe
09d7ee  jmpr cc_ULE,0x09d7f8
09d7f0  movb RL5,#0xfe
09d7f4  movb 0xe01c,RL5
09d7f8  LAB_09d7f8: rets
*/
