// misf_cut_recover_100ms @ 09c026  (74 bytes)

/* 100 ms (task 0x27 0d29d4): increments fuel-cut recovery counter 0xE00C after continuous
   overrun/idle dwell 0xC896 > cal 0xF1EA8 (when cal 0xF223E != 0) */

void misf_cut_recover_100ms(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  if (DAT_0f223e != '\0') {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = v_misf_ubatt_flags;
      if ((uVar3 & 0x1000) != 0) {
        DAT_00c896 = 0;
        uVar3 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar3 & 0xf7ff;
      }
    }
    else {
      sVar1 = DAT_00c896;
      if ((((sVar1 != -1) && (DAT_00c896 = sVar1 + 1U, DAT_0f1ea8 < sVar1 + 1U)) &&
          (uVar3 = v_misf_ubatt_flags, (uVar3 & 0x800) == 0)) && (cVar2 = DAT_00e00c, cVar2 != -1))
      {
        DAT_00e00c = cVar2 + '\x01';
        uVar3 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar3 | 0x800;
      }
    }
    uVar4 = v_misf_ubatt_flags;
    uVar5 = v_eng_state_flags;
    uVar3 = v_misf_ubatt_flags;
    v_misf_ubatt_flags = uVar3 & 0xefff | ((uVar5 & 0x2000) >> 0xd) << 0xc;
  }
  return;
}


/* ---- disassembly ----
09c026  movb RL4,0x223e
09c02a  cmpb RL4,#0x0
09c02c  jmpr cc_EQ,0x09c06e
09c02e  jnb 0xfd30.0xd,0x09c060
09c032  mov r4,0xc896
09c036  cmp r4,#0xffff
09c03a  jmpr cc_NC,0x09c06a
09c03c  add r4,#0x1
09c03e  mov 0xc896,r4
09c042  cmp r4,0x1ea8
09c046  jmpr cc_ULE,0x09c06a
09c048  jb 0xfd10.0xb,0x09c06a
09c04c  movb RL4,0xe00c
09c050  cmpb RL4,#0xff
09c054  jmpr cc_NC,0x09c06a
09c056  addb RL4,#0x1
09c058  movb 0xe00c,RL4
09c05c  bset 0xfd10.0xb
09c05e  jmpr cc_UC,0x09c06a
09c060  LAB_09c060: jnb 0xfd10.0xc,0x09c06a
09c064  mov 0xc896,0xff1c
09c068  bclr 0xfd10.0xb
09c06a  LAB_09c06a: bmov 0xfd10.0xc,0xfd30.0xd
09c06e  LAB_09c06e: rets
*/
