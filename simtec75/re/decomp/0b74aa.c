// obd_fault_symptom_flags @ 0b74aa  (40 bytes)

/* OR of cal record +0x10..+0x17 per-symptom flags (verified) */

byte obd_fault_symptom_flags(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = 0;
  uVar2 = 0;
  do {
    bVar1 = bVar1 | *(byte *)((uint3)(*(short *)((uint3)((param_1 & 0xff) << 3) + 0x90e90) + 0x10 +
                                      uVar2 & 0x3fff) + 0x70000);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return bVar1;
}


/* ---- disassembly ----
0b74aa  mov r1,r12
0b74ac  movbz r13,RL1
0b74ae  shl r13,#0x3
0b74b0  mov r14,[r13+#0x8e90]
0b74b4  mov r12,r14
0b74b6  movb RL1,#0x0
0b74b8  mov r13,#0x0
0b74ba  LAB_0b74ba: mov r14,r12
0b74bc  add r14,#0x10
0b74c0  add r14,r13
0b74c2  movb RL2,[r14]
0b74c4  orb RL1,RL2
0b74c6  add r13,#0x1
0b74c8  cmp r13,#0x8
0b74cc  jmpr cc_C,0x0b74ba
0b74ce  movb RL4,RL1
0b74d0  rets
*/
