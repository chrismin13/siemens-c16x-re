// ac_clutch_output_set @ 09d1ee  (68 bytes)

/* Drives A/C compressor clutch relay on v_odrvA_out.10 (0x400) & 0xFD9C.5 from 0xFD16.13 (or diag
   override 0xCA86.7 -> 0xCAB8), mirrors engaged state into 0xFD14.15 */

void ac_clutch_output_set(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = DAT_00ca86;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_ac_ctrl_flags;
    if ((uVar1 & 0x2000) != 0) {
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 | 0x20;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 0x10) == 0) {
        uVar1 = v_odrvA_out;
        v_odrvA_out = uVar1 | 0x400;
      }
      uVar1 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar1 | 0x8000;
      return;
    }
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 & 0xffdf;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 & 0xfbff;
    }
    uVar1 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar1 & 0x7fff;
    return;
  }
  sVar2 = DAT_00cab8;
  if (sVar2 != 0) {
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 | 0x20;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 | 0x400;
    }
    uVar1 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar1 | 0x8000;
    return;
  }
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xffdf;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x10) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xfbff;
  }
  uVar1 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
09d1ee  mov r4,0xca86
09d1f2  jb r4.0x7,0x09d212
09d1f6  jnb 0xfd16.0xd,0x09d206
09d1fa  bset 0xfd9c.0x5
09d1fc  jb 0xfd9c.0x4,0x09d202
09d200  bset 0xfdc4.0xa
09d202  LAB_09d202: bset 0xfd14.0xf
09d204  ret
09d206  LAB_09d206: bclr 0xfd9c.0x5
09d208  jb 0xfd9c.0x4,0x09d20e
09d20c  bclr 0xfdc4.0xa
09d20e  LAB_09d20e: bclr 0xfd14.0xf
09d210  ret
09d212  LAB_09d212: mov r4,0xcab8
09d216  cmp r4,#0x0
09d218  jmpr cc_EQ,0x09d226
09d21a  bset 0xfd9c.0x5
09d21c  jb 0xfd9c.0x4,0x09d222
09d220  bset 0xfdc4.0xa
09d222  LAB_09d222: bset 0xfd14.0xf
09d224  ret
09d226  LAB_09d226: bclr 0xfd9c.0x5
09d228  jb 0xfd9c.0x4,0x09d22e
09d22c  bclr 0xfdc4.0xa
09d22e  LAB_09d22e: bclr 0xfd14.0xf
09d230  ret
*/
