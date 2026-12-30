// obd_simcond_is_tracked @ 0b1c68  (40 bytes)

/* Check whether DTC index R12 appears in 5-entry similar-conditions table 0x92A6C; returns match
   bool in PSW.6 */

void obd_simcond_is_tracked(short param_1)

{
  undefined2 uVar1;
  bool bVar2;
  ushort uVar3;
  
  uVar3 = 0;
  bVar2 = false;
  while ((uVar3 < 5 && (!bVar2))) {
    if (*(short *)((uint3)(uVar3 << 2) + 0x92a6c) == param_1) {
      bVar2 = true;
    }
    uVar3 = uVar3 + 1;
  }
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | (ushort)bVar2 << 6;
  return;
}


/* ---- disassembly ----
0b1c68  mov [-r0],r9
0b1c6a  mov r13,#0x0
0b1c6c  bclr r9.0x0
0b1c6e  jmpr cc_UC,0x0b1c80
0b1c70  LAB_0b1c70: mov r4,r13
0b1c72  shl r4,#0x2
0b1c74  mov r5,[r4+#0x6a6c]
0b1c78  cmp r5,r12
0b1c7a  jmpr cc_NE,0x0b1c7e
0b1c7c  bset r9.0x0
0b1c7e  LAB_0b1c7e: add r13,#0x1
0b1c80  LAB_0b1c80: cmp r13,#0x5
0b1c82  jmpr cc_NC,0x0b1c88
0b1c84  jnb r9.0x0,0x0b1c70
0b1c88  LAB_0b1c88: bmov 0xff10.0x6,r9.0x0
0b1c8c  mov r9,[r0+]
0b1c8e  rets
*/
