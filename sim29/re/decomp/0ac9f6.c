// io_fpump_out_drv @ 0ac9f6  (72 bytes)

/* Drives fuel-pump relay bit v_odrvA_out.12 (0xFDC4.12) & status 0xFD2E.9 from 0xFD2E.14 or KWP
   actuator test override 0xCA82.7 / 0xCAB4 */

void io_fpump_out_drv(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = DAT_00ca82;
  if (((uVar1 & 0x80) != 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)) {
    sVar2 = DAT_00cab4;
    if (sVar2 != 0) {
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 | 0x2000;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = v_odrvA_out;
        v_odrvA_out = uVar1 | 0x1000;
      }
      uVar1 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar1 | 0x200;
      return;
    }
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 & 0xdfff;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 & 0xefff;
    }
    uVar1 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar1 & 0xfdff;
    return;
  }
  uVar1 = v_thst_fpump_flags;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 | 0x2000;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 | 0x1000;
    }
    uVar1 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar1 | 0x200;
    return;
  }
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xdfff;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xefff;
  }
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0ac9f6  mov r4,0xca82
0ac9fa  jnb r4.0x7,0x0aca22
0ac9fe  jnb 0xfd30.0x8,0x0aca22
0aca02  mov r5,0xcab4
0aca06  cmp r5,#0x0
0aca08  jmpr cc_EQ,0x0aca16
0aca0a  bset 0xfd9c.0xd
0aca0c  jb 0xfd9c.0xc,0x0aca12
0aca10  bset 0xfdc4.0xc
0aca12  LAB_0aca12: bset 0xfd2e.0x9
0aca14  ret
0aca16  LAB_0aca16: bclr 0xfd9c.0xd
0aca18  jb 0xfd9c.0xc,0x0aca1e
0aca1c  bclr 0xfdc4.0xc
0aca1e  LAB_0aca1e: bclr 0xfd2e.0x9
0aca20  ret
0aca22  LAB_0aca22: jnb 0xfd2e.0xe,0x0aca32
0aca26  bset 0xfd9c.0xd
0aca28  jb 0xfd9c.0xc,0x0aca2e
0aca2c  bset 0xfdc4.0xc
0aca2e  LAB_0aca2e: bset 0xfd2e.0x9
0aca30  ret
0aca32  LAB_0aca32: bclr 0xfd9c.0xd
0aca34  jb 0xfd9c.0xc,0x0aca3a
0aca38  bclr 0xfdc4.0xc
0aca3a  LAB_0aca3a: bclr 0xfd2e.0x9
0aca3c  ret
*/
