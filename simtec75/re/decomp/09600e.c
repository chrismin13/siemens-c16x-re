// inj_time_acc_delta @ 09600e  (48 bytes)

/* Injector open time since the last call: 32-bit counter F6E2:F6E4 minus the snapshot F6DE:F6E0,
   limited to 0xFFFF (5.333 us ticks). Called every 10 ms by fuel_cons_integrate for the fuel-used
   figure */

ushort inj_time_acc_delta(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  
  __atomic(2);
  uVar2 = v_inj_time_acc - DAT_00f6de;
  uVar3 = (DAT_00f6e4 - DAT_00f6e0) - (ushort)(v_inj_time_acc < DAT_00f6de);
  if ((uVar3 != (uVar2 != 0xffff) || uVar2 != 0xffff) && (uVar3 != 0 || uVar2 == 0xffff)) {
    uVar2 = 0xffff;
    uVar3 = 0;
  }
  bVar1 = CARRY2(DAT_00f6de,uVar2);
  DAT_00f6de = DAT_00f6de + uVar2;
  DAT_00f6e0 = DAT_00f6e0 + uVar3 + (ushort)bVar1;
  return uVar2;
}


/* ---- disassembly ----
09600e  atomic #0x2
096010  mov r12,0xf6e2
096014  mov r13,0xf6e4
096018  sub r12,0xf6de
09601c  subc r13,0xf6e0
096020  mov r14,r12
096022  mov r15,r13
096024  sub r14,#0xffff
096028  subc r15,#0x0
09602a  jmpr cc_ULE,0x096032
09602c  mov r12,#0xffff
096030  mov r13,#0x0
096032  LAB_096032: add 0xf6de,r12
096036  addc 0xf6e0,r13
09603a  mov r4,r12
09603c  rets
*/
