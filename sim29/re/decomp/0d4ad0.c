// sens_iat_circuit_inhibit @ 0d4ad0  (6 bytes)

/* Helper (0d4a14): copies v_mon_flags_fd18.14 -> IAT circuit diag inhibit 0xFD78.2 */

void sens_iat_circuit_inhibit(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd78;
  uVar1 = v_mon_flags_fd18;
  uVar3 = DAT_00fd78;
  DAT_00fd78 = uVar3 & 0xfffb | ((uVar1 & 0x4000) >> 0xe) << 2;
  return;
}


/* ---- disassembly ----
0d4ad0  bmov 0xfd78.0x2,0xfd18.0xe
0d4ad4  rets
*/
