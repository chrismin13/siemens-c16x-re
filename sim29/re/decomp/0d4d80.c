// cool_oil_temp_boot_init @ 0d4d80  (94 bytes)

/* Boot init (0dd90c): converts ECT 0xE30E (0.75 C - 48) -> oil temp 1 C - 40 in 0xE328/0xE329 & PT1
   states 0xD2DA..0xD2DE, zeroes integrators 0xD2E2..0xD2F4 */

void cool_oil_temp_boot_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  
  uVar1 = v_ect;
  sVar4 = lib_mul_u16_u8_shr7_sat(uVar1,0xc0);
  bVar3 = lib_sub_sat_u8(sVar4 + 1U >> 1 & 0xff,8);
  DAT_00e329 = bVar3;
  v_oil_temp_model = bVar3;
  sVar4 = (ushort)bVar3 << 8;
  DAT_00d2de = sVar4;
  DAT_00d2dc = sVar4;
  DAT_00d2da = sVar4;
  DAT_00d2f2 = 0;
  DAT_00d2f0 = 0;
  DAT_00d2ee = 0;
  DAT_00d2ec = 0;
  DAT_00d2ea = 0;
  DAT_00d2e2 = 0;
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xffdf;
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xffef;
  DAT_00e32a = 0;
  DAT_00d2f4 = 0;
  return;
}


/* ---- disassembly ----
0d4d80  mov [-r0],r6
0d4d82  movbz r12,0xe30e
0d4d86  mov r13,#0xc0
0d4d8a  calls 0x098e08
0d4d8e  add r4,#0x1
0d4d90  shr r4,#0x1
0d4d92  movbz r12,RL4
0d4d94  mov r13,#0x8
0d4d96  calls 0x099064
0d4d9a  movb RL6,RL4
0d4d9c  movb 0xe329,RL6
0d4da0  movb RL4,RL6
0d4da2  movb 0xe328,RL4
0d4da6  movbz r4,RL6
0d4da8  shl r4,#0x8
0d4daa  mov 0xd2de,r4
0d4dae  mov 0xd2dc,r4
0d4db2  mov 0xd2da,r4
0d4db6  mov 0xd2f2,0xff1c
0d4dba  mov 0xd2f0,0xff1c
0d4dbe  mov 0xd2ee,0xff1c
0d4dc2  mov 0xd2ec,0xff1c
0d4dc6  mov 0xd2ea,0xff1c
0d4dca  mov 0xd2e2,0xff1c
0d4dce  bclr 0xfd78.0x5
0d4dd0  bclr 0xfd78.0x4
0d4dd2  movb 0xe32a,0xff1c
0d4dd6  mov 0xd2f4,0xff1c
0d4dda  mov r6,[r0+]
0d4ddc  rets
*/
