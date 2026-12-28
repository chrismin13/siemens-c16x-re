// FUN_0e699e @ 0e699e  (38 bytes)

void FUN_0e699e(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  sVar2 = T1;
  while ((uVar1 = Ram00d4fc, (uVar1 & 0x3ff) < 0xd5 &&
         (sVar3 = T1, (ushort)(sVar3 - sVar2) <= (ushort)&UNK_00dbb9))) {
    __service_watchdog();
  }
  return;
}


/* ---- disassembly ----
0e699e  mov r12,0xfe52
0e69a2  jmpr cc_UC,0x0e69a8
0e69a4  LAB_0e69a4: srvwdt
0e69a8  LAB_0e69a8: mov r4,0xd4fc
0e69ac  and r4,#0x3ff
0e69b0  cmp r4,#0xd5
0e69b4  jmpr cc_NC,0x0e69c2
0e69b6  mov r4,0xfe52
0e69ba  sub r4,r12
0e69bc  cmp r4,#0xdbba
0e69c0  jmpr cc_C,0x0e69a4
0e69c2  LAB_0e69c2: rets
*/
