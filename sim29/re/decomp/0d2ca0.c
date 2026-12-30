// sens_ect_plaus_inhibit @ 0d2ca0  (6 bytes)

/* Helper (0d2be0): copies v_mon_flags_fd18.14 -> ECT plausibility diag inhibit 0xFD72.11 */

void sens_ect_plaus_inhibit(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd72;
  uVar1 = v_mon_flags_fd18;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xf7ff | ((uVar1 & 0x4000) >> 0xe) << 0xb;
  return;
}


/* ---- disassembly ----
0d2ca0  bmov 0xfd72.0xb,0xfd18.0xe
0d2ca4  rets
*/
