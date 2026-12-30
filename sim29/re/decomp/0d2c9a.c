// sens_ect_circuit_inhibit @ 0d2c9a  (6 bytes)

/* Helper (0d2b24): copies v_mon_flags_fd18.14 -> ECT circuit diag inhibit 0xFD72.10 */

void sens_ect_circuit_inhibit(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd72;
  uVar1 = v_mon_flags_fd18;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xfbff | ((uVar1 & 0x4000) >> 0xe) << 10;
  return;
}


/* ---- disassembly ----
0d2c9a  bmov 0xfd72.0xa,0xfd18.0xe
0d2c9e  rets
*/
